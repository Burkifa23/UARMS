#pragma once
// Staff {abstract} : Person  (common part of the Staff Application Form) -> table: staff
#include "Person.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;


	public ref class Staff abstract : public Person
	{
	public:
		property String^ StaffId;
		// 0 = no department (e.g. Registry)
		property int DepartmentId;
		property String^ DepartmentName;
		property String^ JobTitle;
		property DateTime HireDate;
		property String^ EmploymentType;
		property String^ OfficeLocation;

		int GetYearsOfService()
		{
			return DateTime::Today.Year - HireDate.Year;
		}

		virtual String^ DisplayProfile() override
		{
			return Person::DisplayProfile()
				+ "Staff ID: " + StaffId + "\r\n"
				+ "Department: " + (DepartmentName == "" ? "-" : DepartmentName) + "\r\n"
				+ "Job title: " + JobTitle + "\r\n"
				+ "Hired: " + HireDate.ToString("dd MMM yyyy") + " (" + GetYearsOfService() + " years)\r\n";
		}

		// Every staff member can manage their own account
		virtual List<String^>^ GetMenus() override
		{
			return gcnew List<String^>();
		}

	protected:
		virtual void LoadDetails() override
		{
			DataTable^ dt = DatabaseManager::Query(
				"SELECT s.*, d.name AS department_name FROM staff s "
				"LEFT JOIN departments d ON d.department_id = s.department_id "
				"WHERE s.person_id = @id", "@id", PersonId);
			DataRow^ r = dt->Rows[0];
			StaffId = r["staff_id"]->ToString();
			DepartmentId = DatabaseManager::Int(r["department_id"]);
			DepartmentName = DatabaseManager::Str(r["department_name"]);
			JobTitle = r["job_title"]->ToString();
			HireDate = Convert::ToDateTime(r["hire_date"]);
			EmploymentType = r["employment_type"]->ToString();
			OfficeLocation = DatabaseManager::Str(r["office_location"]);
		}
	};


	public ref class Counselor : public Staff
	{
	public:
		virtual UserRole GetRole() override { return UserRole::COUNSELOR; }

		// Generate At-Risk Report.
		DataTable^ GenerateAtRiskReport(int termId, double scoreBelow, double cgpaBelow, double attendanceBelow)
		{
			DataTable^ all = DatabaseManager::Query(
				"SELECT s.person_id, s.student_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name, "
				"       pr.code AS programme, g.cgpa, "
				"       (SELECT COUNT(*) FROM v_transcript v WHERE v.person_id = s.person_id) AS courses_done, "
				"       (SELECT MIN(sc.score / a.max_score * 100) FROM assessment_scores sc "
				"          JOIN assessments a ON a.assessment_id = sc.assessment_id "
				"          JOIN enrollments e ON e.enrollment_id = sc.enrollment_id "
				"          JOIN course_offerings o ON o.offering_id = e.offering_id "
				"         WHERE e.student_id = s.person_id AND o.term_id = @t) AS lowest_pct, "
				"       (SELECT 100 * SUM(at.status <> 'ABSENT') / COUNT(*) FROM attendance at "
				"          JOIN enrollments e ON e.enrollment_id = at.enrollment_id "
				"          JOIN course_offerings o ON o.offering_id = e.offering_id "
				"         WHERE e.student_id = s.person_id AND o.term_id = @t) AS attendance_pct "
				"FROM students s JOIN people p ON p.person_id = s.person_id "
				"JOIN programmes pr ON pr.programme_id = s.programme_id "
				"JOIN v_student_cgpa g ON g.person_id = s.person_id "
				"WHERE s.status = 'ACTIVE' ORDER BY p.last_name, p.first_name", "@t", termId);

			DataTable^ report = gcnew DataTable();
			report->Columns->Add("PersonId", int::typeid);
			report->Columns->Add("Student ID", String::typeid);
			report->Columns->Add("Name", String::typeid);
			report->Columns->Add("Programme", String::typeid);
			report->Columns->Add("CGPA", String::typeid);
			report->Columns->Add("Lowest %", String::typeid);
			report->Columns->Add("Attendance %", String::typeid);
			report->Columns->Add("Reasons", String::typeid);

			for each (DataRow ^ r in all->Rows) {
				List<String^>^ reasons = gcnew List<String^>();
				double cgpa = Convert::ToDouble(r["cgpa"]);
				// new students have no CGPA yet
				bool hasCgpa = Convert::ToInt32(r["courses_done"]) > 0;
				if (cgpaBelow >= 0 && hasCgpa && cgpa < cgpaBelow)
					reasons->Add("CGPA " + cgpa.ToString("0.00"));
				if (scoreBelow >= 0 && r["lowest_pct"] != DBNull::Value && Convert::ToDouble(r["lowest_pct"]) < scoreBelow)
					reasons->Add("an assessment at " + Convert::ToDouble(r["lowest_pct"]).ToString("0") + "%");
				if (attendanceBelow >= 0 && r["attendance_pct"] != DBNull::Value && Convert::ToDouble(r["attendance_pct"]) < attendanceBelow)
					reasons->Add("attendance " + Convert::ToDouble(r["attendance_pct"]).ToString("0") + "%");
				if (reasons->Count == 0) continue;

				report->Rows->Add(r["person_id"], r["student_id"], r["full_name"], r["programme"],
					hasCgpa ? cgpa.ToString("0.00") : "-",
					r["lowest_pct"] == DBNull::Value ? "-" : Convert::ToDouble(r["lowest_pct"]).ToString("0.0"),
					r["attendance_pct"] == DBNull::Value ? "-" : Convert::ToDouble(r["attendance_pct"]).ToString("0"),
					String::Join("; ", reasons));
			}
			return report;
		}

		virtual List<String^>^ GetMenus() override
		{
			List<String^>^ m = Staff::GetMenus();
			m->Add("mnuCounselor");
			m->Add("mnuAtRisk");
			return m;
		}
	};


	public ref class AdminStaff : public Staff
	{
	public:
		// Registrar, Asst. Registrar, Records Officer
		property String^ Position;
		// 1 - 3
		property int AccessLevel;

		virtual UserRole GetRole() override { return UserRole::ADMIN; }

		virtual List<String^>^ GetMenus() override
		{
			List<String^>^ m = Staff::GetMenus();
			m->Add("mnuAdministration");
			m->Add("mnuStudents");
			m->Add("mnuStaff");
			m->Add("mnuTerms");
			m->Add("mnuOfferings");
			m->Add("mnuFees");
			m->Add("mnuTranscripts");
			m->Add("mnuGraduatingList");
			m->Add("mnuSystemSetup");
			m->Add("mnuDepartments");
			m->Add("mnuProgrammes");
			m->Add("mnuCourses");
			return m;
		}

		virtual String^ DisplayProfile() override
		{
			return Staff::DisplayProfile()
				+ "Position: " + Position + " (access level " + AccessLevel + ")\r\n";
		}

	protected:
		virtual void LoadDetails() override
		{
			// first the staff columns...
			Staff::LoadDetails();
			// ...then our own table
			DataTable^ dt = DatabaseManager::Query(
				"SELECT * FROM admin_staff WHERE person_id = @id", "@id", PersonId);
			if (dt->Rows->Count > 0) {
				DataRow^ row = dt->Rows[0];
				Position = row["position"]->ToString();
				AccessLevel = Convert::ToInt32(row["access_level"]);
			}
		}
	};
}
