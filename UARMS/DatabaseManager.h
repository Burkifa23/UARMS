#pragma once


namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace MySql::Data::MySqlClient;

	// "abstract sealed" = a static class: it cannot be created or inherited.
	public ref class DatabaseManager abstract sealed
	{
	public:
		// XAMPP MySQL on this machine listens on port 3307 (default is 3306).
		literal String^ ConnectionString =
			"server=localhost;port=3307;user id=root;password=;database=uarms";

		// Opens a new connection. The caller must Close() it (use try/finally).
		static MySqlConnection^ Open()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionString);
			conn->Open();
			return conn;
		}

		// SELECT -> DataTable (ready to put in a DataGridView or ComboBox)
		static DataTable^ Query(String^ sql, ... array<Object^>^ args)
		{
			MySqlConnection^ conn = Open();
			try {
				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(MakeCommand(conn, nullptr, sql, args));
				DataTable^ dt = gcnew DataTable();
				da->Fill(dt);
				return TextInsteadOfBytes(dt);
			}
			finally { conn->Close(); }
		}

		// SELECT that returns one value (COUNT, SUM, one column of one row)
		static Object^ Scalar(String^ sql, ... array<Object^>^ args)
		{
			MySqlConnection^ conn = Open();
			try { return MakeCommand(conn, nullptr, sql, args)->ExecuteScalar(); }
			finally { conn->Close(); }
		}

		// INSERT / UPDATE / DELETE -> number of rows changed
		static int Execute(String^ sql, ... array<Object^>^ args)
		{
			MySqlConnection^ conn = Open();
			try { return MakeCommand(conn, nullptr, sql, args)->ExecuteNonQuery(); }
			finally { conn->Close(); }
		}

		// Transactions: several statements that must ALL succeed or ALL fail 

		static int Execute(MySqlTransaction^ tx, String^ sql, ... array<Object^>^ args)
		{
			return MakeCommand(tx->Connection, tx, sql, args)->ExecuteNonQuery();
		}

		static Object^ Scalar(MySqlTransaction^ tx, String^ sql, ... array<Object^>^ args)
		{
			return MakeCommand(tx->Connection, tx, sql, args)->ExecuteScalar();
		}

		// INSERT inside a transaction -> the new AUTO_INCREMENT id
		static int Insert(MySqlTransaction^ tx, String^ sql, ... array<Object^>^ args)
		{
			MySqlCommand^ cmd = MakeCommand(tx->Connection, tx, sql, args);
			cmd->ExecuteNonQuery();
			return (int)cmd->LastInsertedId;
		}

		//  Small helpers for reading DataRow values that may be NULL 
		static String^ Str(Object^ value)
		{
			return (value == nullptr || value == DBNull::Value) ? "" : value->ToString();
		}

		static int Int(Object^ value)
		{
			return (value == nullptr || value == DBNull::Value) ? 0 : Convert::ToInt32(value);
		}

		static double Dbl(Object^ value)
		{
			return (value == nullptr || value == DBNull::Value) ? 0.0 : Convert::ToDouble(value);
		}

		// Converts "" to NULL so optional fields are stored as NULL, not empty text
		static Object^ NullIfEmpty(String^ text)
		{
			return String::IsNullOrWhiteSpace(text) ? (Object^)DBNull::Value : text->Trim();
		}

		// True when MySQL refused a DELETE because other rows still use this one
		static bool IsForeignKeyError(Exception^ e)
		{
			MySqlException^ me = dynamic_cast<MySqlException^>(e);
			return me != nullptr && (me->Number == 1451 || me->Number == 1452);
		}

		// True when an INSERT/UPDATE broke a UNIQUE rule (duplicate code, email...)
		static bool IsDuplicateError(Exception^ e)
		{
			MySqlException^ me = dynamic_cast<MySqlException^>(e);
			return me != nullptr && me->Number == 1062;
		}

	private:
		// Some MySQL settings (utf8mb4) return CONCAT(...) with numbers as raw bytes.
		static DataTable^ TextInsteadOfBytes(DataTable^ dt)
		{
			for (int c = 0; c < dt->Columns->Count; c++) {
				if (dt->Columns[c]->DataType != array<Byte>::typeid) continue;
				String^ name = dt->Columns[c]->ColumnName;
				DataColumn^ text = gcnew DataColumn(name + "_text", String::typeid);
				dt->Columns->Add(text);
				for each (DataRow ^ row in dt->Rows) {
					Object^ value = row[c];
					row[text] = value == DBNull::Value ? (Object^)DBNull::Value
						: (Object^)System::Text::Encoding::UTF8->GetString(safe_cast<array<Byte>^>(value));
				}
				int position = c;
				dt->Columns->RemoveAt(c);
				text->ColumnName = name;
				text->SetOrdinal(position);
			}
			return dt;
		}

		static MySqlCommand^ MakeCommand(MySqlConnection^ conn, MySqlTransaction^ tx,
			String^ sql, array<Object^>^ args)
		{
			MySqlCommand^ cmd = gcnew MySqlCommand(sql, conn);
			if (tx != nullptr) cmd->Transaction = tx;
			for (int i = 0; i + 1 < args->Length; i += 2) {
				Object^ value = args[i + 1];
				cmd->Parameters->AddWithValue(args[i]->ToString(), value == nullptr ? (Object^)DBNull::Value : value);
			}
			return cmd;
		}
	};
}
