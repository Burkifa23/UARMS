#pragma once
// Course Offerings  (tables: course_offerings + offering_interns)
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

	public ref class frmOfferings : public System::Windows::Forms::Form
	{
	public:
		frmOfferings(void)
		{
			InitializeComponent();
			try {
				LoadTerms();
				LoadCourses();
				cboLecturer->DataSource = FacultyByRole("LECTURER");
				cboLecturer->DisplayMember = "full_name";
				cboLecturer->ValueMember = "person_id";
				cboLecturer->SelectedIndex = -1;
				clbInterns->DataSource = FacultyByRole("FACULTY_INTERN");
				clbInterns->DisplayMember = "full_name";
				clbInterns->ValueMember = "person_id";
				ready = true;
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmOfferings()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		int selectedId = 0;
		// stops cboTerm's event firing while the form is still loading
		bool ready = false;

		System::Windows::Forms::Label^ lblTerm;
		System::Windows::Forms::ComboBox^ cboTerm;
		System::Windows::Forms::Label^ lblCourse;
		System::Windows::Forms::ComboBox^ cboCourse;
		System::Windows::Forms::Label^ lblSection;
		System::Windows::Forms::TextBox^ txtSection;
		System::Windows::Forms::Label^ lblCapacity;
		System::Windows::Forms::NumericUpDown^ nudCapacity;
		System::Windows::Forms::Label^ lblLecturer;
		System::Windows::Forms::ComboBox^ cboLecturer;
		System::Windows::Forms::Label^ lblInterns;
		System::Windows::Forms::CheckedListBox^ clbInterns;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnCancelOffering;
		System::Windows::Forms::Button^ btnClear;
		System::Windows::Forms::Button^ btnClose;
		System::Windows::Forms::DataGridView^ dgvOfferings;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvOfferingsHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvOfferingsCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvOfferingsAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblTerm = (gcnew System::Windows::Forms::Label());
			this->cboTerm = (gcnew System::Windows::Forms::ComboBox());
			this->lblCourse = (gcnew System::Windows::Forms::Label());
			this->cboCourse = (gcnew System::Windows::Forms::ComboBox());
			this->lblSection = (gcnew System::Windows::Forms::Label());
			this->txtSection = (gcnew System::Windows::Forms::TextBox());
			this->lblCapacity = (gcnew System::Windows::Forms::Label());
			this->nudCapacity = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblLecturer = (gcnew System::Windows::Forms::Label());
			this->cboLecturer = (gcnew System::Windows::Forms::ComboBox());
			this->lblInterns = (gcnew System::Windows::Forms::Label());
			this->clbInterns = (gcnew System::Windows::Forms::CheckedListBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnCancelOffering = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->dgvOfferings = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCapacity))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOfferings))->BeginInit();
			this->SuspendLayout();
			//
			// term (top) - also the term new offerings go into
			//
			this->lblTerm->AutoSize = true;
			this->lblTerm->Location = System::Drawing::Point(30, 25);
			this->lblTerm->Name = L"lblTerm";
			this->lblTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblTerm->Text = L"Term:";
			this->cboTerm->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboTerm->Location = System::Drawing::Point(140, 22);
			this->cboTerm->Name = L"cboTerm";
			this->cboTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboTerm->Size = System::Drawing::Size(260, 26);
			this->cboTerm->TabIndex = 0;
			this->cboTerm->SelectedIndexChanged += gcnew System::EventHandler(this, &frmOfferings::cboTerm_SelectedIndexChanged);
			//
			// left column
			//
			this->lblCourse->AutoSize = true;
			this->lblCourse->Location = System::Drawing::Point(30, 70);
			this->lblCourse->Name = L"lblCourse";
			this->lblCourse->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCourse->Text = L"Course:";
			this->cboCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboCourse->Location = System::Drawing::Point(140, 67);
			this->cboCourse->Name = L"cboCourse";
			this->cboCourse->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboCourse->Size = System::Drawing::Size(360, 26);
			this->cboCourse->TabIndex = 1;
			this->lblSection->AutoSize = true;
			this->lblSection->Location = System::Drawing::Point(30, 105);
			this->lblSection->Name = L"lblSection";
			this->lblSection->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblSection->Text = L"Section:";
			this->txtSection->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtSection->Location = System::Drawing::Point(140, 102);
			this->txtSection->MaxLength = 5;
			this->txtSection->Name = L"txtSection";
			this->txtSection->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtSection->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtSection->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtSection->Size = System::Drawing::Size(60, 24);
			this->txtSection->TabIndex = 2;
			this->txtSection->Text = L"A";
			this->lblCapacity->AutoSize = true;
			this->lblCapacity->Location = System::Drawing::Point(240, 105);
			this->lblCapacity->Name = L"lblCapacity";
			this->lblCapacity->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCapacity->Text = L"Capacity:";
			this->nudCapacity->Location = System::Drawing::Point(320, 102);
			this->nudCapacity->Maximum = System::Decimal(500);
			this->nudCapacity->Minimum = System::Decimal(1);
			this->nudCapacity->Name = L"nudCapacity";
			this->nudCapacity->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudCapacity->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudCapacity->Size = System::Drawing::Size(80, 24);
			this->nudCapacity->TabIndex = 3;
			this->nudCapacity->Value = System::Decimal(45);
			this->lblLecturer->AutoSize = true;
			this->lblLecturer->Location = System::Drawing::Point(30, 140);
			this->lblLecturer->Name = L"lblLecturer";
			this->lblLecturer->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblLecturer->Text = L"Lecturer:";
			this->cboLecturer->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboLecturer->Location = System::Drawing::Point(140, 137);
			this->cboLecturer->Name = L"cboLecturer";
			this->cboLecturer->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboLecturer->Size = System::Drawing::Size(260, 26);
			this->cboLecturer->TabIndex = 4;
			//
			// right column: faculty interns
			//
			this->lblInterns->AutoSize = true;
			this->lblInterns->Location = System::Drawing::Point(530, 45);
			this->lblInterns->Name = L"lblInterns";
			this->lblInterns->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblInterns->Text = L"Faculty Interns (tick):";
			this->clbInterns->CheckOnClick = true;
			this->clbInterns->Location = System::Drawing::Point(530, 70);
			this->clbInterns->Name = L"clbInterns";
			this->clbInterns->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->clbInterns->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->clbInterns->Size = System::Drawing::Size(260, 92);
			this->clbInterns->TabIndex = 5;
			//
			// buttons (y = 185)
			//
			this->btnSave->Location = System::Drawing::Point(140, 185);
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
			this->btnSave->Click += gcnew System::EventHandler(this, &frmOfferings::btnSave_Click);
			this->btnUpdate->Location = System::Drawing::Point(240, 185);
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
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmOfferings::btnUpdate_Click);
			this->btnCancelOffering->Location = System::Drawing::Point(340, 185);
			this->btnCancelOffering->Name = L"btnCancelOffering";
			this->btnCancelOffering->BackColor = System::Drawing::Color::White;
			this->btnCancelOffering->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnCancelOffering->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnCancelOffering->FlatAppearance->BorderSize = 1;
			this->btnCancelOffering->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnCancelOffering->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnCancelOffering->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnCancelOffering->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnCancelOffering->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnCancelOffering->UseVisualStyleBackColor = false;
			this->btnCancelOffering->Size = System::Drawing::Size(150, 32);
			this->btnCancelOffering->TabIndex = 8;
			this->btnCancelOffering->Text = L"Cancel &Offering";
			this->btnCancelOffering->Click += gcnew System::EventHandler(this, &frmOfferings::btnCancelOffering_Click);
			this->btnClear->Location = System::Drawing::Point(495, 185);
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
			this->btnClear->Click += gcnew System::EventHandler(this, &frmOfferings::btnClear_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(595, 185);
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
			// dgvOfferings
			//
			this->dgvOfferings->AllowUserToAddRows = false;
			this->dgvOfferings->AllowUserToDeleteRows = false;
			this->dgvOfferings->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvOfferings->Location = System::Drawing::Point(30, 235);
			this->dgvOfferings->MultiSelect = false;
			this->dgvOfferings->Name = L"dgvOfferings";
			this->dgvOfferings->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvOfferingsAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvOfferings->AlternatingRowsDefaultCellStyle = dgvOfferingsAltStyle;
			this->dgvOfferings->BackgroundColor = System::Drawing::Color::White;
			this->dgvOfferings->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvOfferings->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvOfferings->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvOfferingsHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvOfferingsHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvOfferingsHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvOfferingsHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvOfferingsHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvOfferingsHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvOfferingsHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvOfferings->ColumnHeadersDefaultCellStyle = dgvOfferingsHeaderStyle;
			this->dgvOfferings->ColumnHeadersHeight = 36;
			this->dgvOfferings->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvOfferingsCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvOfferingsCellStyle->BackColor = System::Drawing::Color::White;
			dgvOfferingsCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvOfferingsCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvOfferingsCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvOfferingsCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvOfferingsCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvOfferingsCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvOfferings->DefaultCellStyle = dgvOfferingsCellStyle;
			this->dgvOfferings->EnableHeadersVisualStyles = false;
			this->dgvOfferings->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvOfferings->RowTemplate->Height = 30;
			this->dgvOfferings->ReadOnly = true;
			this->dgvOfferings->RowHeadersVisible = false;
			this->dgvOfferings->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvOfferings->Size = System::Drawing::Size(760, 250);
			this->dgvOfferings->TabIndex = 11;
			this->dgvOfferings->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmOfferings::dgvOfferings_CellClick);
			//
			// frmOfferings
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(820, 510);
			this->Controls->Add(this->dgvOfferings);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnCancelOffering);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->clbInterns);
			this->Controls->Add(this->lblInterns);
			this->Controls->Add(this->cboLecturer);
			this->Controls->Add(this->lblLecturer);
			this->Controls->Add(this->nudCapacity);
			this->Controls->Add(this->lblCapacity);
			this->Controls->Add(this->txtSection);
			this->Controls->Add(this->lblSection);
			this->Controls->Add(this->cboCourse);
			this->Controls->Add(this->lblCourse);
			this->Controls->Add(this->cboTerm);
			this->Controls->Add(this->lblTerm);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmOfferings";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Course Offerings";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCapacity))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOfferings))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// loading

		void LoadTerms()
		{
			DataTable^ terms = DatabaseManager::Query(
				"SELECT term_id, CONCAT(academic_year, ' ', term_type, IF(is_current, '  (current)', '')) AS label, is_current "
				"FROM terms ORDER BY start_date DESC");
			cboTerm->DataSource = terms;
			cboTerm->DisplayMember = "label";
			cboTerm->ValueMember = "term_id";
			// start on the current term
			for (int i = 0; i < terms->Rows->Count; i++) {
				DataRow^ row = terms->Rows[i];
				if (Convert::ToBoolean(row["is_current"])) cboTerm->SelectedIndex = i;
			}
		}

		void LoadCourses()
		{
			cboCourse->DataSource = DatabaseManager::Query(
				"SELECT course_id, CONCAT(course_code, ' - ', title) AS label FROM courses "
				"WHERE is_active = 1 ORDER BY course_code");
			cboCourse->DisplayMember = "label";
			cboCourse->ValueMember = "course_id";
			cboCourse->SelectedIndex = -1;
		}

		// role = 'LECTURER' or 'FACULTY_INTERN'
		static DataTable^ FacultyByRole(String^ role)
		{
			return DatabaseManager::Query(
				"SELECT f.person_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name "
				"FROM faculty f JOIN people p ON p.person_id = f.person_id "
				"JOIN users u ON u.user_id = p.user_id "
				"WHERE u.role = @r AND u.is_active = 1 ORDER BY full_name", "@r", role);
		}

		void LoadGrid()
		{
			if (!ready || cboTerm->SelectedIndex == -1) return;
			dgvOfferings->DataSource = DatabaseManager::Query(
				"SELECT o.offering_id AS ID, c.course_code AS Code, c.title AS Title, o.section AS Section, "
				"       CONCAT(p.first_name, ' ', p.last_name) AS Lecturer, "
				"       (SELECT GROUP_CONCAT(CONCAT(ip.first_name, ' ', ip.last_name) SEPARATOR ', ') "
				"          FROM offering_interns oi JOIN people ip ON ip.person_id = oi.intern_id "
				"         WHERE oi.offering_id = o.offering_id) AS FIs, "
				"       CONCAT(CAST((SELECT COUNT(*) FROM enrollments e WHERE e.offering_id = o.offering_id "
				"               AND e.status IN ('REGISTERED','COMPLETED')) AS CHAR), ' / ', CAST(o.capacity AS CHAR)) AS Enrolled, "
				"       o.status AS Status, o.course_id AS CourseId, o.lecturer_id AS LecturerId, o.capacity AS Cap "
				"FROM course_offerings o "
				"JOIN courses c ON c.course_id = o.course_id "
				"JOIN people p ON p.person_id = o.lecturer_id "
				"WHERE o.term_id = @t ORDER BY c.course_code, o.section",
				"@t", cboTerm->SelectedValue);
			for each (String ^ hidden in gcnew cli::array<String^>{ "ID", "CourseId", "LecturerId", "Cap" })
				dgvOfferings->Columns[hidden]->Visible = false;
		}

		void ClearFields()
		{
			selectedId = 0;
			cboCourse->SelectedIndex = -1;
			txtSection->Text = "A";
			nudCapacity->Value = 45;
			cboLecturer->SelectedIndex = -1;
			for (int i = 0; i < clbInterns->Items->Count; i++) clbInterns->SetItemChecked(i, false);
		}

		bool InputIsValid()
		{
			if (cboTerm->SelectedIndex == -1 || cboCourse->SelectedIndex == -1 ||
				cboLecturer->SelectedIndex == -1 || txtSection->Text->Trim() == "") {
				MessageBox::Show("Please choose a term, course, section and lecturer.", "Missing data",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		void ShowError(Exception^ ex)
		{
			if (DatabaseManager::IsDuplicateError(ex))
				MessageBox::Show("This course already has that section in this term.", "Duplicate",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			else
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		void SaveInterns(MySqlTransaction^ tx, int offeringId)
		{
			DatabaseManager::Execute(tx, "DELETE FROM offering_interns WHERE offering_id = @o", "@o", offeringId);
			for each (DataRowView ^ item in clbInterns->CheckedItems)
				DatabaseManager::Execute(tx,
					"INSERT INTO offering_interns (offering_id, intern_id) VALUES (@o, @i)",
					"@o", offeringId, "@i", item["person_id"]);
		}

		// Save (id = 0) or update (id > 0) the offering and its interns together
		void SaveOffering(int id)
		{
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				if (id == 0) {
					id = DatabaseManager::Insert(tx,
						"INSERT INTO course_offerings (course_id, term_id, lecturer_id, section, capacity) "
						"VALUES (@c, @t, @l, @s, @cap)",
						"@c", cboCourse->SelectedValue, "@t", cboTerm->SelectedValue, "@l", cboLecturer->SelectedValue,
						"@s", txtSection->Text->Trim(), "@cap", nudCapacity->Value);
				}
				else {
					DatabaseManager::Execute(tx,
						"UPDATE course_offerings SET course_id = @c, lecturer_id = @l, section = @s, capacity = @cap "
						"WHERE offering_id = @id",
						"@c", cboCourse->SelectedValue, "@l", cboLecturer->SelectedValue,
						"@s", txtSection->Text->Trim(), "@cap", nudCapacity->Value, "@id", id);
				}
				SaveInterns(tx, id);
				tx->Commit();

				MessageBox::Show("Offering saved.", "Saved");
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		// events

		System::Void cboTerm_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
		{
			try { ClearFields(); LoadGrid(); }
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void dgvOfferings_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex < 0) return;
			DataGridViewRow^ row = dgvOfferings->Rows[e->RowIndex];
			selectedId = Convert::ToInt32(row->Cells["ID"]->Value);
			cboCourse->SelectedValue = row->Cells["CourseId"]->Value;
			txtSection->Text = row->Cells["Section"]->Value->ToString();
			nudCapacity->Value = Convert::ToDecimal(row->Cells["Cap"]->Value);
			cboLecturer->SelectedValue = row->Cells["LecturerId"]->Value;

			DataTable^ interns = DatabaseManager::Query(
				"SELECT intern_id FROM offering_interns WHERE offering_id = @o", "@o", selectedId);
			List<int>^ ids = gcnew List<int>();
			for each (DataRow ^ r in interns->Rows) ids->Add(Convert::ToInt32(r[0]));
			for (int i = 0; i < clbInterns->Items->Count; i++) {
				DataRowView^ item = safe_cast<DataRowView^>(clbInterns->Items[i]);
				clbInterns->SetItemChecked(i, ids->Contains(Convert::ToInt32(item["person_id"])));
			}
		}

		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (InputIsValid()) SaveOffering(0);
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) { MessageBox::Show("Click an offering in the list first.", "Nothing selected"); return; }
			if (InputIsValid()) SaveOffering(selectedId);
		}

		// The brief's data-integrity case: what happens to enrolled students?
		System::Void btnCancelOffering_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedId == 0) { MessageBox::Show("Click an offering in the list first.", "Nothing selected"); return; }
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				int enrolled = Convert::ToInt32(DatabaseManager::Scalar(
					"SELECT COUNT(*) FROM enrollments WHERE offering_id = @o AND status = 'REGISTERED'",
					"@o", selectedId));
				if (MessageBox::Show("This offering has " + enrolled + " registered student(s).\n"
					"Cancelling will mark all their enrolments as DROPPED. Continue?", "Cancel offering",
					MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes)
					return;

				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				DatabaseManager::Execute(tx,
					"UPDATE enrollments SET status = 'DROPPED' WHERE offering_id = @o AND status = 'REGISTERED'",
					"@o", selectedId);
				DatabaseManager::Execute(tx,
					"UPDATE course_offerings SET status = 'CANCELLED' WHERE offering_id = @o", "@o", selectedId);
				tx->Commit();

				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) { ClearFields(); }
	};
}
