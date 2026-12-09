#pragma once
// ABSTRACT base class of every human in the system (table: people).
#include "DatabaseManager.h"
#include "UserAccount.h"
#include "Enums.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;

	public ref class Person abstract
	{
	public:
		property int PersonId;
		property String^ FirstName;
		property String^ MiddleName;
		property String^ LastName;
		property DateTime DateOfBirth;
		property Gender Sex;
		property String^ Nationality;
		property String^ NationalId;
		property String^ Email;
		property String^ Phone;
		property String^ Address;
		// composition: one login per person
		property UserAccount^ Account;

		String^ GetFullName()
		{
			if (String::IsNullOrEmpty(MiddleName)) return FirstName + " " + LastName;
			return FirstName + " " + MiddleName + " " + LastName;
		}

		int GetAge()
		{
			DateTime today = DateTime::Today;
			int age = today.Year - DateOfBirth.Year;
			if (DateOfBirth > today.AddYears(-age)) age--;
			return age;
		}

		//  Polymorphism: each subclass answers these differently
		virtual UserRole GetRole() abstract;

		// Names of the frmMain menu items this person is allowed to use
		virtual List<String^>^ GetMenus() abstract;

		// Text for the profile screen. Subclasses call Person::DisplayProfile()
		virtual String^ DisplayProfile()
		{
			return "Name: " + GetFullName() + "\r\n"
				+ "Role: " + GetRole().ToString() + "\r\n"
				+ "Date of birth: " + DateOfBirth.ToString("dd MMM yyyy") + " (age " + GetAge() + ")\r\n"
				+ "Gender: " + Sex.ToString() + "\r\n"
				+ "Nationality: " + Nationality + "\r\n"
				+ "Email: " + Email + "\r\n"
				+ "Phone: " + Phone + "\r\n";
		}

		// Loads this person from the database (template method)
		void Load(int userId)
		{
			DataTable^ dt = DatabaseManager::Query(
				"SELECT * FROM people WHERE user_id = @id", "@id", userId);
			if (dt->Rows->Count == 0)
				throw gcnew Exception("No person record for user " + userId);

			DataRow^ r = dt->Rows[0];
			PersonId = Convert::ToInt32(r["person_id"]);
			FirstName = r["first_name"]->ToString();
			MiddleName = DatabaseManager::Str(r["middle_name"]);
			LastName = r["last_name"]->ToString();
			DateOfBirth = Convert::ToDateTime(r["date_of_birth"]);
			Sex = (Gender)Enum::Parse(Gender::typeid, r["gender"]->ToString());
			Nationality = r["nationality"]->ToString();
			NationalId = DatabaseManager::Str(r["national_id"]);
			Email = r["email"]->ToString();
			Phone = DatabaseManager::Str(r["phone"]);
			Address = DatabaseManager::Str(r["address"]);

			// virtual: Student / Staff / Faculty ... read their own table
			LoadDetails();
		}

		// Any user may update their own contact details
		void UpdateContact(String^ phone, String^ email, String^ address)
		{
			DatabaseManager::Execute(
				"UPDATE people SET phone = @p, email = @e, address = @a WHERE person_id = @id",
				"@p", DatabaseManager::NullIfEmpty(phone), "@e", email,
				"@a", DatabaseManager::NullIfEmpty(address), "@id", PersonId);
			Phone = phone; Email = email; Address = address;
		}

		virtual ~Person() {}

	protected:
		// Each subclass reads its own table here (students, staff, faculty...)
		virtual void LoadDetails() abstract;
	};
}
