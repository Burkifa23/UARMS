#pragma once
// a report built from completed enrolments (view v_transcript).
#include "DatabaseManager.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;

	public ref class Transcript
	{
	public:
		property int PersonId;
		property String^ StudentId;
		property String^ FullName;
		property String^ Programme;
		property int YearGroup;
		property bool Provisional;
		// one row per completed course, oldest term first
		property DataTable^ Courses;

		static Transcript^ Load(int personId, bool provisional)
		{
			DataRow^ s = DatabaseManager::Query(
				"SELECT s.student_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name, "
				"       pr.name AS programme, s.year_group "
				"FROM students s JOIN people p ON p.person_id = s.person_id "
				"JOIN programmes pr ON pr.programme_id = s.programme_id WHERE s.person_id = @id",
				"@id", personId)->Rows[0];

			Transcript^ t = gcnew Transcript();
			t->PersonId = personId;
			t->StudentId = s["student_id"]->ToString();
			t->FullName = s["full_name"]->ToString();
			t->Programme = s["programme"]->ToString();
			t->YearGroup = Convert::ToInt32(s["year_group"]);
			t->Provisional = provisional;
			t->Courses = DatabaseManager::Query(
				"SELECT term_id, CONCAT(term_type, ' ', academic_year) AS term, course_code, title, "
				"       credits, letter_grade, grade_point "
				"FROM v_transcript WHERE person_id = @id ORDER BY start_date, course_code", "@id", personId);
			return t;
		}

		// Terms in the order they were taken
		List<int>^ GetTermIds()
		{
			List<int>^ ids = gcnew List<int>();
			for each (DataRow ^ r in Courses->Rows) {
				int id = Convert::ToInt32(r["term_id"]);
				if (!ids->Contains(id)) ids->Add(id);
			}
			return ids;
		}

		// termId = 0 means all terms (= CGPA)
		double CalculateGPA(int termId)
		{
			double points = 0, credits = 0;
			for each (DataRow ^ r in Courses->Rows) {
				if (termId != 0 && Convert::ToInt32(r["term_id"]) != termId) continue;
				double c = Convert::ToDouble(r["credits"]);
				points += Convert::ToDouble(r["grade_point"]) * c;
				credits += c;
			}
			return credits == 0 ? 0.0 : Math::Round(points / credits, 2);
		}

		double CalculateCGPA() { return CalculateGPA(0); }

		double GetCreditsEarned()
		{
			double credits = 0;
			for each (DataRow ^ r in Courses->Rows)
				if (Convert::ToDouble(r["grade_point"]) > 0) credits += Convert::ToDouble(r["credits"]);
			return credits;
		}
	};
}
