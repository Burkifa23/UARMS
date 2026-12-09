#pragma once
// Departments: Create / Read / Update / Delete  (table: departments)
#include "DatabaseManager.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmDepartment : public System::Windows::Forms::Form
	{
	public:
		frmDepartment(void)
		{
			InitializeComponent();
			try {
				LoadHeads();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmDepartment()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		// department_id of the row clicked in the grid (0 = none)
		int selectedId = 0;

		System::Windows::Forms::Label^ lblCode;
		System::Windows::Forms::TextBox^ txtCode;
		System::Windows::Forms::Label^ lblName;
		System::Windows::Forms::TextBox^ txtName;
		System::Windows::Forms::Label^ lblHead;
		System::Windows::Forms::ComboBox^ cboHead;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnDelete;
		System::Windows::Forms::Button^ btnClear;
		System::Windows::Forms::Button^ btnClose;
		System::Windows::Forms::Label^ lblFind;
		System::Windows::Forms::TextBox^ txtFind;
		System::Windows::Forms::Button^ btnFind;
		System::Windows::Forms::DataGridView^ dgvDepartments;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvDepartmentsHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvDepartmentsCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvDepartmentsAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblCode = (gcnew System::Windows::Forms::Label());
			this->txtCode = (gcnew System::Windows::Forms::TextBox());
			this->lblName = (gcnew System::Windows::Forms::Label());
			this->txtName = (gcnew System::Windows::Forms::TextBox());
			this->lblHead = (gcnew System::Windows::Forms::Label());
			this->cboHead = (gcnew System::Windows::Forms::ComboBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->lblFind = (gcnew System::Windows::Forms::Label());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->dgvDepartments = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvDepartments))->BeginInit();
			this->SuspendLayout();
			//
			// lblCode
			//
			this->lblCode->AutoSize = true;
			this->lblCode->Location = System::Drawing::Point(30, 25);
			this->lblCode->Name = L"lblCode";
			this->lblCode->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCode->Text = L"Code:";
			//
			// txtCode
			//
			this->txtCode->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtCode->Location = System::Drawing::Point(140, 22);
			this->txtCode->MaxLength = 10;
			this->txtCode->Name = L"txtCode";
			this->txtCode->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtCode->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtCode->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtCode->Size = System::Drawing::Size(120, 24);
			this->txtCode->TabIndex = 0;
			//
			// lblName
			//
			this->lblName->AutoSize = true;
			this->lblName->Location = System::Drawing::Point(30, 60);
			this->lblName->Name = L"lblName";
			this->lblName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblName->Text = L"Name:";
			//
			// txtName
			//
			this->txtName->Location = System::Drawing::Point(140, 57);
			this->txtName->MaxLength = 200;
			this->txtName->Name = L"txtName";
			this->txtName->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtName->Size = System::Drawing::Size(495, 24);
			this->txtName->TabIndex = 1;
			//
			// lblHead
			//
			this->lblHead->AutoSize = true;
			this->lblHead->Location = System::Drawing::Point(30, 95);
			this->lblHead->Name = L"lblHead";
			this->lblHead->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblHead->Text = L"Head (HOD):";
			//
			// cboHead
			//
			this->cboHead->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboHead->Location = System::Drawing::Point(140, 92);
			this->cboHead->Name = L"cboHead";
			this->cboHead->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboHead->Size = System::Drawing::Size(300, 26);
			this->cboHead->TabIndex = 2;
			//
			// buttons
			//
			this->btnSave->Location = System::Drawing::Point(140, 135);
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
			this->btnSave->TabIndex = 3;
			this->btnSave->Text = L"&Save";
			this->btnSave->Click += gcnew System::EventHandler(this, &frmDepartment::btnSave_Click);
			this->btnUpdate->Location = System::Drawing::Point(240, 135);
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
			this->btnUpdate->TabIndex = 4;
			this->btnUpdate->Text = L"&Update";
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmDepartment::btnUpdate_Click);
			this->btnDelete->Location = System::Drawing::Point(340, 135);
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
			this->btnDelete->TabIndex = 5;
			this->btnDelete->Text = L"&Delete";
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmDepartment::btnDelete_Click);
			this->btnClear->Location = System::Drawing::Point(440, 135);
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
			this->btnClear->TabIndex = 6;
			this->btnClear->Text = L"C&lear";
			this->btnClear->Click += gcnew System::EventHandler(this, &frmDepartment::btnClear_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(540, 135);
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
			this->btnClose->TabIndex = 7;
			this->btnClose->Text = L"Close";
			//
			// lblFind / txtFind / btnFind
			//
			this->lblFind->AutoSize = true;
			this->lblFind->Location = System::Drawing::Point(30, 188);
			this->lblFind->Name = L"lblFind";
			this->lblFind->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFind->Text = L"Search:";
			this->txtFind->Location = System::Drawing::Point(140, 185);
			this->txtFind->Name = L"txtFind";
			this->txtFind->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtFind->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtFind->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtFind->Size = System::Drawing::Size(300, 24);
			this->txtFind->TabIndex = 8;
			this->btnFind->Location = System::Drawing::Point(450, 182);
			this->btnFind->Name = L"btnFind";
			this->btnFind->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnFind->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnFind->FlatAppearance->BorderSize = 0;
			this->btnFind->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnFind->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnFind->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnFind->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnFind->ForeColor = System::Drawing::Color::White;
			this->btnFind->UseVisualStyleBackColor = false;
			this->btnFind->Size = System::Drawing::Size(85, 30);
			this->btnFind->TabIndex = 9;
			this->btnFind->Text = L"&Find";
			this->btnFind->Click += gcnew System::EventHandler(this, &frmDepartment::btnFind_Click);
			//
			// dgvDepartments
			//
			this->dgvDepartments->AllowUserToAddRows = false;
			this->dgvDepartments->AllowUserToDeleteRows = false;
			this->dgvDepartments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvDepartments->Location = System::Drawing::Point(30, 225);
			this->dgvDepartments->MultiSelect = false;
			this->dgvDepartments->Name = L"dgvDepartments";
			this->dgvDepartments->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvDepartmentsAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvDepartments->AlternatingRowsDefaultCellStyle = dgvDepartmentsAltStyle;
			this->dgvDepartments->BackgroundColor = System::Drawing::Color::White;
			this->dgvDepartments->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvDepartments->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvDepartments->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvDepartmentsHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvDepartmentsHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvDepartmentsHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvDepartmentsHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvDepartmentsHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvDepartmentsHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvDepartmentsHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvDepartments->ColumnHeadersDefaultCellStyle = dgvDepartmentsHeaderStyle;
			this->dgvDepartments->ColumnHeadersHeight = 36;
			this->dgvDepartments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvDepartmentsCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvDepartmentsCellStyle->BackColor = System::Drawing::Color::White;
			dgvDepartmentsCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvDepartmentsCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvDepartmentsCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvDepartmentsCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvDepartmentsCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvDepartmentsCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvDepartments->DefaultCellStyle = dgvDepartmentsCellStyle;
			this->dgvDepartments->EnableHeadersVisualStyles = false;
			this->dgvDepartments->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvDepartments->RowTemplate->Height = 30;
			this->dgvDepartments->ReadOnly = true;
			this->dgvDepartments->RowHeadersVisible = false;
			this->dgvDepartments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvDepartments->Size = System::Drawing::Size(605, 230);
			this->dgvDepartments->TabIndex = 10;
			this->dgvDepartments->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmDepartment::dgvDepartments_CellClick);
			//
			// frmDepartment
			//
			this->AcceptButton = this->btnFind;
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(665, 480);
			this->Controls->Add(this->dgvDepartments);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->lblFind);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->cboHead);
			this->Controls->Add(this->lblHead);
			this->Controls->Add(this->txtName);
			this->Controls->Add(this->lblName);
			this->Controls->Add(this->txtCode);
			this->Controls->Add(this->lblCode);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmDepartment";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Departments";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvDepartments))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// loading

		// Heads of department are chosen from the lecturers
		void LoadHeads()
		{
			cboHead->DataSource = DatabaseManager::Query(
				"SELECT f.person_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name "
				"FROM faculty f JOIN people p ON p.person_id = f.person_id "
				"JOIN users u ON u.user_id = p.user_id "
				"WHERE u.role = 'LECTURER' ORDER BY full_name");
			cboHead->DisplayMember = "full_name";
			cboHead->ValueMember = "person_id";
			// no head chosen yet
			cboHead->SelectedIndex = -1;
		}

		void LoadGrid()
		{
			dgvDepartments->DataSource = DatabaseManager::Query(
				"SELECT d.department_id AS ID, d.code AS Code, d.name AS Name, "
				"       CONCAT(p.first_name, ' ', p.last_name) AS Head, d.head_person_id AS HeadId "
				"FROM departments d LEFT JOIN people p ON p.person_id = d.head_person_id "
				"WHERE d.code LIKE @s OR d.name LIKE @s ORDER BY d.code",
				"@s", "%" + txtFind->Text->Trim() + "%");
			dgvDepartments->Columns["ID"]->Visible = false;
			dgvDepartments->Columns["HeadId"]->Visible = false;
		}

		void ClearFields()
		{
			selectedId = 0;
			txtCode->Clear();
			txtName->Clear();
			cboHead->SelectedIndex = -1;
			txtCode->Focus();
		}

		bool InputIsValid()
		{
			if (txtCode->Text->Trim() == "" || txtName->Text->Trim() == "") {
				MessageBox::Show("Please enter the department code and name.", "Missing data",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		// ComboBox value, or NULL when no head is selected
		Object^ HeadValue()
		{
			return cboHead->SelectedIndex == -1 ? (Object^)DBNull::Value : cboHead->SelectedValue;
		}

		void ShowError(Exception^ ex)
		{
			if (DatabaseManager::IsDuplicateError(ex))
				MessageBox::Show("A department with this code already exists.", "Duplicate",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			else
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// events

		System::Void dgvDepartments_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			// header clicked
			if (e->RowIndex < 0) return;
			DataGridViewRow^ row = dgvDepartments->Rows[e->RowIndex];
			selectedId = Convert::ToInt32(row->Cells["ID"]->Value);
			txtCode->Text = row->Cells["Code"]->Value->ToString();
			txtName->Text = row->Cells["Name"]->Value->ToString();
			if (row->Cells["HeadId"]->Value == DBNull::Value) cboHead->SelectedIndex = -1;
			else cboHead->SelectedValue = row->Cells["HeadId"]->Value;
		}

		// CREATE
		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (!InputIsValid()) return;
			try {
				DatabaseManager::Execute(
					"INSERT INTO departments (code, name, head_person_id) VALUES (@c, @n, @h)",
					"@c", txtCode->Text->Trim(), "@n", txtName->Text->Trim(), "@h", HeadValue());
				MessageBox::Show("Department saved.", "Saved");
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// UPDATE
		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) {
				MessageBox::Show("Click a department in the list first.", "Nothing selected");
				return;
			}
			if (!InputIsValid()) return;
			try {
				DatabaseManager::Execute(
					"UPDATE departments SET code = @c, name = @n, head_person_id = @h WHERE department_id = @id",
					"@c", txtCode->Text->Trim(), "@n", txtName->Text->Trim(), "@h", HeadValue(), "@id", selectedId);
				MessageBox::Show("Department updated.", "Updated");
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// DELETE
		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) {
				MessageBox::Show("Click a department in the list first.", "Nothing selected");
				return;
			}
			if (MessageBox::Show("Delete department " + txtCode->Text + "?", "Confirm",
				MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes)
				return;
			try {
				DatabaseManager::Execute("DELETE FROM departments WHERE department_id = @id", "@id", selectedId);
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (DatabaseManager::IsForeignKeyError(ex))
					MessageBox::Show("Cannot delete: programmes, courses or staff still belong to this department.",
						"In use", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				else ShowError(ex);
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) { ClearFields(); }

		// READ (search by code or name)
		System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadGrid(); }
			catch (Exception^ ex) { ShowError(ex); }
		}
	};
}
