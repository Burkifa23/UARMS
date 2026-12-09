#pragma once
// Student : Person  (Admission Application Form)  -> table: students
#include "Person.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;

	public ref class Student : public Person
	{
	public:
		// e.g. "10582030"
		property String^ StudentId;
		property int ProgrammeId;
		property String^ ProgrammeName;
		property DateTime AdmissionDate;
		// class of 2030
		property int YearGroup;
		// 100 - 400
		property int CurrentLevel;
		property StudentStatus Status;
		property String^ PreviousSchool;
		property String^ EntryQualification;
		property String^ EntryAggregate;
		property String^ EmergencyContactName;
		property String^ EmergencyContactPhone;

		virtual UserRole GetRole() override { return UserRole::STUDENT; }

		virtual List<String^>^ GetMenus() override
		{
			List<String^>^ m = gcnew List<String^>();
			m->Add("mnuStudent");
			m->Add("mnuRegisterCourses");
			m->Add("mnuMyGrades");
			m->Add("mnuMyTranscript");
			m->Add("mnuMyFees");
			return m;
		}

		virtual String^ DisplayProfile() override
		{
			return Person::DisplayProfile()
				+ "Student ID: " + StudentId + "\r\n"
				+ "Programme: " + ProgrammeName + "\r\n"
				+ "Year group: " + YearGroup + "   Level: " + CurrentLevel + "\r\n"
				+ "Status: " + Status.ToString() + "\r\n"
				+ "CGPA: " + CalculateCGPA().ToString("0.00") + "\r\n";
		}

		// CGPA = sum(grade point x credits) / sum(credits), done by the view v_student_cgpa
		double CalculateCGPA()
		{
			return DatabaseManager::Dbl(DatabaseManager::Scalar(
				"SELECT cgpa FROM v_student_cgpa WHERE person_id = @id", "@id", PersonId));
		}

		double GetCreditsEarned()
		{
			return DatabaseManager::Dbl(DatabaseManager::Scalar(
				"SELECT credits_earned FROM v_student_cgpa WHERE person_id = @id", "@id", PersonId));
		}

		// Positive = the student owes money
		double GetFeeBalance()
		{
			return DatabaseManager::Dbl(DatabaseManager::Scalar(
				"SELECT balance FROM v_fee_balance WHERE person_id = @id", "@id", PersonId));
		}

		// Course registration

		literal double MaxCreditsPerTerm = 5.0;

		// Returns "" when the student may register, otherwise the reason why not.
		String^ CanRegister(int offeringId)
		{
			DataTable^ dt = DatabaseManager::Query(
				"SELECT o.status, o.capacity, o.term_id, o.course_id, c.course_code, c.credits, "
				"       t.reg_open, t.reg_close, "
				"       (SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id "
				"         AND e.status = 'REGISTERED') AS registered "
				"FROM course_offerings o JOIN courses c ON c.course_id = o.course_id "
				"JOIN terms t ON t.term_id = o.term_id WHERE o.offering_id = @o", "@o", offeringId);
			if (dt->Rows->Count == 0) return "That offering no longer exists.";
			DataRow^ o = dt->Rows[0];
			String^ code = o["course_code"]->ToString();
			int courseId = Convert::ToInt32(o["course_id"]);
			int termId = Convert::ToInt32(o["term_id"]);

			if (Status != StudentStatus::ACTIVE)
				return "Only ACTIVE students can register (your status is " + Status.ToString() + ").";

			DateTime today = DateTime::Today;
			if (today < Convert::ToDateTime(o["reg_open"]) || today > Convert::ToDateTime(o["reg_close"]))
				return "Registration for this term is closed.";

			if (o["status"]->ToString() != "OPEN")
				return code + " is not open for registration.";

			// already registered for, or already passed, this course?
			int taken = Convert::ToInt32(DatabaseManager::Scalar(
				"SELECT COUNT(*) FROM enrollments e JOIN course_offerings x ON x.offering_id = e.offering_id "
				"WHERE e.student_id = @s AND x.course_id = @c "
				"  AND (e.status = 'REGISTERED' OR (e.status = 'COMPLETED' AND e.grade_point > 0))",
				"@s", PersonId, "@c", courseId));
			if (taken > 0) return "You are already registered for, or have passed, " + code + ".";

			// capacity
			if (Convert::ToInt32(o["registered"]) >= Convert::ToInt32(o["capacity"]))
				return code + " is full.";

			// every prerequisite must be COMPLETED with a pass (grade point > 0)
			DataTable^ missing = DatabaseManager::Query(
				"SELECT p.course_code FROM course_prerequisites cp "
				"JOIN courses p ON p.course_id = cp.prereq_course_id "
				"WHERE cp.course_id = @c AND NOT EXISTS ("
				"   SELECT 1 FROM v_transcript v WHERE v.person_id = @s "
				"   AND v.course_id = cp.prereq_course_id AND v.grade_point > 0)",
				"@c", courseId, "@s", PersonId);
			if (missing->Rows->Count > 0) {
				DataRow^ first = missing->Rows[0];
				return "Cannot register for " + code + ": prerequisite " + first[0]->ToString() + " not passed.";
			}

			// credit limit for the term
			double credits = DatabaseManager::Dbl(DatabaseManager::Scalar(
				"SELECT SUM(c.credits) FROM enrollments e JOIN course_offerings x ON x.offering_id = e.offering_id "
				"JOIN courses c ON c.course_id = x.course_id "
				"WHERE e.student_id = @s AND x.term_id = @t AND e.status = 'REGISTERED'",
				"@s", PersonId, "@t", termId));
			if (credits + Convert::ToDouble(o["credits"]) > MaxCreditsPerTerm)
				return "This would take you above " + MaxCreditsPerTerm.ToString("0.0") + " credits this term.";

			return "";
		}

		// Call CanRegister first. A DROPPED row for the same offering is re-used.
		void RegisterCourse(int offeringId)
		{
			DatabaseManager::Execute(
				"INSERT INTO enrollments (student_id, offering_id, status) VALUES (@s, @o, 'REGISTERED') "
				"ON DUPLICATE KEY UPDATE status = 'REGISTERED', enrolled_on = NOW()",
				"@s", PersonId, "@o", offeringId);
		}

		// Only this student's own, not-yet-graded enrolment can be dropped
		void DropCourse(int enrollmentId)
		{
			DatabaseManager::Execute(
				"UPDATE enrollments SET status = 'DROPPED' "
				"WHERE enrollment_id = @e AND student_id = @s AND status = 'REGISTERED' AND is_locked = 0",
				"@e", enrollmentId, "@s", PersonId);
		}

		// Offerings of a term this student could pick from
		DataTable^ GetAvailableOfferings(int termId)
		{
			return DatabaseManager::Query(
				"SELECT o.offering_id AS ID, c.course_code AS Code, c.title AS Title, c.credits AS Credits, "
				"       CONCAT(p.first_name, ' ', p.last_name) AS Lecturer, o.section AS Section, "
				"       o.capacity - (SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id "
				"                     AND e.status = 'REGISTERED') AS `Seats left` "
				"FROM course_offerings o JOIN courses c ON c.course_id = o.course_id "
				"JOIN people p ON p.person_id = o.lecturer_id "
				"WHERE o.term_id = @t AND o.status = 'OPEN' AND o.offering_id NOT IN ("
				"   SELECT offering_id FROM enrollments WHERE student_id = @s AND status = 'REGISTERED') "
				"ORDER BY c.course_code, o.section", "@t", termId, "@s", PersonId);
		}

		// This student's registrations in a term
		DataTable^ GetRegistrations(int termId)
		{
			return DatabaseManager::Query(
				"SELECT e.enrollment_id AS ID, c.course_code AS Code, c.title AS Title, c.credits AS Credits, "
				"       o.section AS Section, e.status AS Status "
				"FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"JOIN courses c ON c.course_id = o.course_id "
				"WHERE e.student_id = @s AND o.term_id = @t AND e.status <> 'DROPPED' "
				"ORDER BY c.course_code", "@s", PersonId, "@t", termId);
		}

	protected:
		virtual void LoadDetails() override
		{
			DataTable^ dt = DatabaseManager::Query(
				"SELECT s.*, p.name AS programme_name FROM students s "
				"JOIN programmes p ON p.programme_id = s.programme_id "
				"WHERE s.person_id = @id", "@id", PersonId);
			DataRow^ r = dt->Rows[0];
			StudentId = r["student_id"]->ToString();
			ProgrammeId = Convert::ToInt32(r["programme_id"]);
			ProgrammeName = r["programme_name"]->ToString();
			AdmissionDate = Convert::ToDateTime(r["admission_date"]);
			YearGroup = Convert::ToInt32(r["year_group"]);
			CurrentLevel = Convert::ToInt32(r["current_level"]);
			Status = (StudentStatus)Enum::Parse(StudentStatus::typeid, r["status"]->ToString());
			PreviousSchool = DatabaseManager::Str(r["previous_school"]);
			EntryQualification = DatabaseManager::Str(r["entry_qualification"]);
			EntryAggregate = DatabaseManager::Str(r["entry_aggregate"]);
			EmergencyContactName = DatabaseManager::Str(r["emergency_name"]);
			EmergencyContactPhone = DatabaseManager::Str(r["emergency_phone"]);
		}
	};
}
