#pragma once
// turns a logged-in UserAccount into the right Person subclass.
#include "Student.h"
#include "Staff.h"
#include "Faculty.h"

namespace UARMS {

	public ref class PersonFactory abstract sealed
	{
	public:
		static Person^ Create(UserRole role)
		{
			switch (role) {
			case UserRole::STUDENT:        return gcnew Student();
			case UserRole::LECTURER:       return gcnew Lecturer();
			case UserRole::FACULTY_INTERN: return gcnew FacultyIntern();
			case UserRole::COUNSELOR:      return gcnew Counselor();
			case UserRole::ADMIN:          return gcnew AdminStaff();
			default: throw gcnew System::ArgumentException("Unknown role");
			}
		}

		static Person^ Load(UserAccount^ account)
		{
			Person^ p = Create(account->Role);
			p->Account = account;
			// calls the subclass's LoadDetails()
			p->Load(account->AccountId);
			return p;
		}
	};
}
