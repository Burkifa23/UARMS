#pragma once
// Semesters (AcademicTerm): CRUD  (table: terms)
#include "DatabaseManager.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmTerms : public System::Windows::Forms::Form
	{
	public:
		frmTerms(void)
		{
			InitializeComponent();
			cboTermType->Items->AddRange(gcnew cli::array<Object^>{ "FALL", "SPRING", "SUMMER" });
			try { LoadGrid(); }
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmTerms()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		int selectedId = 0;

		System::Windows::Forms::Label^ lblYear;
		System::Windows::Forms::TextBox^ txtAcademicYear;
		System::Windows::Forms::Label^ lblType;
		System::Windows::Forms::ComboBox^ cboTermType;
		System::Windows::Forms::Label^ lblStart;
		System::Windows::Forms::DateTimePicker^ dtpStart;
		System::Windows::Forms::Label^ lblEnd;
		System::Windows::Forms::DateTimePicker^ dtpEnd;
		System::Windows::Forms::Label^ lblRegOpen;
		System::Windows::Forms::DateTimePicker^ dtpRegOpen;
		System::Windows::Forms::Label^ lblRegClose;
		System::Windows::Forms::DateTimePicker^ dtpRegClose;
		System::Windows::Forms::CheckBox^ chkIsCurrent;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnDelete;
		System::Windows::Forms::Button^ btnClear;
		System::Windows::Forms::Button^ btnClose;
		System::Windows::Forms::DataGridView^ dgvTerms;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvTermsHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvTermsCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvTermsAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblYear = (gcnew System::Windows::Forms::Label());
			this->txtAcademicYear = (gcnew System::Windows::Forms::TextBox());
			this->lblType = (gcnew System::Windows::Forms::Label());
			this->cboTermType = (gcnew System::Windows::Forms::ComboBox());
			this->lblStart = (gcnew System::Windows::Forms::Label());
			this->dtpStart = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblEnd = (gcnew System::Windows::Forms::Label());
			this->dtpEnd = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblRegOpen = (gcnew System::Windows::Forms::Label());
			this->dtpRegOpen = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblRegClose = (gcnew System::Windows::Forms::Label());
			this->dtpRegClose = (gcnew System::Windows::Forms::DateTimePicker());
			this->chkIsCurrent = (gcnew System::Windows::Forms::CheckBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->dgvTerms = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTerms))->BeginInit();
			this->SuspendLayout();
			//
			// row 1: academic year + term type
			//
			this->lblYear->AutoSize = true;
			this->lblYear->Location = System::Drawing::Point(30, 25);
			this->lblYear->Name = L"lblYear";
			this->lblYear->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblYear->Text = L"Academic year:";
			this->txtAcademicYear->Location = System::Drawing::Point(160, 22);
			this->txtAcademicYear->MaxLength = 9;
			this->txtAcademicYear->Name = L"txtAcademicYear";
			this->txtAcademicYear->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtAcademicYear->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtAcademicYear->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtAcademicYear->Size = System::Drawing::Size(120, 24);
			this->txtAcademicYear->TabIndex = 0;
			this->lblType->AutoSize = true;
			this->lblType->Location = System::Drawing::Point(330, 25);
			this->lblType->Name = L"lblType";
			this->lblType->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblType->Text = L"Term:";
			this->cboTermType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboTermType->Location = System::Drawing::Point(460, 22);
			this->cboTermType->Name = L"cboTermType";
			this->cboTermType->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboTermType->Size = System::Drawing::Size(140, 26);
			this->cboTermType->TabIndex = 1;
			//
			// row 2: start / end
			//
			this->lblStart->AutoSize = true;
			this->lblStart->Location = System::Drawing::Point(30, 60);
			this->lblStart->Name = L"lblStart";
			this->lblStart->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblStart->Text = L"Classes start:";
			this->dtpStart->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpStart->Location = System::Drawing::Point(160, 57);
			this->dtpStart->Name = L"dtpStart";
			this->dtpStart->Size = System::Drawing::Size(140, 24);
			this->dtpStart->TabIndex = 2;
			this->lblEnd->AutoSize = true;
			this->lblEnd->Location = System::Drawing::Point(330, 60);
			this->lblEnd->Name = L"lblEnd";
			this->lblEnd->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEnd->Text = L"Term ends:";
			this->dtpEnd->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpEnd->Location = System::Drawing::Point(460, 57);
			this->dtpEnd->Name = L"dtpEnd";
			this->dtpEnd->Size = System::Drawing::Size(140, 24);
			this->dtpEnd->TabIndex = 3;
			//
			// row 3: registration window
			//
			this->lblRegOpen->AutoSize = true;
			this->lblRegOpen->Location = System::Drawing::Point(30, 95);
			this->lblRegOpen->Name = L"lblRegOpen";
			this->lblRegOpen->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblRegOpen->Text = L"Registration opens:";
			this->dtpRegOpen->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpRegOpen->Location = System::Drawing::Point(160, 92);
			this->dtpRegOpen->Name = L"dtpRegOpen";
			this->dtpRegOpen->Size = System::Drawing::Size(140, 24);
			this->dtpRegOpen->TabIndex = 4;
			this->lblRegClose->AutoSize = true;
			this->lblRegClose->Location = System::Drawing::Point(330, 95);
			this->lblRegClose->Name = L"lblRegClose";
			this->lblRegClose->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblRegClose->Text = L"Registration closes:";
			this->dtpRegClose->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpRegClose->Location = System::Drawing::Point(460, 92);
			this->dtpRegClose->Name = L"dtpRegClose";
			this->dtpRegClose->Size = System::Drawing::Size(140, 24);
			this->dtpRegClose->TabIndex = 5;
			//
			// chkIsCurrent
			//
			this->chkIsCurrent->AutoSize = true;
			this->chkIsCurrent->Location = System::Drawing::Point(160, 127);
			this->chkIsCurrent->Name = L"chkIsCurrent";
			this->chkIsCurrent->TabIndex = 6;
			this->chkIsCurrent->Text = L"Make this the current term";
			//
			// buttons (y = 165)
			//
			this->btnSave->Location = System::Drawing::Point(160, 165);
			this->btnSave->Name = L"btnSave";
			this->btnSave->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnSave->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnSave->FlatAppearance->BorderSize = 0;
			this->btnSave->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnSave->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnSave->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnSave->ForeColor = System::Drawing::Color::White;
			this->btnSave->UseVisualStyleBackColor = false;
			this->btnSave->Size = System::Drawing::Size(95, 32);
			this->btnSave->TabIndex = 7;
			this->btnSave->Text = L"&Save";
			this->btnSave->Click += gcnew System::EventHandler(this, &frmTerms::btnSave_Click);
			this->btnUpdate->Location = System::Drawing::Point(260, 165);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->BackColor = System::Drawing::Color::White;
			this->btnUpdate->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnUpdate->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnUpdate->FlatAppearance->BorderSize = 1;
			this->btnUpdate->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnUpdate->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnUpdate->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnUpdate->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnUpdate->UseVisualStyleBackColor = false;
			this->btnUpdate->Size = System::Drawing::Size(95, 32);
			this->btnUpdate->TabIndex = 8;
			this->btnUpdate->Text = L"&Update";
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmTerms::btnUpdate_Click);
			this->btnDelete->Location = System::Drawing::Point(360, 165);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->BackColor = System::Drawing::Color::White;
			this->btnDelete->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnDelete->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDelete->FlatAppearance->BorderSize = 1;
			this->btnDelete->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnDelete->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnDelete->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnDelete->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDelete->UseVisualStyleBackColor = false;
			this->btnDelete->Size = System::Drawing::Size(95, 32);
			this->btnDelete->TabIndex = 9;
			this->btnDelete->Text = L"&Delete";
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmTerms::btnDelete_Click);
			this->btnClear->Location = System::Drawing::Point(460, 165);
			this->btnClear->Name = L"btnClear";
			this->btnClear->BackColor = System::Drawing::Color::White;
			this->btnClear->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnClear->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnClear->FlatAppearance->BorderSize = 1;
			this->btnClear->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnClear->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnClear->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnClear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnClear->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnClear->UseVisualStyleBackColor = false;
			this->btnClear->Size = System::Drawing::Size(95, 32);
			this->btnClear->TabIndex = 10;
			this->btnClear->Text = L"C&lear";
			this->btnClear->Click += gcnew System::EventHandler(this, &frmTerms::btnClear_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(560, 165);
			this->btnClose->Name = L"btnClose";
			this->btnClose->BackColor = System::Drawing::Color::White;
			this->btnClose->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnClose->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnClose->FlatAppearance->BorderSize = 1;
			this->btnClose->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnClose->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnClose->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnClose->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnClose->UseVisualStyleBackColor = false;
			this->btnClose->Size = System::Drawing::Size(95, 32);
			this->btnClose->TabIndex = 11;
			this->btnClose->Text = L"Close";
			//
			// dgvTerms
			//
			this->dgvTerms->AllowUserToAddRows = false;
			this->dgvTerms->AllowUserToDeleteRows = false;
			this->dgvTerms->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvTerms->Location = System::Drawing::Point(30, 215);
			this->dgvTerms->MultiSelect = false;
			this->dgvTerms->Name = L"dgvTerms";
			this->dgvTerms->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvTermsAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvTerms->AlternatingRowsDefaultCellStyle = dgvTermsAltStyle;
			this->dgvTerms->BackgroundColor = System::Drawing::Color::White;
			this->dgvTerms->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvTerms->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvTerms->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvTermsHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvTermsHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvTermsHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvTermsHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvTermsHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvTermsHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvTermsHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvTerms->ColumnHeadersDefaultCellStyle = dgvTermsHeaderStyle;
			this->dgvTerms->ColumnHeadersHeight = 36;
			this->dgvTerms->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvTermsCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvTermsCellStyle->BackColor = System::Drawing::Color::White;
			dgvTermsCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvTermsCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvTermsCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvTermsCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvTermsCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvTermsCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvTerms->DefaultCellStyle = dgvTermsCellStyle;
			this->dgvTerms->EnableHeadersVisualStyles = false;
			this->dgvTerms->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvTerms->RowTemplate->Height = 30;
			this->dgvTerms->ReadOnly = true;
			this->dgvTerms->RowHeadersVisible = false;
			this->dgvTerms->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvTerms->Size = System::Drawing::Size(725, 230);
			this->dgvTerms->TabIndex = 12;
			this->dgvTerms->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmTerms::dgvTerms_CellClick);
			//
			// frmTerms
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(785, 470);
			this->Controls->Add(this->dgvTerms);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->chkIsCurrent);
			this->Controls->Add(this->dtpRegClose);
			this->Controls->Add(this->lblRegClose);
			this->Controls->Add(this->dtpRegOpen);
			this->Controls->Add(this->lblRegOpen);
			this->Controls->Add(this->dtpEnd);
			this->Controls->Add(this->lblEnd);
			this->Controls->Add(this->dtpStart);
			this->Controls->Add(this->lblStart);
			this->Controls->Add(this->cboTermType);
			this->Controls->Add(this->lblType);
			this->Controls->Add(this->txtAcademicYear);
			this->Controls->Add(this->lblYear);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmTerms";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Semesters";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTerms))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadGrid()
		{
			dgvTerms->DataSource = DatabaseManager::Query(
				"SELECT term_id AS ID, academic_year AS Year, term_type AS Term, "
				"       start_date AS Starts, end_date AS Ends, reg_open AS RegOpens, "
				"       reg_close AS RegCloses, is_current AS `Current` "
				"FROM terms ORDER BY start_date DESC");
			dgvTerms->Columns["ID"]->Visible = false;
		}

		void ClearFields()
		{
			selectedId = 0;
			txtAcademicYear->Clear();
			cboTermType->SelectedIndex = -1;
			dtpStart->Value = DateTime::Today;
			dtpEnd->Value = DateTime::Today.AddMonths(4);
			dtpRegOpen->Value = DateTime::Today;
			dtpRegClose->Value = DateTime::Today.AddDays(14);
			chkIsCurrent->Checked = false;
		}

		bool InputIsValid()
		{
			String^ problem = nullptr;
			if (!System::Text::RegularExpressions::Regex::IsMatch(txtAcademicYear->Text->Trim(), "^[0-9]{4}/[0-9]{4}$"))
				problem = "Academic year must look like 2026/2027.";
			else if (cboTermType->SelectedIndex == -1)
				problem = "Choose the term (Fall, Spring or Summer).";
			else if (dtpStart->Value.Date >= dtpEnd->Value.Date)
				problem = "The term must end after it starts.";
			else if (dtpRegOpen->Value.Date > dtpRegClose->Value.Date)
				problem = "Registration must close after it opens.";

			if (problem == nullptr) return true;
			MessageBox::Show(problem, "Check the dates", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}

		void ShowError(Exception^ ex)
		{
			if (DatabaseManager::IsDuplicateError(ex))
				MessageBox::Show("That term already exists for this academic year.", "Duplicate",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			else
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// Save (id = 0) or update (id > 0) in one transaction.
		void SaveTerm(int id)
		{
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				if (chkIsCurrent->Checked)
					DatabaseManager::Execute(tx, "UPDATE terms SET is_current = 0");

				String^ sql = id == 0
					? "INSERT INTO terms (academic_year, term_type, start_date, end_date, reg_open, reg_close, is_current) "
					  "VALUES (@y, @t, @s, @e, @ro, @rc, @cur)"
					: "UPDATE terms SET academic_year = @y, term_type = @t, start_date = @s, end_date = @e, "
					  "reg_open = @ro, reg_close = @rc, is_current = @cur WHERE term_id = @id";
				DatabaseManager::Execute(tx, sql,
					"@y", txtAcademicYear->Text->Trim(), "@t", cboTermType->Text,
					"@s", dtpStart->Value.Date, "@e", dtpEnd->Value.Date,
					"@ro", dtpRegOpen->Value.Date, "@rc", dtpRegClose->Value.Date,
					"@cur", chkIsCurrent->Checked, "@id", id);
				tx->Commit();

				MessageBox::Show(id == 0 ? "Term saved." : "Term updated.", "Saved");
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		System::Void dgvTerms_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex < 0) return;
			DataGridViewRow^ row = dgvTerms->Rows[e->RowIndex];
			selectedId = Convert::ToInt32(row->Cells["ID"]->Value);
			txtAcademicYear->Text = row->Cells["Year"]->Value->ToString();
			cboTermType->Text = row->Cells["Term"]->Value->ToString();
			dtpStart->Value = Convert::ToDateTime(row->Cells["Starts"]->Value);
			dtpEnd->Value = Convert::ToDateTime(row->Cells["Ends"]->Value);
			dtpRegOpen->Value = Convert::ToDateTime(row->Cells["RegOpens"]->Value);
			dtpRegClose->Value = Convert::ToDateTime(row->Cells["RegCloses"]->Value);
			chkIsCurrent->Checked = Convert::ToBoolean(row->Cells["Current"]->Value);
		}

		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (InputIsValid()) SaveTerm(0);
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) { MessageBox::Show("Click a term in the list first.", "Nothing selected"); return; }
			if (InputIsValid()) SaveTerm(selectedId);
		}

		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) { MessageBox::Show("Click a term in the list first.", "Nothing selected"); return; }
			if (MessageBox::Show("Delete this term?", "Confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Warning)
				!= System::Windows::Forms::DialogResult::Yes) return;
			try {
				DatabaseManager::Execute("DELETE FROM terms WHERE term_id = @id", "@id", selectedId);
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (DatabaseManager::IsForeignKeyError(ex))
					MessageBox::Show("Cannot delete: courses have been offered or fees charged in this term.",
						"In use", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				else ShowError(ex);
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) { ClearFields(); }
	};
}
