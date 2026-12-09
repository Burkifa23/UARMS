#pragma once
// Faculty {abstract} : Staff  (Academic Staff Application Form) -> table: faculty
#include "Staff.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;


	public ref class Faculty abstract : public Staff
	{
	public:
		// PhD, MPhil, MSc/MA, BSc/BA
		property String^ HighestQualification;
		property String^ Institution;
		property String^ Specialization;
		property int YearsOfExperience;

		// Offerings this person teaches (Lecturer) or assists in (FI)
		DataTable^ GetAssignedOfferings()
		{
			return DatabaseManager::Query(
				"SELECT o.offering_id, c.course_code, c.title, o.section, "
				"       CONCAT(t.academic_year, ' ', t.term_type) AS term, o.grades_published "
				"FROM course_offerings o "
				"JOIN courses c ON c.course_id = o.course_id "
				"JOIN terms t ON t.term_id = o.term_id "
				"WHERE o.status <> 'CANCELLED' AND (o.lecturer_id = @id "
				"   OR o.offering_id IN (SELECT offering_id FROM offering_interns WHERE intern_id = @id)) "
				"ORDER BY t.start_date DESC, c.course_code", "@id", PersonId);
		}

		// What every Lecturer and FI can do
		virtual List<String^>^ GetMenus() override
		{
			List<String^>^ m = Staff::GetMenus();
			m->Add("mnuFaculty");
			m->Add("mnuScoreEntry");
			m->Add("mnuAttendance");
			m->Add("mnuGradeRequests");
			return m;
		}

		virtual String^ DisplayProfile() override
		{
			return Staff::DisplayProfile()
				+ "Qualification: " + HighestQualification + "\r\n"
				+ "Specialization: " + Specialization + "\r\n";
		}

	protected:
		virtual void LoadDetails() override
		{
			Staff::LoadDetails();
			DataRow^ r = FacultyRow();
			HighestQualification = r["highest_qualification"]->ToString();
			Institution = DatabaseManager::Str(r["institution"]);
			Specialization = DatabaseManager::Str(r["specialization"]);
			YearsOfExperience = Convert::ToInt32(r["years_experience"]);
		}

		DataRow^ FacultyRow()
		{
			return DatabaseManager::Query(
				"SELECT * FROM faculty WHERE person_id = @id", "@id", PersonId)->Rows[0];
		}
	};

	public ref class Lecturer : public Faculty
	{
	public:
		// Lecturer, Senior Lecturer, Assoc. Prof., Professor
		property String^ AcademicRank;

		virtual UserRole GetRole() override { return UserRole::LECTURER; }

		// Everything Faculty can do, plus the lecturer-only screens
		virtual List<String^>^ GetMenus() override
		{
			List<String^>^ m = Faculty::GetMenus();
			m->Add("mnuGradingScheme");
			m->Add("mnuFinalGrades");
			return m;
		}

		virtual String^ DisplayProfile() override
		{
			return Faculty::DisplayProfile() + "Rank: " + AcademicRank + "\r\n";
		}

	protected:
		virtual void LoadDetails() override
		{
			Faculty::LoadDetails();
			AcademicRank = DatabaseManager::Str(FacultyRow()["academic_rank"]);
		}
	};

	public ref class FacultyIntern : public Faculty
	{
	public:
		// person_id of the supervising Lecturer
		property int SupervisorId;
		property DateTime InternshipStart;
		property DateTime InternshipEnd;

		virtual UserRole GetRole() override { return UserRole::FACULTY_INTERN; }

		// An FI uses the Faculty menus as they are: no override of GetMenus needed

		virtual String^ DisplayProfile() override
		{
			return Faculty::DisplayProfile()
				+ "Internship: " + InternshipStart.ToString("dd MMM yyyy")
				+ " - " + InternshipEnd.ToString("dd MMM yyyy") + "\r\n";
		}

	protected:
		virtual void LoadDetails() override
		{
			Faculty::LoadDetails();
			DataRow^ r = FacultyRow();
			SupervisorId = DatabaseManager::Int(r["supervisor_id"]);
			if (r["intern_start"] != DBNull::Value) InternshipStart = Convert::ToDateTime(r["intern_start"]);
			if (r["intern_end"] != DBNull::Value) InternshipEnd = Convert::ToDateTime(r["intern_end"]);
		}
	};
}
