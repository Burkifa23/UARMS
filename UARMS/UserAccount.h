#pragma once
// the login details of one Person (table: users).
#include "DatabaseManager.h"
#include "Enums.h"

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::Text;
	using namespace System::Security::Cryptography;

	public ref class UserAccount
	{
	public:
		literal int MaxFailedAttempts = 5;

		// Read-only from outside: only this class changes them (encapsulation)
		property int AccountId { int get() { return accountId; } }
		property String^ Username { String^ get() { return username; } }
		property UserRole Role { UserRole get() { return role; } }
		property bool IsActive { bool get() { return isActive; } }
		property int FailedAttempts { int get() { return failedAttempts; } }
		property bool MustChangePassword { bool get() { return mustChangePassword; } }

		// Looks up an account by username. Returns nullptr when there is none.
		static UserAccount^ FindByUsername(String^ username)
		{
			DataTable^ dt = DatabaseManager::Query(
				"SELECT * FROM users WHERE username = @u", "@u", username);
			if (dt->Rows->Count == 0) return nullptr;
			return FromRow(dt->Rows[0]);
		}

		static UserAccount^ FindById(int userId)
		{
			DataTable^ dt = DatabaseManager::Query(
				"SELECT * FROM users WHERE user_id = @id", "@id", userId);
			if (dt->Rows->Count == 0) return nullptr;
			return FromRow(dt->Rows[0]);
		}

		bool VerifyPassword(String^ plainPassword)
		{
			return Hash(salt, plainPassword) == passwordHash;
		}

		// Wrong password: count it, and lock the account at the limit
		void RecordFailedAttempt()
		{
			failedAttempts++;
			if (failedAttempts >= MaxFailedAttempts) isActive = false;
			DatabaseManager::Execute(
				"UPDATE users SET failed_attempts = @f, is_active = @a WHERE user_id = @id",
				"@f", failedAttempts, "@a", isActive, "@id", accountId);
		}

		void RecordSuccessfulLogin()
		{
			failedAttempts = 0;
			DatabaseManager::Execute(
				"UPDATE users SET failed_attempts = 0, last_login = NOW() WHERE user_id = @id",
				"@id", accountId);
		}

		// Returns false when the old password is wrong
		bool ChangePassword(String^ oldPassword, String^ newPassword)
		{
			if (!VerifyPassword(oldPassword)) return false;
			salt = NewSalt();
			passwordHash = Hash(salt, newPassword);
			mustChangePassword = false;
			DatabaseManager::Execute(
				"UPDATE users SET salt = @s, password_hash = @h, must_change_password = 0 WHERE user_id = @id",
				"@s", salt, "@h", passwordHash, "@id", accountId);
			return true;
		}

		//  static helpers used here and by the registration forms

		static String^ Hash(String^ salt, String^ plainPassword)
		{
			SHA256^ sha = SHA256::Create();
			array<Byte>^ bytes = sha->ComputeHash(Encoding::UTF8->GetBytes(salt + plainPassword));
			return BitConverter::ToString(bytes)->Replace("-", "")->ToLower();
		}

		static String^ NewSalt()
		{
			// 32 random hex characters
			return Guid::NewGuid().ToString("N");
		}

		// A readable temporary password, e.g. "Uarms-4821", shown once to the Admin
		static String^ NewTemporaryPassword()
		{
			return "Uarms-" + (gcnew Random())->Next(1000, 9999).ToString();
		}

	private:
		int accountId;
		String^ username;
		String^ passwordHash;
		String^ salt;
		UserRole role;
		bool isActive;
		int failedAttempts;
		bool mustChangePassword;

		// only FromRow() creates accounts
		UserAccount() {}

		static UserAccount^ FromRow(DataRow^ r)
		{
			UserAccount^ a = gcnew UserAccount();
			a->accountId = Convert::ToInt32(r["user_id"]);
			a->username = r["username"]->ToString();
			a->passwordHash = r["password_hash"]->ToString();
			a->salt = r["salt"]->ToString();
			a->role = (UserRole)Enum::Parse(UserRole::typeid, r["role"]->ToString());
			a->isActive = Convert::ToBoolean(r["is_active"]);
			a->failedAttempts = Convert::ToInt32(r["failed_attempts"]);
			a->mustChangePassword = Convert::ToBoolean(r["must_change_password"]);
			return a;
		}
	};
}
