#pragma once
// GraduatingList composed of GraduateEntry objects (composition in the class diagram).
#include "DatabaseManager.h"
#include "Enums.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;


	public ref class GraduateEntry
	{
	public:
		property String^ StudentId;
		property String^ FullName;
		property String^ Programme;
		property double Cgpa;
		property double CreditsEarned;
		property double CreditsRequired;
		property int CoreMissing;
		property double Balance;
		property DegreeClass Class;

		bool IsQualified() { return Reason() == ""; }

		// Why this student cannot graduate yet ("" = qualified)
		String^ Reason()
		{
			List<String^>^ reasons = gcnew List<String^>();
			if (CreditsEarned < CreditsRequired)
				reasons->Add((CreditsRequired - CreditsEarned).ToString("0.#") + " credits short");
			if (CoreMissing > 0)
				reasons->Add(CoreMissing + " core course(s) not passed");
			if (Balance > 0)
				reasons->Add("Fee balance GHS " + Balance.ToString("N2"));
			if (Class == DegreeClass::FAIL)
				reasons->Add("CGPA " + Cgpa.ToString("0.00") + " below pass mark");
			return String::Join("; ", reasons);
		}
	};


	public ref class GraduatingList
	{
	public:
		property int YearGroup;
		// 0 = all programmes
		property int ProgrammeId;
		property List<GraduateEntry^>^ Entries;

		GraduatingList(int yearGroup, int programmeId)
		{
			YearGroup = yearGroup;
			ProgrammeId = programmeId;
			Entries = gcnew List<GraduateEntry^>();
		}

		static DegreeClass Classify(double cgpa)
		{
			if (cgpa >= 3.60) return DegreeClass::FIRST_CLASS;
			if (cgpa >= 3.00) return DegreeClass::SECOND_CLASS_UPPER;
			if (cgpa >= 2.50) return DegreeClass::SECOND_CLASS_LOWER;
			if (cgpa >= 2.00) return DegreeClass::THIRD_CLASS;
			if (cgpa >= 1.50) return DegreeClass::PASS;
			return DegreeClass::FAIL;
		}

		static String^ ClassName(DegreeClass c)
		{
			switch (c) {
			case DegreeClass::FIRST_CLASS:        return "First Class";
			case DegreeClass::SECOND_CLASS_UPPER: return "Second Class Upper";
			case DegreeClass::SECOND_CLASS_LOWER: return "Second Class Lower";
			case DegreeClass::THIRD_CLASS:        return "Third Class";
			case DegreeClass::PASS:               return "Pass";
			default:                              return "Fail";
			}
		}

		// Reads view v_graduation_status (the heavy lifting is done by SQL aggregates)
		void Generate()
		{
			Entries->Clear();
			DataTable^ dt = DatabaseManager::Query(
				"SELECT * FROM v_graduation_status WHERE year_group = @y AND (@p = 0 OR programme_id = @p)",
				"@y", YearGroup, "@p", ProgrammeId);
			for each (DataRow ^ r in dt->Rows) {
				GraduateEntry^ g = gcnew GraduateEntry();
				g->StudentId = r["student_id"]->ToString();
				g->FullName = r["full_name"]->ToString();
				g->Programme = r["programme"]->ToString();
				g->Cgpa = Convert::ToDouble(r["cgpa"]);
				g->CreditsEarned = Convert::ToDouble(r["credits_earned"]);
				g->CreditsRequired = Convert::ToDouble(r["credits_required"]);
				g->CoreMissing = Convert::ToInt32(r["core_missing"]);
				g->Balance = Convert::ToDouble(r["balance"]);
				g->Class = Classify(g->Cgpa);
				Entries->Add(g);
			}
			// best class first, then highest CGPA (enum order = class order)
			Entries->Sort(gcnew Comparison<GraduateEntry^>(&GraduatingList::CompareEntries));
		}

		int CountQualified(DegreeClass c)
		{
			int n = 0;
			for each (GraduateEntry ^ g in Entries) if (g->IsQualified() && g->Class == c) n++;
			return n;
		}

		int CountNotQualified()
		{
			int n = 0;
			for each (GraduateEntry ^ g in Entries) if (!g->IsQualified()) n++;
			return n;
		}

		// Rows for the grids / CSV export
		DataTable^ ToTable(bool qualified)
		{
			DataTable^ t = gcnew DataTable();
			t->Columns->Add("#", int::typeid);
			t->Columns->Add("Student ID", String::typeid);
			t->Columns->Add("Name", String::typeid);
			t->Columns->Add("Programme", String::typeid);
			t->Columns->Add("CGPA", double::typeid);
			t->Columns->Add(qualified ? "Class of Degree" : "Reason", String::typeid);
			int n = 0;
			for each (GraduateEntry ^ g in Entries) {
				if (g->IsQualified() != qualified) continue;
				t->Rows->Add(++n, g->StudentId, g->FullName, g->Programme, g->Cgpa,
					qualified ? ClassName(g->Class) : g->Reason());
			}
			return t;
		}

	private:
		static int CompareEntries(GraduateEntry^ a, GraduateEntry^ b)
		{
			if (a->Class != b->Class) return ((int)a->Class).CompareTo((int)b->Class);
			return b->Cgpa.CompareTo(a->Cgpa);
		}
	};
}
