#pragma once
// Programmes: CRUD  (table: programmes)
#include "DatabaseManager.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmProgrammes : public System::Windows::Forms::Form
	{
	public:
		frmProgrammes(void)
		{
			InitializeComponent();
			cboDegreeType->Items->AddRange(gcnew cli::array<Object^>{ "BSc", "BA", "MSc", "MA", "PhD" });
			try {
				LoadDepartments();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmProgrammes()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		int selectedId = 0;

		System::Windows::Forms::Label^ lblDepartment;
		System::Windows::Forms::ComboBox^ cboDepartment;
		System::Windows::Forms::Label^ lblCode;
		System::Windows::Forms::TextBox^ txtCode;
		System::Windows::Forms::Label^ lblName;
		System::Windows::Forms::TextBox^ txtName;
		System::Windows::Forms::Label^ lblDegree;
		System::Windows::Forms::ComboBox^ cboDegreeType;
		System::Windows::Forms::Label^ lblDuration;
		System::Windows::Forms::NumericUpDown^ nudDuration;
		System::Windows::Forms::Label^ lblCredits;
		System::Windows::Forms::NumericUpDown^ nudCredits;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnDelete;
		System::Windows::Forms::Button^ btnClear;
		System::Windows::Forms::Button^ btnClose;
		System::Windows::Forms::DataGridView^ dgvProgrammes;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvProgrammesHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvProgrammesCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvProgrammesAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblCode = (gcnew System::Windows::Forms::Label());
			this->txtCode = (gcnew System::Windows::Forms::TextBox());
			this->lblName = (gcnew System::Windows::Forms::Label());
			this->txtName = (gcnew System::Windows::Forms::TextBox());
			this->lblDegree = (gcnew System::Windows::Forms::Label());
			this->cboDegreeType = (gcnew System::Windows::Forms::ComboBox());
			this->lblDuration = (gcnew System::Windows::Forms::Label());
			this->nudDuration = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblCredits = (gcnew System::Windows::Forms::Label());
			this->nudCredits = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->dgvProgrammes = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudDuration))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCredits))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvProgrammes))->BeginInit();
			this->SuspendLayout();
			//
			// labels (left column, x = 30)
			//
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Location = System::Drawing::Point(30, 25);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDepartment->Text = L"Department:";
			this->lblCode->AutoSize = true;
			this->lblCode->Location = System::Drawing::Point(30, 60);
			this->lblCode->Name = L"lblCode";
			this->lblCode->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCode->Text = L"Code:";
			this->lblName->AutoSize = true;
			this->lblName->Location = System::Drawing::Point(30, 95);
			this->lblName->Name = L"lblName";
			this->lblName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblName->Text = L"Name:";
			this->lblDegree->AutoSize = true;
			this->lblDegree->Location = System::Drawing::Point(30, 130);
			this->lblDegree->Name = L"lblDegree";
			this->lblDegree->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDegree->Text = L"Degree:";
			this->lblDuration->AutoSize = true;
			this->lblDuration->Location = System::Drawing::Point(290, 130);
			this->lblDuration->Name = L"lblDuration";
			this->lblDuration->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDuration->Text = L"Years:";
			this->lblCredits->AutoSize = true;
			this->lblCredits->Location = System::Drawing::Point(430, 130);
			this->lblCredits->Name = L"lblCredits";
			this->lblCredits->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCredits->Text = L"Credits req.:";
			//
			// inputs (x = 140)
			//
			this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDepartment->Location = System::Drawing::Point(140, 22);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboDepartment->Size = System::Drawing::Size(400, 26);
			this->cboDepartment->TabIndex = 0;
			this->txtCode->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtCode->Location = System::Drawing::Point(140, 57);
			this->txtCode->MaxLength = 20;
			this->txtCode->Name = L"txtCode";
			this->txtCode->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtCode->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtCode->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtCode->Size = System::Drawing::Size(140, 24);
			this->txtCode->TabIndex = 1;
			this->txtName->Location = System::Drawing::Point(140, 92);
			this->txtName->MaxLength = 200;
			this->txtName->Name = L"txtName";
			this->txtName->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtName->Size = System::Drawing::Size(495, 24);
			this->txtName->TabIndex = 2;
			this->cboDegreeType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDegreeType->Location = System::Drawing::Point(140, 127);
			this->cboDegreeType->Name = L"cboDegreeType";
			this->cboDegreeType->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboDegreeType->Size = System::Drawing::Size(120, 26);
			this->cboDegreeType->TabIndex = 3;
			this->nudDuration->Location = System::Drawing::Point(350, 127);
			this->nudDuration->Maximum = System::Decimal(6);
			this->nudDuration->Minimum = System::Decimal(1);
			this->nudDuration->Name = L"nudDuration";
			this->nudDuration->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudDuration->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudDuration->Size = System::Drawing::Size(60, 24);
			this->nudDuration->TabIndex = 4;
			this->nudDuration->Value = System::Decimal(4);
			this->nudCredits->DecimalPlaces = 1;
			this->nudCredits->Increment = System::Decimal(0.5);
			this->nudCredits->Location = System::Drawing::Point(535, 127);
			this->nudCredits->Maximum = System::Decimal(300);
			this->nudCredits->Minimum = System::Decimal(1);
			this->nudCredits->Name = L"nudCredits";
			this->nudCredits->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudCredits->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudCredits->Size = System::Drawing::Size(100, 24);
			this->nudCredits->TabIndex = 5;
			this->nudCredits->Value = System::Decimal(32);
			//
			// buttons (y = 170)
			//
			this->btnSave->Location = System::Drawing::Point(140, 170);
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
			this->btnSave->TabIndex = 6;
			this->btnSave->Text = L"&Save";
			this->btnSave->Click += gcnew System::EventHandler(this, &frmProgrammes::btnSave_Click);
			this->btnUpdate->Location = System::Drawing::Point(240, 170);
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
			this->btnUpdate->TabIndex = 7;
			this->btnUpdate->Text = L"&Update";
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmProgrammes::btnUpdate_Click);
			this->btnDelete->Location = System::Drawing::Point(340, 170);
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
			this->btnDelete->TabIndex = 8;
			this->btnDelete->Text = L"&Delete";
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmProgrammes::btnDelete_Click);
			this->btnClear->Location = System::Drawing::Point(440, 170);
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
			this->btnClear->TabIndex = 9;
			this->btnClear->Text = L"C&lear";
			this->btnClear->Click += gcnew System::EventHandler(this, &frmProgrammes::btnClear_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(540, 170);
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
			this->btnClose->TabIndex = 10;
			this->btnClose->Text = L"Close";
			//
			// dgvProgrammes
			//
			this->dgvProgrammes->AllowUserToAddRows = false;
			this->dgvProgrammes->AllowUserToDeleteRows = false;
			this->dgvProgrammes->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvProgrammes->Location = System::Drawing::Point(30, 220);
			this->dgvProgrammes->MultiSelect = false;
			this->dgvProgrammes->Name = L"dgvProgrammes";
			this->dgvProgrammes->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvProgrammesAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvProgrammes->AlternatingRowsDefaultCellStyle = dgvProgrammesAltStyle;
			this->dgvProgrammes->BackgroundColor = System::Drawing::Color::White;
			this->dgvProgrammes->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvProgrammes->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvProgrammes->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvProgrammesHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvProgrammesHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvProgrammesHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvProgrammesHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvProgrammesHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvProgrammesHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvProgrammesHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvProgrammes->ColumnHeadersDefaultCellStyle = dgvProgrammesHeaderStyle;
			this->dgvProgrammes->ColumnHeadersHeight = 36;
			this->dgvProgrammes->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvProgrammesCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvProgrammesCellStyle->BackColor = System::Drawing::Color::White;
			dgvProgrammesCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvProgrammesCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvProgrammesCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvProgrammesCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvProgrammesCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvProgrammesCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvProgrammes->DefaultCellStyle = dgvProgrammesCellStyle;
			this->dgvProgrammes->EnableHeadersVisualStyles = false;
			this->dgvProgrammes->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvProgrammes->RowTemplate->Height = 30;
			this->dgvProgrammes->ReadOnly = true;
			this->dgvProgrammes->RowHeadersVisible = false;
			this->dgvProgrammes->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvProgrammes->Size = System::Drawing::Size(605, 240);
			this->dgvProgrammes->TabIndex = 11;
			this->dgvProgrammes->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmProgrammes::dgvProgrammes_CellClick);
			//
			// frmProgrammes
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(665, 485);
			this->Controls->Add(this->dgvProgrammes);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->nudCredits);
			this->Controls->Add(this->lblCredits);
			this->Controls->Add(this->nudDuration);
			this->Controls->Add(this->lblDuration);
			this->Controls->Add(this->cboDegreeType);
			this->Controls->Add(this->lblDegree);
			this->Controls->Add(this->txtName);
			this->Controls->Add(this->lblName);
			this->Controls->Add(this->txtCode);
			this->Controls->Add(this->lblCode);
			this->Controls->Add(this->cboDepartment);
			this->Controls->Add(this->lblDepartment);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmProgrammes";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Programmes";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudDuration))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCredits))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvProgrammes))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadDepartments()
		{
			cboDepartment->DataSource = DatabaseManager::Query(
				"SELECT department_id, CONCAT(code, ' - ', name) AS label FROM departments ORDER BY code");
			cboDepartment->DisplayMember = "label";
			cboDepartment->ValueMember = "department_id";
			cboDepartment->SelectedIndex = -1;
		}

		void LoadGrid()
		{
			dgvProgrammes->DataSource = DatabaseManager::Query(
				"SELECT p.programme_id AS ID, p.code AS Code, p.name AS Name, d.code AS Dept, "
				"       p.degree_type AS Degree, p.duration_years AS Years, p.credits_required AS Credits, "
				"       p.department_id AS DeptId "
				"FROM programmes p JOIN departments d ON d.department_id = p.department_id "
				"ORDER BY p.code");
			dgvProgrammes->Columns["ID"]->Visible = false;
			dgvProgrammes->Columns["DeptId"]->Visible = false;
		}

		void ClearFields()
		{
			selectedId = 0;
			cboDepartment->SelectedIndex = -1;
			txtCode->Clear();
			txtName->Clear();
			cboDegreeType->SelectedIndex = -1;
			nudDuration->Value = 4;
			nudCredits->Value = 32;
		}

		bool InputIsValid()
		{
			if (cboDepartment->SelectedIndex == -1 || txtCode->Text->Trim() == "" ||
				txtName->Text->Trim() == "" || cboDegreeType->SelectedIndex == -1) {
				MessageBox::Show("Please fill in department, code, name and degree.", "Missing data",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		void ShowError(Exception^ ex)
		{
			if (DatabaseManager::IsDuplicateError(ex))
				MessageBox::Show("A programme with this code already exists.", "Duplicate",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			else
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		System::Void dgvProgrammes_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex < 0) return;
			DataGridViewRow^ row = dgvProgrammes->Rows[e->RowIndex];
			selectedId = Convert::ToInt32(row->Cells["ID"]->Value);
			cboDepartment->SelectedValue = row->Cells["DeptId"]->Value;
			txtCode->Text = row->Cells["Code"]->Value->ToString();
			txtName->Text = row->Cells["Name"]->Value->ToString();
			cboDegreeType->Text = row->Cells["Degree"]->Value->ToString();
			nudDuration->Value = Convert::ToDecimal(row->Cells["Years"]->Value);
			nudCredits->Value = Convert::ToDecimal(row->Cells["Credits"]->Value);
		}

		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (!InputIsValid()) return;
			try {
				DatabaseManager::Execute(
					"INSERT INTO programmes (department_id, code, name, degree_type, duration_years, credits_required) "
					"VALUES (@d, @c, @n, @t, @y, @cr)",
					"@d", cboDepartment->SelectedValue, "@c", txtCode->Text->Trim(), "@n", txtName->Text->Trim(),
					"@t", cboDegreeType->Text, "@y", nudDuration->Value, "@cr", nudCredits->Value);
				MessageBox::Show("Programme saved.", "Saved");
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) { MessageBox::Show("Click a programme in the list first.", "Nothing selected"); return; }
			if (!InputIsValid()) return;
			try {
				DatabaseManager::Execute(
					"UPDATE programmes SET department_id = @d, code = @c, name = @n, degree_type = @t, "
					"duration_years = @y, credits_required = @cr WHERE programme_id = @id",
					"@d", cboDepartment->SelectedValue, "@c", txtCode->Text->Trim(), "@n", txtName->Text->Trim(),
					"@t", cboDegreeType->Text, "@y", nudDuration->Value, "@cr", nudCredits->Value, "@id", selectedId);
				MessageBox::Show("Programme updated.", "Updated");
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) { MessageBox::Show("Click a programme in the list first.", "Nothing selected"); return; }
			if (MessageBox::Show("Delete programme " + txtCode->Text + "?", "Confirm",
				MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes)
				return;
			try {
				DatabaseManager::Execute("DELETE FROM programmes WHERE programme_id = @id", "@id", selectedId);
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (DatabaseManager::IsForeignKeyError(ex))
					MessageBox::Show("Cannot delete: students are still enrolled in this programme.",
						"In use", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				else ShowError(ex);
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) { ClearFields(); }
	};
}
