#pragma once
// Grading classes from the class diagram
#include "DatabaseManager.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;


	public ref class GradeScale
	{
	public:
		property String^ Letter;
		property double GradePoint;

		// Highest band whose minimum is <= percent (table grade_scale)
		static GradeScale^ Lookup(double percent)
		{
			DataTable^ dt = DatabaseManager::Query(
				"SELECT letter, grade_point FROM grade_scale WHERE min_percent <= @p "
				"ORDER BY min_percent DESC LIMIT 1", "@p", Math::Round(percent, 2));
			GradeScale^ g = gcnew GradeScale();
			DataRow^ row = dt->Rows[0];
			g->Letter = row["letter"]->ToString();
			g->GradePoint = Convert::ToDouble(row["grade_point"]);
			return g;
		}
	};


	public ref class CourseOffering
	{
	public:
		property int OfferingId;
		property String^ CourseCode;
		property String^ Title;
		property bool GradesPublished;

		static CourseOffering^ Load(int offeringId)
		{
			DataRow^ r = DatabaseManager::Query(
				"SELECT o.offering_id, o.grades_published, c.course_code, c.title FROM course_offerings o "
				"JOIN courses c ON c.course_id = o.course_id WHERE o.offering_id = @o", "@o", offeringId)->Rows[0];
			CourseOffering^ o = gcnew CourseOffering();
			o->OfferingId = offeringId;
			o->CourseCode = r["course_code"]->ToString();
			o->Title = r["title"]->ToString();
			o->GradesPublished = Convert::ToBoolean(r["grades_published"]);
			return o;
		}

		double GetTotalWeight()
		{
			return DatabaseManager::Dbl(DatabaseManager::Scalar(
				"SELECT SUM(weight_percent) FROM grading_components WHERE offering_id = @o", "@o", OfferingId));
		}

		bool IsGradingSchemeValid()
		{
			return Math::Abs(GetTotalWeight() - 100.0) < 0.001;
		}

		// Students still taking (or who finished) this offering
		DataTable^ GetClassList()
		{
			return DatabaseManager::Query(
				"SELECT e.enrollment_id, s.student_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name, "
				"       e.final_percentage, e.letter_grade, e.grade_point, e.status "
				"FROM enrollments e JOIN students s ON s.person_id = e.student_id "
				"JOIN people p ON p.person_id = s.person_id "
				"WHERE e.offering_id = @o AND e.status IN ('REGISTERED', 'COMPLETED') "
				"ORDER BY p.last_name, p.first_name", "@o", OfferingId);
		}
	};


	public ref class Enrollment
	{
	public:
		property int EnrollmentId;

		Enrollment(int enrollmentId) { EnrollmentId = enrollmentId; }

		// Final % = sum over components of ( average % of its assessments x weight / 100 )
		double ComputeFinalPercentage()
		{
			DataTable^ dt = DatabaseManager::Query(
				"SELECT gc.component_id, gc.weight_percent, gc.drop_lowest, a.max_score, sc.score "
				"FROM enrollments e "
				"JOIN grading_components gc ON gc.offering_id = e.offering_id "
				"LEFT JOIN assessments a ON a.component_id = gc.component_id "
				"LEFT JOIN assessment_scores sc ON sc.assessment_id = a.assessment_id "
				"                              AND sc.enrollment_id = e.enrollment_id "
				"WHERE e.enrollment_id = @e", "@e", EnrollmentId);

			Dictionary<int, List<double>^>^ percents = gcnew Dictionary<int, List<double>^>();
			Dictionary<int, double>^ weights = gcnew Dictionary<int, double>();
			Dictionary<int, int>^ drops = gcnew Dictionary<int, int>();

			for each (DataRow ^ r in dt->Rows) {
				int comp = Convert::ToInt32(r["component_id"]);
				if (!percents->ContainsKey(comp)) {
					percents[comp] = gcnew List<double>();
					weights[comp] = Convert::ToDouble(r["weight_percent"]);
					drops[comp] = Convert::ToInt32(r["drop_lowest"]);
				}
				// no assessments yet
				if (r["max_score"] == DBNull::Value) continue;
				// NULL -> 0
				double score = DatabaseManager::Dbl(r["score"]);
				percents[comp]->Add(score / Convert::ToDouble(r["max_score"]) * 100.0);
			}

			double total = 0;
			for each (int comp in percents->Keys) {
				List<double>^ list = percents[comp];
				if (list->Count == 0) continue;
				// lowest first
				list->Sort();
				// always keep at least one
				int drop = Math::Min(drops[comp], list->Count - 1);
				list->RemoveRange(0, drop);
				double sum = 0;
				for each (double p in list) sum += p;
				total += (sum / list->Count) * weights[comp] / 100.0;
			}
			return Math::Round(total, 2);
		}
	};
}
