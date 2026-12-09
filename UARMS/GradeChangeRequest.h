#pragma once
// GradeChangeRequest the two-stage review agreed in the design
#include "Grading.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace MySql::Data::MySqlClient;

	public ref class GradeChangeRequest
	{
	public:
		literal int MinReasonLength = 20;

		property int RequestId;
		property int ScoreId;
		property int EnrollmentId;
		property String^ Status;
		property double CurrentScore;
		property double RequestedScore;
		property bool GradesPublished;

		// Returns "" when submitted, otherwise why not
		static String^ Submit(int studentPersonId, int scoreId, double requestedScore, String^ reason)
		{
			if (reason == nullptr || reason->Trim()->Length < MinReasonLength)
				return "Please describe the problem in at least " + MinReasonLength + " characters.";

			// the score must belong to this student (never trust the screen alone)
			DataTable^ dt = DatabaseManager::Query(
				"SELECT a.max_score FROM assessment_scores sc JOIN enrollments e ON e.enrollment_id = sc.enrollment_id "
				"JOIN assessments a ON a.assessment_id = sc.assessment_id "
				"WHERE sc.score_id = @sc AND e.student_id = @s", "@sc", scoreId, "@s", studentPersonId);
			if (dt->Rows->Count == 0) return "That score does not belong to you.";
			DataRow^ scoreRow = dt->Rows[0];
			if (requestedScore < 0 || requestedScore > Convert::ToDouble(scoreRow[0]))
				return "The requested score must be between 0 and the maximum.";

			int open = Convert::ToInt32(DatabaseManager::Scalar(
				"SELECT COUNT(*) FROM grade_change_requests WHERE score_id = @sc AND status IN ('PENDING', 'FI_REVIEWED')",
				"@sc", scoreId));
			if (open > 0) return "You already have an open review request for this assessment.";

			DatabaseManager::Execute(
				"INSERT INTO grade_change_requests (score_id, student_id, reason, requested_score) VALUES (@sc, @s, @r, @q)",
				"@sc", scoreId, "@s", studentPersonId, "@r", reason->Trim(), "@q", requestedScore);
			return "";
		}

		static GradeChangeRequest^ Load(int requestId)
		{
			DataRow^ r = DatabaseManager::Query(
				"SELECT g.request_id, g.score_id, g.status, g.requested_score, sc.score, sc.enrollment_id, o.grades_published "
				"FROM grade_change_requests g JOIN assessment_scores sc ON sc.score_id = g.score_id "
				"JOIN enrollments e ON e.enrollment_id = sc.enrollment_id "
				"JOIN course_offerings o ON o.offering_id = e.offering_id WHERE g.request_id = @id",
				"@id", requestId)->Rows[0];
			GradeChangeRequest^ g = gcnew GradeChangeRequest();
			g->RequestId = requestId;
			g->ScoreId = Convert::ToInt32(r["score_id"]);
			g->EnrollmentId = Convert::ToInt32(r["enrollment_id"]);
			g->Status = r["status"]->ToString();
			g->CurrentScore = Convert::ToDouble(r["score"]);
			g->RequestedScore = Convert::ToDouble(r["requested_score"]);
			g->GradesPublished = Convert::ToBoolean(r["grades_published"]);
			return g;
		}

		// FI: first-stage review, passes it on to the lecturer
		bool Forward(int internId, String^ comment)
		{
			return DatabaseManager::Execute(
				"UPDATE grade_change_requests SET status = 'FI_REVIEWED', fi_reviewer_id = @fi, fi_comment = @c "
				"WHERE request_id = @id AND status = 'PENDING'",
				"@fi", internId, "@c", DatabaseManager::NullIfEmpty(comment), "@id", RequestId) == 1;
		}

		// FI (byLecturer = false) or Lecturer (true). A comment is required.
		bool Reject(int facultyId, bool byLecturer, String^ comment)
		{
			String^ sql = byLecturer
				? "UPDATE grade_change_requests SET status = 'REJECTED', lecturer_id = @f, lecturer_comment = @c, "
				  "resolved_at = NOW() WHERE request_id = @id AND status IN ('PENDING', 'FI_REVIEWED')"
				: "UPDATE grade_change_requests SET status = 'REJECTED', fi_reviewer_id = @f, fi_comment = @c, "
				  "resolved_at = NOW() WHERE request_id = @id AND status = 'PENDING'";
			return DatabaseManager::Execute(sql, "@f", facultyId, "@c", comment, "@id", RequestId) == 1;
		}

		// Lecturer: final decision. Request + score change together (transaction).
		bool Approve(int lecturerId, double newScore, String^ comment)
		{
			MySqlConnection^ conn = DatabaseManager::Open();
			MySqlTransaction^ tx = conn->BeginTransaction();
			try {
				int changed = DatabaseManager::Execute(tx,
					"UPDATE grade_change_requests SET status = 'APPROVED', lecturer_id = @l, lecturer_comment = @c, "
					"old_score = @old, resolved_at = NOW() WHERE request_id = @id AND status IN ('PENDING', 'FI_REVIEWED')",
					"@l", lecturerId, "@c", DatabaseManager::NullIfEmpty(comment), "@old", CurrentScore, "@id", RequestId);
				// someone else already decided it
				if (changed != 1) { tx->Rollback(); return false; }
				DatabaseManager::Execute(tx,
					"UPDATE assessment_scores SET score = @s, graded_by = @l, graded_at = NOW() WHERE score_id = @sc",
					"@s", newScore, "@l", lecturerId, "@sc", ScoreId);
				tx->Commit();
			}
			catch (Exception^) { tx->Rollback(); throw; }
			finally { conn->Close(); }

			// Grades already published? Then the final grade must follow the new score.
			if (GradesPublished) {
				double percent = (gcnew Enrollment(EnrollmentId))->ComputeFinalPercentage();
				GradeScale^ g = GradeScale::Lookup(percent);
				DatabaseManager::Execute(
					"UPDATE enrollments SET final_percentage = @p, letter_grade = @l, grade_point = @g WHERE enrollment_id = @e",
					"@p", percent, "@l", g->Letter, "@g", g->GradePoint, "@e", EnrollmentId);
			}
			return true;
		}
	};
}
