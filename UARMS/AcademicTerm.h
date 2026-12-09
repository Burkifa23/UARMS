#pragma once
// AcademicTerm  one semester (table: terms)
#include "DatabaseManager.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;

	public ref class AcademicTerm
	{
	public:
		property int TermId;
		// "2026/2027"
		property String^ AcademicYear;
		// FALL / SPRING / SUMMER
		property String^ TermType;
		property DateTime StartDate;
		property DateTime EndDate;
		property DateTime RegistrationOpen;
		property DateTime RegistrationClose;

		String^ GetLabel() { return TermType + " " + AcademicYear; }

		bool IsRegistrationOpen()
		{
			DateTime today = DateTime::Today;
			return today >= RegistrationOpen && today <= RegistrationClose;
		}

		// The term marked "current" by the Admin, or nullptr if none is
		static AcademicTerm^ GetCurrent()
		{
			DataTable^ dt = DatabaseManager::Query("SELECT * FROM terms WHERE is_current = 1 LIMIT 1");
			if (dt->Rows->Count == 0) return nullptr;
			DataRow^ r = dt->Rows[0];
			AcademicTerm^ t = gcnew AcademicTerm();
			t->TermId = Convert::ToInt32(r["term_id"]);
			t->AcademicYear = r["academic_year"]->ToString();
			t->TermType = r["term_type"]->ToString();
			t->StartDate = Convert::ToDateTime(r["start_date"]);
			t->EndDate = Convert::ToDateTime(r["end_date"]);
			t->RegistrationOpen = Convert::ToDateTime(r["reg_open"]);
			t->RegistrationClose = Convert::ToDateTime(r["reg_close"]);
			return t;
		}
	};
}
