#pragma once
// Saves a DataTable as a .csv file that opens in Excel.

namespace UARMS {

	using namespace System;
	using namespace System::Data;
	using namespace System::IO;
	using namespace System::Windows::Forms;

	public ref class CsvExport abstract sealed
	{
	public:
		// Asks where to save, then writes the file. Returns false if cancelled.
		static bool SaveWithDialog(DataTable^ table, String^ suggestedName)
		{
			SaveFileDialog^ dlg = gcnew SaveFileDialog();
			dlg->Filter = "CSV file (*.csv)|*.csv";
			dlg->FileName = suggestedName;
			if (dlg->ShowDialog() != DialogResult::OK) return false;
			Write(table, dlg->FileName);
			return true;
		}

		static void Write(DataTable^ table, String^ path)
		{
			StreamWriter^ w = gcnew StreamWriter(path);
			try {
				cli::array<String^>^ cells = gcnew cli::array<String^>(table->Columns->Count);
				for (int c = 0; c < table->Columns->Count; c++) cells[c] = Quote(table->Columns[c]->ColumnName);
				w->WriteLine(String::Join(",", cells));
				for each (DataRow ^ r in table->Rows) {
					for (int c = 0; c < table->Columns->Count; c++) cells[c] = Quote(r[c]->ToString());
					w->WriteLine(String::Join(",", cells));
				}
			}
			finally { w->Close(); }
		}

	private:
		// "Mensah, Kofi" -> "\"Mensah, Kofi\"" so commas inside a value don't split it
		static String^ Quote(String^ s)
		{
			if (s->IndexOfAny(gcnew cli::array<wchar_t>{ ',', '"', '\n' }) < 0) return s;
			return "\"" + s->Replace("\"", "\"\"") + "\"";
		}
	};
}
