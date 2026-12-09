#pragma once
// Courses: CRUD  (tables: courses + course_prerequisites)
#include "DatabaseManager.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmCourses : public System::Windows::Forms::Form
	{
	public:
		frmCourses(void)
		{
			InitializeComponent();
			cboLevel->Items->AddRange(gcnew cli::array<Object^>{ 100, 200, 300, 400, 500, 600, 700 });
			try {
				LoadDepartments();
				LoadPrerequisiteList();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmCourses()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		int selectedId = 0;

		System::Windows::Forms::Label^ lblCode;
		System::Windows::Forms::TextBox^ txtCode;
		System::Windows::Forms::Label^ lblTitle;
		System::Windows::Forms::TextBox^ txtTitle;
		System::Windows::Forms::Label^ lblDepartment;
		System::Windows::Forms::ComboBox^ cboDepartment;
		System::Windows::Forms::Label^ lblLevel;
		System::Windows::Forms::ComboBox^ cboLevel;
		System::Windows::Forms::Label^ lblCredits;
		System::Windows::Forms::NumericUpDown^ nudCredits;
		System::Windows::Forms::CheckBox^ chkActive;
		System::Windows::Forms::Label^ lblPrereqs;
		System::Windows::Forms::CheckedListBox^ clbPrereqs;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnDelete;
		System::Windows::Forms::Button^ btnClear;
		System::Windows::Forms::Button^ btnClose;
		System::Windows::Forms::DataGridView^ dgvCourses;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvCoursesHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvCoursesCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvCoursesAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblCode = (gcnew System::Windows::Forms::Label());
			this->txtCode = (gcnew System::Windows::Forms::TextBox());
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->txtTitle = (gcnew System::Windows::Forms::TextBox());
			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblLevel = (gcnew System::Windows::Forms::Label());
			this->cboLevel = (gcnew System::Windows::Forms::ComboBox());
			this->lblCredits = (gcnew System::Windows::Forms::Label());
			this->nudCredits = (gcnew System::Windows::Forms::NumericUpDown());
			this->chkActive = (gcnew System::Windows::Forms::CheckBox());
			this->lblPrereqs = (gcnew System::Windows::Forms::Label());
			this->clbPrereqs = (gcnew System::Windows::Forms::CheckedListBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->dgvCourses = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCredits))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCourses))->BeginInit();
			this->SuspendLayout();
			//
			// left column: labels x = 30, inputs x = 140
			//
			this->lblCode->AutoSize = true;
			this->lblCode->Location = System::Drawing::Point(30, 25);
			this->lblCode->Name = L"lblCode";
			this->lblCode->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCode->Text = L"Course code:";
			this->txtCode->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtCode->Location = System::Drawing::Point(140, 22);
			this->txtCode->MaxLength = 10;
			this->txtCode->Name = L"txtCode";
			this->txtCode->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtCode->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtCode->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtCode->Size = System::Drawing::Size(120, 24);
			this->txtCode->TabIndex = 0;
			this->lblTitle->AutoSize = true;
			this->lblTitle->Location = System::Drawing::Point(30, 60);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblTitle->Text = L"Title:";
			this->txtTitle->Location = System::Drawing::Point(140, 57);
			this->txtTitle->MaxLength = 300;
			this->txtTitle->Name = L"txtTitle";
			this->txtTitle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtTitle->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtTitle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtTitle->Size = System::Drawing::Size(360, 24);
			this->txtTitle->TabIndex = 1;
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Location = System::Drawing::Point(30, 95);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDepartment->Text = L"Department:";
			this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDepartment->Location = System::Drawing::Point(140, 92);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboDepartment->Size = System::Drawing::Size(360, 26);
			this->cboDepartment->TabIndex = 2;
			this->lblLevel->AutoSize = true;
			this->lblLevel->Location = System::Drawing::Point(30, 130);
			this->lblLevel->Name = L"lblLevel";
			this->lblLevel->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblLevel->Text = L"Level:";
			this->cboLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboLevel->Location = System::Drawing::Point(140, 127);
			this->cboLevel->Name = L"cboLevel";
			this->cboLevel->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboLevel->Size = System::Drawing::Size(100, 26);
			this->cboLevel->TabIndex = 3;
			this->lblCredits->AutoSize = true;
			this->lblCredits->Location = System::Drawing::Point(260, 130);
			this->lblCredits->Name = L"lblCredits";
			this->lblCredits->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCredits->Text = L"Credits:";
			this->nudCredits->DecimalPlaces = 1;
			this->nudCredits->Increment = System::Decimal(0.5);
			this->nudCredits->Location = System::Drawing::Point(330, 127);
			this->nudCredits->Maximum = System::Decimal(4);
			this->nudCredits->Minimum = System::Decimal(0.5);
			this->nudCredits->Name = L"nudCredits";
			this->nudCredits->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudCredits->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudCredits->Size = System::Drawing::Size(70, 24);
			this->nudCredits->TabIndex = 4;
			this->nudCredits->Value = System::Decimal(1);
			this->chkActive->AutoSize = true;
			this->chkActive->Checked = true;
			this->chkActive->Location = System::Drawing::Point(420, 128);
			this->chkActive->Name = L"chkActive";
			this->chkActive->TabIndex = 5;
			this->chkActive->Text = L"Active";
			//
			// right column: prerequisites
			//
			this->lblPrereqs->AutoSize = true;
			this->lblPrereqs->Location = System::Drawing::Point(530, 25);
			this->lblPrereqs->Name = L"lblPrereqs";
			this->lblPrereqs->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPrereqs->Text = L"Prerequisites (tick):";
			this->clbPrereqs->CheckOnClick = true;
			this->clbPrereqs->Location = System::Drawing::Point(530, 50);
			this->clbPrereqs->Name = L"clbPrereqs";
			this->clbPrereqs->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->clbPrereqs->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->clbPrereqs->Size = System::Drawing::Size(300, 104);
			this->clbPrereqs->TabIndex = 6;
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
			this->btnSave->TabIndex = 7;
			this->btnSave->Text = L"&Save";
			this->btnSave->Click += gcnew System::EventHandler(this, &frmCourses::btnSave_Click);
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
			this->btnUpdate->TabIndex = 8;
			this->btnUpdate->Text = L"&Update";
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmCourses::btnUpdate_Click);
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
			this->btnDelete->TabIndex = 9;
			this->btnDelete->Text = L"&Delete";
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmCourses::btnDelete_Click);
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
			this->btnClear->TabIndex = 10;
			this->btnClear->Text = L"C&lear";
			this->btnClear->Click += gcnew System::EventHandler(this, &frmCourses::btnClear_Click);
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
			this->btnClose->TabIndex = 11;
			this->btnClose->Text = L"Close";
			//
			// dgvCourses
			//
			this->dgvCourses->AllowUserToAddRows = false;
			this->dgvCourses->AllowUserToDeleteRows = false;
			this->dgvCourses->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvCourses->Location = System::Drawing::Point(30, 220);
			this->dgvCourses->MultiSelect = false;
			this->dgvCourses->Name = L"dgvCourses";
			this->dgvCourses->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvCoursesAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvCourses->AlternatingRowsDefaultCellStyle = dgvCoursesAltStyle;
			this->dgvCourses->BackgroundColor = System::Drawing::Color::White;
			this->dgvCourses->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvCourses->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvCourses->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvCoursesHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvCoursesHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvCoursesHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvCoursesHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvCoursesHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvCoursesHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvCoursesHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvCourses->ColumnHeadersDefaultCellStyle = dgvCoursesHeaderStyle;
			this->dgvCourses->ColumnHeadersHeight = 36;
			this->dgvCourses->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvCoursesCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvCoursesCellStyle->BackColor = System::Drawing::Color::White;
			dgvCoursesCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvCoursesCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvCoursesCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvCoursesCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvCoursesCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvCoursesCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvCourses->DefaultCellStyle = dgvCoursesCellStyle;
			this->dgvCourses->EnableHeadersVisualStyles = false;
			this->dgvCourses->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvCourses->RowTemplate->Height = 30;
			this->dgvCourses->ReadOnly = true;
			this->dgvCourses->RowHeadersVisible = false;
			this->dgvCourses->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvCourses->Size = System::Drawing::Size(800, 260);
			this->dgvCourses->TabIndex = 12;
			this->dgvCourses->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmCourses::dgvCourses_CellClick);
			//
			// frmCourses
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(860, 505);
			this->Controls->Add(this->dgvCourses);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->clbPrereqs);
			this->Controls->Add(this->lblPrereqs);
			this->Controls->Add(this->chkActive);
			this->Controls->Add(this->nudCredits);
			this->Controls->Add(this->lblCredits);
			this->Controls->Add(this->cboLevel);
			this->Controls->Add(this->lblLevel);
			this->Controls->Add(this->cboDepartment);
			this->Controls->Add(this->lblDepartment);
			this->Controls->Add(this->txtTitle);
			this->Controls->Add(this->lblTitle);
			this->Controls->Add(this->txtCode);
			this->Controls->Add(this->lblCode);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmCourses";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Courses";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCredits))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCourses))->EndInit();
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

		// Every course can be ticked as a prerequisite of the one being edited
		void LoadPrerequisiteList()
		{
			clbPrereqs->DataSource = DatabaseManager::Query(
				"SELECT course_id, CONCAT(course_code, ' ', title) AS label FROM courses ORDER BY course_code");
			clbPrereqs->DisplayMember = "label";
			clbPrereqs->ValueMember = "course_id";
		}

		void LoadGrid()
		{
			dgvCourses->DataSource = DatabaseManager::Query(
				"SELECT c.course_id AS ID, c.course_code AS Code, c.title AS Title, c.credits AS Credits, "
				"       c.level AS Level, d.code AS Dept, c.is_active AS Active, c.department_id AS DeptId, "
				"       (SELECT GROUP_CONCAT(p.course_code ORDER BY p.course_code SEPARATOR ', ') "
				"          FROM course_prerequisites cp JOIN courses p ON p.course_id = cp.prereq_course_id "
				"         WHERE cp.course_id = c.course_id) AS Prerequisites "
				"FROM courses c JOIN departments d ON d.department_id = c.department_id "
				"ORDER BY c.course_code");
			dgvCourses->Columns["ID"]->Visible = false;
			dgvCourses->Columns["DeptId"]->Visible = false;
		}

		void ClearFields()
		{
			selectedId = 0;
			txtCode->Clear();
			txtTitle->Clear();
			cboDepartment->SelectedIndex = -1;
			cboLevel->SelectedIndex = -1;
			nudCredits->Value = 1;
			chkActive->Checked = true;
			for (int i = 0; i < clbPrereqs->Items->Count; i++) clbPrereqs->SetItemChecked(i, false);
		}

		bool InputIsValid()
		{
			if (txtCode->Text->Trim() == "" || txtTitle->Text->Trim() == "" ||
				cboDepartment->SelectedIndex == -1 || cboLevel->SelectedIndex == -1) {
				MessageBox::Show("Please fill in code, title, department and level.", "Missing data",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		void ShowError(Exception^ ex)
		{
			if (DatabaseManager::IsDuplicateError(ex))
				MessageBox::Show("A course with this code already exists.", "Duplicate",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			else
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// Writes the ticked prerequisites for one course (inside the caller's transaction)
		void SavePrerequisites(MySqlTransaction^ tx, int courseId)
		{
			DatabaseManager::Execute(tx, "DELETE FROM course_prerequisites WHERE course_id = @c", "@c", courseId);
			for each (DataRowView ^ item in clbPrereqs->CheckedItems) {
				int prereqId = Convert::ToInt32(item["course_id"]);
				// a course cannot require itself
				if (prereqId == courseId) continue;
				DatabaseManager::Execute(tx,
					"INSERT INTO course_prerequisites (course_id, prereq_course_id) VALUES (@c, @p)",
					"@c", courseId, "@p", prereqId);
			}
		}

		System::Void dgvCourses_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex < 0) return;
			DataGridViewRow^ row = dgvCourses->Rows[e->RowIndex];
			selectedId = Convert::ToInt32(row->Cells["ID"]->Value);
			txtCode->Text = row->Cells["Code"]->Value->ToString();
			txtTitle->Text = row->Cells["Title"]->Value->ToString();
			cboDepartment->SelectedValue = row->Cells["DeptId"]->Value;
			cboLevel->SelectedItem = Convert::ToInt32(row->Cells["Level"]->Value);
			nudCredits->Value = Convert::ToDecimal(row->Cells["Credits"]->Value);
			chkActive->Checked = Convert::ToBoolean(row->Cells["Active"]->Value);

			// tick this course's prerequisites
			DataTable^ prereqs = DatabaseManager::Query(
				"SELECT prereq_course_id FROM course_prerequisites WHERE course_id = @c", "@c", selectedId);
			List<int>^ ids = gcnew List<int>();
			for each (DataRow ^ r in prereqs->Rows) ids->Add(Convert::ToInt32(r[0]));
			for (int i = 0; i < clbPrereqs->Items->Count; i++) {
				DataRowView^ item = safe_cast<DataRowView^>(clbPrereqs->Items[i]);
				clbPrereqs->SetItemChecked(i, ids->Contains(Convert::ToInt32(item["course_id"])));
			}
		}

		// CREATE (course + prerequisites in one transaction)
		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (!InputIsValid()) return;
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				int newId = DatabaseManager::Insert(tx,
					"INSERT INTO courses (course_code, title, credits, level, department_id, is_active) "
					"VALUES (@code, @title, @cr, @lvl, @d, @a)",
					"@code", txtCode->Text->Trim(), "@title", txtTitle->Text->Trim(), "@cr", nudCredits->Value,
					"@lvl", cboLevel->SelectedItem, "@d", cboDepartment->SelectedValue, "@a", chkActive->Checked);
				SavePrerequisites(tx, newId);
				tx->Commit();

				MessageBox::Show("Course saved.", "Saved");
				// the new course can now be a prerequisite too
				LoadPrerequisiteList();
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				// nothing half-saved
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		// UPDATE
		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) { MessageBox::Show("Click a course in the list first.", "Nothing selected"); return; }
			if (!InputIsValid()) return;
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				DatabaseManager::Execute(tx,
					"UPDATE courses SET course_code = @code, title = @title, credits = @cr, level = @lvl, "
					"department_id = @d, is_active = @a WHERE course_id = @id",
					"@code", txtCode->Text->Trim(), "@title", txtTitle->Text->Trim(), "@cr", nudCredits->Value,
					"@lvl", cboLevel->SelectedItem, "@d", cboDepartment->SelectedValue, "@a", chkActive->Checked,
					"@id", selectedId);
				SavePrerequisites(tx, selectedId);
				tx->Commit();

				MessageBox::Show("Course updated.", "Updated");
				LoadPrerequisiteList();
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		// DELETE - or DEACTIVATE when the course has already been offered.
		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) { MessageBox::Show("Click a course in the list first.", "Nothing selected"); return; }
			try {
				int offerings = Convert::ToInt32(DatabaseManager::Scalar(
					"SELECT COUNT(*) FROM course_offerings WHERE course_id = @id", "@id", selectedId));

				if (offerings > 0) {
					if (MessageBox::Show(txtCode->Text + " has been offered " + offerings + " time(s), so its "
						"grades must be kept.\nDeactivate it instead (it will no longer be offered)?",
						"Cannot delete", MessageBoxButtons::YesNo, MessageBoxIcon::Question)
						== System::Windows::Forms::DialogResult::Yes) {
						DatabaseManager::Execute("UPDATE courses SET is_active = 0 WHERE course_id = @id", "@id", selectedId);
					}
				}
				else {
					if (MessageBox::Show("Delete course " + txtCode->Text + "?", "Confirm",
						MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes)
						return;
					DatabaseManager::Execute("DELETE FROM courses WHERE course_id = @id", "@id", selectedId);
					LoadPrerequisiteList();
				}
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (DatabaseManager::IsForeignKeyError(ex))
					MessageBox::Show("Cannot delete: this course is a core course of a programme.",
						"In use", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				else ShowError(ex);
			}
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) { ClearFields(); }
	};
}
