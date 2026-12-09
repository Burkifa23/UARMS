#pragma once
// Register Students (Admission Application Form)  -> users + people + students
#include "UserAccount.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Text::RegularExpressions;
	using namespace MySql::Data::MySqlClient;

	public ref class frmStudent : public System::Windows::Forms::Form
	{
	public:
		frmStudent(void)
		{
			InitializeComponent();
			cboGender->Items->AddRange(gcnew cli::array<Object^>{ "MALE", "FEMALE", "OTHER" });
			cboNationality->Items->AddRange(gcnew cli::array<Object^>{
				"Ghanaian", "Nigerian", "Kenyan", "Rwandan", "Ugandan", "Cameroonian", "Zimbabwean", "Other" });
			cboLevel->Items->AddRange(gcnew cli::array<Object^>{ 100, 200, 300, 400 });
			cboStatus->Items->AddRange(gcnew cli::array<Object^>{ "ACTIVE", "SUSPENDED", "WITHDRAWN", "GRADUATED" });
			cboEntryQualification->Items->AddRange(gcnew cli::array<Object^>{ "WASSCE", "A-Level", "IB", "Other" });
			// students are at least 15
			dtpDOB->MaxDate = DateTime::Today.AddYears(-15);
			ClearFields();
			try {
				cboProgramme->DataSource = DatabaseManager::Query(
					"SELECT programme_id, CONCAT(code, ' - ', name) AS label FROM programmes ORDER BY code");
				cboProgramme->DisplayMember = "label";
				cboProgramme->ValueMember = "programme_id";
				cboProgramme->SelectedIndex = -1;
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmStudent()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		int selectedPersonId = 0;

		System::Windows::Forms::TabControl^ tabStudent;
		System::Windows::Forms::TabPage^ tabPersonal;
		System::Windows::Forms::TabPage^ tabContact;
		System::Windows::Forms::TabPage^ tabAcademic;
		// Personal
		System::Windows::Forms::Label^ lblFirstName;
		System::Windows::Forms::TextBox^ txtFirstName;
		System::Windows::Forms::Label^ lblMiddleName;
		System::Windows::Forms::TextBox^ txtMiddleName;
		System::Windows::Forms::Label^ lblLastName;
		System::Windows::Forms::TextBox^ txtLastName;
		System::Windows::Forms::Label^ lblDOB;
		System::Windows::Forms::DateTimePicker^ dtpDOB;
		System::Windows::Forms::Label^ lblGender;
		System::Windows::Forms::ComboBox^ cboGender;
		System::Windows::Forms::Label^ lblNationality;
		System::Windows::Forms::ComboBox^ cboNationality;
		System::Windows::Forms::Label^ lblNationalId;
		System::Windows::Forms::TextBox^ txtNationalId;
		// Contact
		System::Windows::Forms::Label^ lblEmail;
		System::Windows::Forms::TextBox^ txtEmail;
		System::Windows::Forms::Label^ lblPhone;
		System::Windows::Forms::MaskedTextBox^ mtbPhone;
		System::Windows::Forms::Label^ lblAddress;
		System::Windows::Forms::TextBox^ txtAddress;
		System::Windows::Forms::Label^ lblEmergencyName;
		System::Windows::Forms::TextBox^ txtEmergencyName;
		System::Windows::Forms::Label^ lblEmergencyPhone;
		System::Windows::Forms::MaskedTextBox^ mtbEmergencyPhone;
		// Academic
		System::Windows::Forms::Label^ lblStudentIdCaption;
		System::Windows::Forms::Label^ lblStudentId;
		System::Windows::Forms::Label^ lblProgramme;
		System::Windows::Forms::ComboBox^ cboProgramme;
		System::Windows::Forms::Label^ lblAdmission;
		System::Windows::Forms::DateTimePicker^ dtpAdmission;
		System::Windows::Forms::Label^ lblYearGroup;
		System::Windows::Forms::NumericUpDown^ nudYearGroup;
		System::Windows::Forms::Label^ lblLevel;
		System::Windows::Forms::ComboBox^ cboLevel;
		System::Windows::Forms::Label^ lblStatus;
		System::Windows::Forms::ComboBox^ cboStatus;
		System::Windows::Forms::Label^ lblPreviousSchool;
		System::Windows::Forms::TextBox^ txtPreviousSchool;
		System::Windows::Forms::Label^ lblEntryQualification;
		System::Windows::Forms::ComboBox^ cboEntryQualification;
		System::Windows::Forms::Label^ lblAggregate;
		System::Windows::Forms::TextBox^ txtAggregate;
		// Buttons, search, grid
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnDelete;
		System::Windows::Forms::Button^ btnClear;
		System::Windows::Forms::Button^ btnClose;
		System::Windows::Forms::Label^ lblFind;
		System::Windows::Forms::TextBox^ txtFind;
		System::Windows::Forms::Button^ btnFind;
		System::Windows::Forms::DataGridView^ dgvStudents;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		// Layout inside each tab: labels at x = 15 / 440, inputs at x = 160 / 585
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvStudentsHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvStudentsCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvStudentsAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->tabStudent = (gcnew System::Windows::Forms::TabControl());
			this->tabPersonal = (gcnew System::Windows::Forms::TabPage());
			this->tabContact = (gcnew System::Windows::Forms::TabPage());
			this->tabAcademic = (gcnew System::Windows::Forms::TabPage());
			this->lblFirstName = (gcnew System::Windows::Forms::Label());
			this->txtFirstName = (gcnew System::Windows::Forms::TextBox());
			this->lblMiddleName = (gcnew System::Windows::Forms::Label());
			this->txtMiddleName = (gcnew System::Windows::Forms::TextBox());
			this->lblLastName = (gcnew System::Windows::Forms::Label());
			this->txtLastName = (gcnew System::Windows::Forms::TextBox());
			this->lblDOB = (gcnew System::Windows::Forms::Label());
			this->dtpDOB = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblGender = (gcnew System::Windows::Forms::Label());
			this->cboGender = (gcnew System::Windows::Forms::ComboBox());
			this->lblNationality = (gcnew System::Windows::Forms::Label());
			this->cboNationality = (gcnew System::Windows::Forms::ComboBox());
			this->lblNationalId = (gcnew System::Windows::Forms::Label());
			this->txtNationalId = (gcnew System::Windows::Forms::TextBox());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->lblPhone = (gcnew System::Windows::Forms::Label());
			this->mtbPhone = (gcnew System::Windows::Forms::MaskedTextBox());
			this->lblAddress = (gcnew System::Windows::Forms::Label());
			this->txtAddress = (gcnew System::Windows::Forms::TextBox());
			this->lblEmergencyName = (gcnew System::Windows::Forms::Label());
			this->txtEmergencyName = (gcnew System::Windows::Forms::TextBox());
			this->lblEmergencyPhone = (gcnew System::Windows::Forms::Label());
			this->mtbEmergencyPhone = (gcnew System::Windows::Forms::MaskedTextBox());
			this->lblStudentIdCaption = (gcnew System::Windows::Forms::Label());
			this->lblStudentId = (gcnew System::Windows::Forms::Label());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->lblAdmission = (gcnew System::Windows::Forms::Label());
			this->dtpAdmission = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblYearGroup = (gcnew System::Windows::Forms::Label());
			this->nudYearGroup = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblLevel = (gcnew System::Windows::Forms::Label());
			this->cboLevel = (gcnew System::Windows::Forms::ComboBox());
			this->lblStatus = (gcnew System::Windows::Forms::Label());
			this->cboStatus = (gcnew System::Windows::Forms::ComboBox());
			this->lblPreviousSchool = (gcnew System::Windows::Forms::Label());
			this->txtPreviousSchool = (gcnew System::Windows::Forms::TextBox());
			this->lblEntryQualification = (gcnew System::Windows::Forms::Label());
			this->cboEntryQualification = (gcnew System::Windows::Forms::ComboBox());
			this->lblAggregate = (gcnew System::Windows::Forms::Label());
			this->txtAggregate = (gcnew System::Windows::Forms::TextBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->lblFind = (gcnew System::Windows::Forms::Label());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->dgvStudents = (gcnew System::Windows::Forms::DataGridView());
			this->tabStudent->SuspendLayout();
			this->tabPersonal->SuspendLayout();
			this->tabContact->SuspendLayout();
			this->tabAcademic->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudYearGroup))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStudents))->BeginInit();
			this->SuspendLayout();
			//
			// tabStudent
			//
			this->tabStudent->Controls->Add(this->tabPersonal);
			this->tabStudent->Controls->Add(this->tabContact);
			this->tabStudent->Controls->Add(this->tabAcademic);
			this->tabStudent->Location = System::Drawing::Point(20, 15);
			this->tabStudent->Name = L"tabStudent";
			this->tabStudent->SelectedIndex = 0;
			this->tabStudent->Size = System::Drawing::Size(880, 210);
			this->tabStudent->TabIndex = 0;
			//
			// tabPersonal
			//
			this->tabPersonal->Controls->Add(this->lblFirstName);
			this->tabPersonal->Controls->Add(this->txtFirstName);
			this->tabPersonal->Controls->Add(this->lblMiddleName);
			this->tabPersonal->Controls->Add(this->txtMiddleName);
			this->tabPersonal->Controls->Add(this->lblLastName);
			this->tabPersonal->Controls->Add(this->txtLastName);
			this->tabPersonal->Controls->Add(this->lblDOB);
			this->tabPersonal->Controls->Add(this->dtpDOB);
			this->tabPersonal->Controls->Add(this->lblGender);
			this->tabPersonal->Controls->Add(this->cboGender);
			this->tabPersonal->Controls->Add(this->lblNationality);
			this->tabPersonal->Controls->Add(this->cboNationality);
			this->tabPersonal->Controls->Add(this->lblNationalId);
			this->tabPersonal->Controls->Add(this->txtNationalId);
			this->tabPersonal->Name = L"tabPersonal";
			this->tabPersonal->BackColor = System::Drawing::Color::White;
			this->tabPersonal->Text = L"Personal";
			this->lblFirstName->AutoSize = true;
			this->lblFirstName->Location = System::Drawing::Point(15, 18);
			this->lblFirstName->Name = L"lblFirstName";
			this->lblFirstName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFirstName->Text = L"First name *";
			this->txtFirstName->Location = System::Drawing::Point(160, 15);
			this->txtFirstName->MaxLength = 100;
			this->txtFirstName->Name = L"txtFirstName";
			this->txtFirstName->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtFirstName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtFirstName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtFirstName->Size = System::Drawing::Size(240, 24);
			this->txtFirstName->TabIndex = 0;
			this->lblMiddleName->AutoSize = true;
			this->lblMiddleName->Location = System::Drawing::Point(15, 53);
			this->lblMiddleName->Name = L"lblMiddleName";
			this->lblMiddleName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblMiddleName->Text = L"Middle name";
			this->txtMiddleName->Location = System::Drawing::Point(160, 50);
			this->txtMiddleName->MaxLength = 100;
			this->txtMiddleName->Name = L"txtMiddleName";
			this->txtMiddleName->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtMiddleName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtMiddleName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtMiddleName->Size = System::Drawing::Size(240, 24);
			this->txtMiddleName->TabIndex = 1;
			this->lblLastName->AutoSize = true;
			this->lblLastName->Location = System::Drawing::Point(15, 88);
			this->lblLastName->Name = L"lblLastName";
			this->lblLastName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblLastName->Text = L"Last name *";
			this->txtLastName->Location = System::Drawing::Point(160, 85);
			this->txtLastName->MaxLength = 100;
			this->txtLastName->Name = L"txtLastName";
			this->txtLastName->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtLastName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtLastName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtLastName->Size = System::Drawing::Size(240, 24);
			this->txtLastName->TabIndex = 2;
			this->lblDOB->AutoSize = true;
			this->lblDOB->Location = System::Drawing::Point(15, 123);
			this->lblDOB->Name = L"lblDOB";
			this->lblDOB->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDOB->Text = L"Date of birth *";
			this->dtpDOB->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDOB->Location = System::Drawing::Point(160, 120);
			this->dtpDOB->Name = L"dtpDOB";
			this->dtpDOB->Size = System::Drawing::Size(140, 24);
			this->dtpDOB->TabIndex = 3;
			this->lblGender->AutoSize = true;
			this->lblGender->Location = System::Drawing::Point(440, 18);
			this->lblGender->Name = L"lblGender";
			this->lblGender->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblGender->Text = L"Gender *";
			this->cboGender->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboGender->Location = System::Drawing::Point(585, 15);
			this->cboGender->Name = L"cboGender";
			this->cboGender->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboGender->Size = System::Drawing::Size(140, 26);
			this->cboGender->TabIndex = 4;
			this->lblNationality->AutoSize = true;
			this->lblNationality->Location = System::Drawing::Point(440, 53);
			this->lblNationality->Name = L"lblNationality";
			this->lblNationality->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblNationality->Text = L"Nationality *";
			this->cboNationality->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboNationality->Location = System::Drawing::Point(585, 50);
			this->cboNationality->Name = L"cboNationality";
			this->cboNationality->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboNationality->Size = System::Drawing::Size(200, 26);
			this->cboNationality->TabIndex = 5;
			this->lblNationalId->AutoSize = true;
			this->lblNationalId->Location = System::Drawing::Point(440, 88);
			this->lblNationalId->Name = L"lblNationalId";
			this->lblNationalId->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblNationalId->Text = L"Ghana Card / Passport";
			this->txtNationalId->Location = System::Drawing::Point(585, 85);
			this->txtNationalId->MaxLength = 50;
			this->txtNationalId->Name = L"txtNationalId";
			this->txtNationalId->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtNationalId->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtNationalId->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtNationalId->Size = System::Drawing::Size(200, 24);
			this->txtNationalId->TabIndex = 6;
			//
			// tabContact
			//
			this->tabContact->Controls->Add(this->lblEmail);
			this->tabContact->Controls->Add(this->txtEmail);
			this->tabContact->Controls->Add(this->lblPhone);
			this->tabContact->Controls->Add(this->mtbPhone);
			this->tabContact->Controls->Add(this->lblAddress);
			this->tabContact->Controls->Add(this->txtAddress);
			this->tabContact->Controls->Add(this->lblEmergencyName);
			this->tabContact->Controls->Add(this->txtEmergencyName);
			this->tabContact->Controls->Add(this->lblEmergencyPhone);
			this->tabContact->Controls->Add(this->mtbEmergencyPhone);
			this->tabContact->Name = L"tabContact";
			this->tabContact->BackColor = System::Drawing::Color::White;
			this->tabContact->Text = L"Contact";
			this->lblEmail->AutoSize = true;
			this->lblEmail->Location = System::Drawing::Point(15, 18);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEmail->Text = L"Email *";
			this->txtEmail->Location = System::Drawing::Point(160, 15);
			this->txtEmail->MaxLength = 150;
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtEmail->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtEmail->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtEmail->Size = System::Drawing::Size(260, 24);
			this->txtEmail->TabIndex = 0;
			this->lblPhone->AutoSize = true;
			this->lblPhone->Location = System::Drawing::Point(15, 53);
			this->lblPhone->Name = L"lblPhone";
			this->lblPhone->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPhone->Text = L"Phone";
			this->mtbPhone->Location = System::Drawing::Point(160, 50);
			this->mtbPhone->Mask = L"+233 00 000 0000";
			this->mtbPhone->Name = L"mtbPhone";
			this->mtbPhone->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->mtbPhone->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->mtbPhone->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->mtbPhone->Size = System::Drawing::Size(160, 24);
			this->mtbPhone->TabIndex = 1;
			this->lblAddress->AutoSize = true;
			this->lblAddress->Location = System::Drawing::Point(15, 88);
			this->lblAddress->Name = L"lblAddress";
			this->lblAddress->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblAddress->Text = L"Address";
			this->txtAddress->Location = System::Drawing::Point(160, 85);
			this->txtAddress->MaxLength = 255;
			this->txtAddress->Multiline = true;
			this->txtAddress->Name = L"txtAddress";
			this->txtAddress->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtAddress->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtAddress->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtAddress->Size = System::Drawing::Size(260, 70);
			this->txtAddress->TabIndex = 2;
			this->lblEmergencyName->AutoSize = true;
			this->lblEmergencyName->Location = System::Drawing::Point(440, 18);
			this->lblEmergencyName->Name = L"lblEmergencyName";
			this->lblEmergencyName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEmergencyName->Text = L"Emergency contact";
			this->txtEmergencyName->Location = System::Drawing::Point(585, 15);
			this->txtEmergencyName->MaxLength = 150;
			this->txtEmergencyName->Name = L"txtEmergencyName";
			this->txtEmergencyName->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtEmergencyName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtEmergencyName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtEmergencyName->Size = System::Drawing::Size(240, 24);
			this->txtEmergencyName->TabIndex = 3;
			this->lblEmergencyPhone->AutoSize = true;
			this->lblEmergencyPhone->Location = System::Drawing::Point(440, 53);
			this->lblEmergencyPhone->Name = L"lblEmergencyPhone";
			this->lblEmergencyPhone->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEmergencyPhone->Text = L"Emergency phone";
			this->mtbEmergencyPhone->Location = System::Drawing::Point(585, 50);
			this->mtbEmergencyPhone->Mask = L"+233 00 000 0000";
			this->mtbEmergencyPhone->Name = L"mtbEmergencyPhone";
			this->mtbEmergencyPhone->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->mtbEmergencyPhone->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->mtbEmergencyPhone->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->mtbEmergencyPhone->Size = System::Drawing::Size(160, 24);
			this->mtbEmergencyPhone->TabIndex = 4;
			//
			// tabAcademic
			//
			this->tabAcademic->Controls->Add(this->lblStudentIdCaption);
			this->tabAcademic->Controls->Add(this->lblStudentId);
			this->tabAcademic->Controls->Add(this->lblProgramme);
			this->tabAcademic->Controls->Add(this->cboProgramme);
			this->tabAcademic->Controls->Add(this->lblAdmission);
			this->tabAcademic->Controls->Add(this->dtpAdmission);
			this->tabAcademic->Controls->Add(this->lblYearGroup);
			this->tabAcademic->Controls->Add(this->nudYearGroup);
			this->tabAcademic->Controls->Add(this->lblLevel);
			this->tabAcademic->Controls->Add(this->cboLevel);
			this->tabAcademic->Controls->Add(this->lblStatus);
			this->tabAcademic->Controls->Add(this->cboStatus);
			this->tabAcademic->Controls->Add(this->lblPreviousSchool);
			this->tabAcademic->Controls->Add(this->txtPreviousSchool);
			this->tabAcademic->Controls->Add(this->lblEntryQualification);
			this->tabAcademic->Controls->Add(this->cboEntryQualification);
			this->tabAcademic->Controls->Add(this->lblAggregate);
			this->tabAcademic->Controls->Add(this->txtAggregate);
			this->tabAcademic->Name = L"tabAcademic";
			this->tabAcademic->BackColor = System::Drawing::Color::White;
			this->tabAcademic->Text = L"Academic";
			this->lblStudentIdCaption->AutoSize = true;
			this->lblStudentIdCaption->Location = System::Drawing::Point(15, 18);
			this->lblStudentIdCaption->Name = L"lblStudentIdCaption";
			this->lblStudentIdCaption->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblStudentIdCaption->Text = L"Student ID";
			this->lblStudentId->AutoSize = true;
			this->lblStudentId->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblStudentId->Location = System::Drawing::Point(160, 18);
			this->lblStudentId->Name = L"lblStudentId";
			this->lblStudentId->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblStudentId->Text = L"(new)";
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Location = System::Drawing::Point(15, 53);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblProgramme->Text = L"Programme *";
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Location = System::Drawing::Point(160, 50);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboProgramme->Size = System::Drawing::Size(260, 26);
			this->cboProgramme->TabIndex = 0;
			this->lblAdmission->AutoSize = true;
			this->lblAdmission->Location = System::Drawing::Point(15, 88);
			this->lblAdmission->Name = L"lblAdmission";
			this->lblAdmission->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblAdmission->Text = L"Admission date *";
			this->dtpAdmission->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpAdmission->Location = System::Drawing::Point(160, 85);
			this->dtpAdmission->Name = L"dtpAdmission";
			this->dtpAdmission->Size = System::Drawing::Size(140, 24);
			this->dtpAdmission->TabIndex = 1;
			this->lblYearGroup->AutoSize = true;
			this->lblYearGroup->Location = System::Drawing::Point(15, 123);
			this->lblYearGroup->Name = L"lblYearGroup";
			this->lblYearGroup->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblYearGroup->Text = L"Year group (class of)";
			this->nudYearGroup->Location = System::Drawing::Point(160, 120);
			this->nudYearGroup->Maximum = System::Decimal(2040);
			this->nudYearGroup->Minimum = System::Decimal(2020);
			this->nudYearGroup->Name = L"nudYearGroup";
			this->nudYearGroup->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudYearGroup->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudYearGroup->Size = System::Drawing::Size(90, 24);
			this->nudYearGroup->TabIndex = 2;
			this->nudYearGroup->Value = System::Decimal(2030);
			this->lblLevel->AutoSize = true;
			this->lblLevel->Location = System::Drawing::Point(270, 123);
			this->lblLevel->Name = L"lblLevel";
			this->lblLevel->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblLevel->Text = L"Level";
			this->cboLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboLevel->Location = System::Drawing::Point(320, 120);
			this->cboLevel->Name = L"cboLevel";
			this->cboLevel->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboLevel->Size = System::Drawing::Size(100, 26);
			this->cboLevel->TabIndex = 3;
			this->lblStatus->AutoSize = true;
			this->lblStatus->Location = System::Drawing::Point(440, 18);
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblStatus->Text = L"Status";
			this->cboStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStatus->Location = System::Drawing::Point(585, 15);
			this->cboStatus->Name = L"cboStatus";
			this->cboStatus->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboStatus->Size = System::Drawing::Size(160, 26);
			this->cboStatus->TabIndex = 4;
			this->lblPreviousSchool->AutoSize = true;
			this->lblPreviousSchool->Location = System::Drawing::Point(440, 53);
			this->lblPreviousSchool->Name = L"lblPreviousSchool";
			this->lblPreviousSchool->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPreviousSchool->Text = L"Previous school";
			this->txtPreviousSchool->Location = System::Drawing::Point(585, 50);
			this->txtPreviousSchool->MaxLength = 200;
			this->txtPreviousSchool->Name = L"txtPreviousSchool";
			this->txtPreviousSchool->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtPreviousSchool->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtPreviousSchool->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtPreviousSchool->Size = System::Drawing::Size(260, 24);
			this->txtPreviousSchool->TabIndex = 5;
			this->lblEntryQualification->AutoSize = true;
			this->lblEntryQualification->Location = System::Drawing::Point(440, 88);
			this->lblEntryQualification->Name = L"lblEntryQualification";
			this->lblEntryQualification->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEntryQualification->Text = L"Entry qualification";
			this->cboEntryQualification->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboEntryQualification->Location = System::Drawing::Point(585, 85);
			this->cboEntryQualification->Name = L"cboEntryQualification";
			this->cboEntryQualification->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboEntryQualification->Size = System::Drawing::Size(160, 26);
			this->cboEntryQualification->TabIndex = 6;
			this->lblAggregate->AutoSize = true;
			this->lblAggregate->Location = System::Drawing::Point(440, 123);
			this->lblAggregate->Name = L"lblAggregate";
			this->lblAggregate->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblAggregate->Text = L"Aggregate / grades";
			this->txtAggregate->Location = System::Drawing::Point(585, 120);
			this->txtAggregate->MaxLength = 20;
			this->txtAggregate->Name = L"txtAggregate";
			this->txtAggregate->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtAggregate->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtAggregate->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtAggregate->Size = System::Drawing::Size(120, 24);
			this->txtAggregate->TabIndex = 7;
			//
			// buttons (y = 235)
			//
			this->btnSave->Location = System::Drawing::Point(20, 235);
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
			this->btnSave->TabIndex = 1;
			this->btnSave->Text = L"&Save";
			this->btnSave->Click += gcnew System::EventHandler(this, &frmStudent::btnSave_Click);
			this->btnUpdate->Location = System::Drawing::Point(120, 235);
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
			this->btnUpdate->TabIndex = 2;
			this->btnUpdate->Text = L"&Update";
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmStudent::btnUpdate_Click);
			this->btnDelete->Location = System::Drawing::Point(220, 235);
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
			this->btnDelete->TabIndex = 3;
			this->btnDelete->Text = L"&Delete";
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmStudent::btnDelete_Click);
			this->btnClear->Location = System::Drawing::Point(320, 235);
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
			this->btnClear->TabIndex = 4;
			this->btnClear->Text = L"C&lear";
			this->btnClear->Click += gcnew System::EventHandler(this, &frmStudent::btnClear_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(420, 235);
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
			this->btnClose->TabIndex = 5;
			this->btnClose->Text = L"Close";
			//
			// search (right of the buttons)
			//
			this->lblFind->AutoSize = true;
			this->lblFind->Location = System::Drawing::Point(560, 241);
			this->lblFind->Name = L"lblFind";
			this->lblFind->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFind->Text = L"Search:";
			this->txtFind->Location = System::Drawing::Point(625, 238);
			this->txtFind->Name = L"txtFind";
			this->txtFind->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtFind->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtFind->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtFind->Size = System::Drawing::Size(180, 24);
			this->txtFind->TabIndex = 6;
			this->btnFind->Location = System::Drawing::Point(815, 235);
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
			this->btnFind->Size = System::Drawing::Size(85, 32);
			this->btnFind->TabIndex = 7;
			this->btnFind->Text = L"&Find";
			this->btnFind->Click += gcnew System::EventHandler(this, &frmStudent::btnFind_Click);
			//
			// dgvStudents
			//
			this->dgvStudents->AllowUserToAddRows = false;
			this->dgvStudents->AllowUserToDeleteRows = false;
			this->dgvStudents->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvStudents->Location = System::Drawing::Point(20, 280);
			this->dgvStudents->MultiSelect = false;
			this->dgvStudents->Name = L"dgvStudents";
			this->dgvStudents->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvStudentsAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvStudents->AlternatingRowsDefaultCellStyle = dgvStudentsAltStyle;
			this->dgvStudents->BackgroundColor = System::Drawing::Color::White;
			this->dgvStudents->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvStudents->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvStudents->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvStudentsHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvStudentsHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvStudentsHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvStudentsHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvStudentsHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvStudentsHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvStudentsHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvStudents->ColumnHeadersDefaultCellStyle = dgvStudentsHeaderStyle;
			this->dgvStudents->ColumnHeadersHeight = 36;
			this->dgvStudents->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvStudentsCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvStudentsCellStyle->BackColor = System::Drawing::Color::White;
			dgvStudentsCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvStudentsCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvStudentsCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvStudentsCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvStudentsCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvStudentsCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvStudents->DefaultCellStyle = dgvStudentsCellStyle;
			this->dgvStudents->EnableHeadersVisualStyles = false;
			this->dgvStudents->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvStudents->RowTemplate->Height = 30;
			this->dgvStudents->ReadOnly = true;
			this->dgvStudents->RowHeadersVisible = false;
			this->dgvStudents->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvStudents->Size = System::Drawing::Size(880, 260);
			this->dgvStudents->TabIndex = 8;
			this->dgvStudents->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmStudent::dgvStudents_CellClick);
			//
			// frmStudent
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(920, 560);
			this->Controls->Add(this->dgvStudents);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->lblFind);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->tabStudent);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmStudent";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Register Students";
			this->tabStudent->ResumeLayout(false);
			this->tabPersonal->ResumeLayout(false);
			this->tabPersonal->PerformLayout();
			this->tabContact->ResumeLayout(false);
			this->tabContact->PerformLayout();
			this->tabAcademic->ResumeLayout(false);
			this->tabAcademic->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudYearGroup))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStudents))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// helpers

		void LoadGrid()
		{
			dgvStudents->DataSource = DatabaseManager::Query(
				"SELECT s.person_id AS ID, s.student_id AS `Student ID`, "
				"       CONCAT(p.first_name, ' ', p.last_name) AS Name, pr.code AS Programme, "
				"       s.year_group AS `Class of`, s.status AS Status, p.email AS Email, p.phone AS Phone "
				"FROM students s JOIN people p ON p.person_id = s.person_id "
				"JOIN programmes pr ON pr.programme_id = s.programme_id "
				"WHERE s.student_id LIKE @s OR p.first_name LIKE @s OR p.last_name LIKE @s "
				// never load 10,000 rows at once
				"ORDER BY p.last_name, p.first_name LIMIT 200",
				"@s", "%" + txtFind->Text->Trim() + "%");
			dgvStudents->Columns["ID"]->Visible = false;
		}

		void ClearFields()
		{
			selectedPersonId = 0;
			lblStudentId->Text = "(new)";
			for each (Control ^ tab in tabStudent->Controls)
				for each (Control ^ c in tab->Controls) {
					if (dynamic_cast<TextBox^>(c) != nullptr || dynamic_cast<MaskedTextBox^>(c) != nullptr) c->Text = "";
					ComboBox^ cbo = dynamic_cast<ComboBox^>(c);
					if (cbo != nullptr) cbo->SelectedIndex = -1;
				}
			dtpDOB->Value = dtpDOB->MaxDate;
			dtpAdmission->Value = DateTime::Today;
			nudYearGroup->Value = DateTime::Today.Year + 4;
			cboLevel->SelectedItem = 100;
			cboStatus->SelectedItem = "ACTIVE";
			tabStudent->SelectedTab = tabPersonal;
		}

		// Required fields; jumps to the tab that has the first problem
		bool InputIsValid()
		{
			String^ problem = nullptr;
			TabPage^ tab = tabPersonal;
			if (txtFirstName->Text->Trim() == "" || txtLastName->Text->Trim() == "")
				problem = "First and last name are required.";
			else if (cboGender->SelectedIndex == -1 || cboNationality->SelectedIndex == -1)
				problem = "Gender and nationality are required.";
			else if (!Regex::IsMatch(txtEmail->Text->Trim(), "^[^@\\s]+@[^@\\s]+\\.[^@\\s]+$")) {
				problem = "Enter a valid email address."; tab = tabContact;
			}
			else if (cboProgramme->SelectedIndex == -1) {
				problem = "Choose the programme."; tab = tabAcademic;
			}
			if (problem == nullptr) return true;
			tabStudent->SelectedTab = tab;
			MessageBox::Show(problem, "Missing data", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}

		// MaskedTextBox: store the number only if the user typed all of it
		static Object^ PhoneValue(MaskedTextBox^ box)
		{
			return box->MaskCompleted ? (Object^)box->Text : (Object^)DBNull::Value;
		}

		void ShowError(Exception^ ex)
		{
			if (DatabaseManager::IsDuplicateError(ex))
				MessageBox::Show("Another person already uses this email address.", "Duplicate",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			else
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// events

		// Load the full record of the clicked student into the three tabs
		System::Void dgvStudents_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex < 0) return;
			try {
				int personId = Convert::ToInt32(dgvStudents->Rows[e->RowIndex]->Cells["ID"]->Value);
				DataRow^ r = DatabaseManager::Query(
					"SELECT * FROM people p JOIN students s ON s.person_id = p.person_id WHERE p.person_id = @id",
					"@id", personId)->Rows[0];
				ClearFields();
				selectedPersonId = personId;
				lblStudentId->Text = r["student_id"]->ToString();
				txtFirstName->Text = r["first_name"]->ToString();
				txtMiddleName->Text = DatabaseManager::Str(r["middle_name"]);
				txtLastName->Text = r["last_name"]->ToString();
				dtpDOB->Value = Convert::ToDateTime(r["date_of_birth"]);
				cboGender->SelectedItem = r["gender"]->ToString();
				cboNationality->SelectedItem = r["nationality"]->ToString();
				txtNationalId->Text = DatabaseManager::Str(r["national_id"]);
				txtEmail->Text = r["email"]->ToString();
				mtbPhone->Text = DatabaseManager::Str(r["phone"]);
				txtAddress->Text = DatabaseManager::Str(r["address"]);
				txtEmergencyName->Text = DatabaseManager::Str(r["emergency_name"]);
				mtbEmergencyPhone->Text = DatabaseManager::Str(r["emergency_phone"]);
				cboProgramme->SelectedValue = r["programme_id"];
				dtpAdmission->Value = Convert::ToDateTime(r["admission_date"]);
				nudYearGroup->Value = Convert::ToDecimal(r["year_group"]);
				cboLevel->SelectedItem = Convert::ToInt32(r["current_level"]);
				cboStatus->SelectedItem = r["status"]->ToString();
				txtPreviousSchool->Text = DatabaseManager::Str(r["previous_school"]);
				cboEntryQualification->SelectedItem = DatabaseManager::Str(r["entry_qualification"]);
				txtAggregate->Text = DatabaseManager::Str(r["entry_aggregate"]);
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// CREATE: users -> people -> students, one transaction
		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (!InputIsValid()) return;
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();

				// 1. next student ID (the student ID is also the username)
				String^ studentId = Convert::ToString(DatabaseManager::Scalar(tx,
					"SELECT COALESCE(MAX(CAST(student_id AS UNSIGNED)), 10000000) + 1 FROM students"));

				// 2. UserAccount with a temporary password
				String^ tempPassword = UserAccount::NewTemporaryPassword();
				String^ salt = UserAccount::NewSalt();
				int userId = DatabaseManager::Insert(tx,
					"INSERT INTO users (username, password_hash, salt, role, must_change_password) "
					"VALUES (@u, @h, @s, 'STUDENT', 1)",
					"@u", studentId, "@h", UserAccount::Hash(salt, tempPassword), "@s", salt);

				// 3. Person
				int personId = DatabaseManager::Insert(tx,
					"INSERT INTO people (user_id, first_name, middle_name, last_name, date_of_birth, gender, "
					"nationality, national_id, email, phone, address) "
					"VALUES (@uid, @fn, @mn, @ln, @dob, @g, @nat, @nid, @em, @ph, @ad)",
					"@uid", userId, "@fn", txtFirstName->Text->Trim(), "@mn", DatabaseManager::NullIfEmpty(txtMiddleName->Text),
					"@ln", txtLastName->Text->Trim(), "@dob", dtpDOB->Value.Date, "@g", cboGender->Text,
					"@nat", cboNationality->Text, "@nid", DatabaseManager::NullIfEmpty(txtNationalId->Text),
					"@em", txtEmail->Text->Trim(), "@ph", PhoneValue(mtbPhone), "@ad", DatabaseManager::NullIfEmpty(txtAddress->Text));

				// 4. Student
				DatabaseManager::Execute(tx,
					"INSERT INTO students (person_id, student_id, programme_id, admission_date, year_group, current_level, "
					"status, previous_school, entry_qualification, entry_aggregate, emergency_name, emergency_phone) "
					"VALUES (@pid, @sid, @prog, @adm, @yg, @lvl, @st, @prev, @eq, @agg, @en, @ep)",
					"@pid", personId, "@sid", studentId, "@prog", cboProgramme->SelectedValue,
					"@adm", dtpAdmission->Value.Date, "@yg", nudYearGroup->Value, "@lvl", cboLevel->SelectedItem,
					"@st", cboStatus->Text, "@prev", DatabaseManager::NullIfEmpty(txtPreviousSchool->Text),
					"@eq", cboEntryQualification->SelectedIndex == -1 ? (Object^)DBNull::Value : cboEntryQualification->Text,
					"@agg", DatabaseManager::NullIfEmpty(txtAggregate->Text),
					"@en", DatabaseManager::NullIfEmpty(txtEmergencyName->Text), "@ep", PhoneValue(mtbEmergencyPhone));

				tx->Commit();
				MessageBox::Show("Student registered.\n\nStudent ID / username:  " + studentId +
					"\nTemporary password:  " + tempPassword +
					"\n\nGive these to the student. They must change the password at first login.",
					"Student created", MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				// no half-created student
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		// UPDATE: people + students, one transaction
		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedPersonId == 0) { MessageBox::Show("Click a student in the list first.", "Nothing selected"); return; }
			if (!InputIsValid()) return;
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				DatabaseManager::Execute(tx,
					"UPDATE people SET first_name = @fn, middle_name = @mn, last_name = @ln, date_of_birth = @dob, "
					"gender = @g, nationality = @nat, national_id = @nid, email = @em, phone = @ph, address = @ad "
					"WHERE person_id = @pid",
					"@fn", txtFirstName->Text->Trim(), "@mn", DatabaseManager::NullIfEmpty(txtMiddleName->Text),
					"@ln", txtLastName->Text->Trim(), "@dob", dtpDOB->Value.Date, "@g", cboGender->Text,
					"@nat", cboNationality->Text, "@nid", DatabaseManager::NullIfEmpty(txtNationalId->Text),
					"@em", txtEmail->Text->Trim(), "@ph", PhoneValue(mtbPhone),
					"@ad", DatabaseManager::NullIfEmpty(txtAddress->Text), "@pid", selectedPersonId);
				DatabaseManager::Execute(tx,
					"UPDATE students SET programme_id = @prog, admission_date = @adm, year_group = @yg, "
					"current_level = @lvl, status = @st, previous_school = @prev, entry_qualification = @eq, "
					"entry_aggregate = @agg, emergency_name = @en, emergency_phone = @ep WHERE person_id = @pid",
					"@prog", cboProgramme->SelectedValue, "@adm", dtpAdmission->Value.Date, "@yg", nudYearGroup->Value,
					"@lvl", cboLevel->SelectedItem, "@st", cboStatus->Text,
					"@prev", DatabaseManager::NullIfEmpty(txtPreviousSchool->Text),
					"@eq", cboEntryQualification->SelectedIndex == -1 ? (Object^)DBNull::Value : cboEntryQualification->Text,
					"@agg", DatabaseManager::NullIfEmpty(txtAggregate->Text),
					"@en", DatabaseManager::NullIfEmpty(txtEmergencyName->Text), "@ep", PhoneValue(mtbEmergencyPhone),
					"@pid", selectedPersonId);
				tx->Commit();
				MessageBox::Show("Student updated.", "Updated");
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		// Deletes a student with no records yet; one with grades or fees can only be withdrawn
		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedPersonId == 0) { MessageBox::Show("Click a student in the list first.", "Nothing selected"); return; }
			String^ name = txtFirstName->Text + " " + txtLastName->Text;
			if (MessageBox::Show("Delete " + name + " and their login permanently?", "Delete student",
				MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes)
				return;
			try {
				// deleting the login removes the person and student rows too (ON DELETE CASCADE)
				DatabaseManager::Execute(
					"DELETE FROM users WHERE user_id = (SELECT user_id FROM people WHERE person_id = @id)",
					"@id", selectedPersonId);
				MessageBox::Show(name + " was deleted.", "Deleted");
			}
			catch (Exception^ ex) {
				if (!DatabaseManager::IsForeignKeyError(ex)) { ShowError(ex); return; }
				if (MessageBox::Show(name + " has enrolments, grades or fees, so the record must be kept.\n"
					"Withdraw the student instead (status WITHDRAWN)?", "Cannot delete",
					MessageBoxButtons::YesNo, MessageBoxIcon::Information) != System::Windows::Forms::DialogResult::Yes)
					return;
				try {
					DatabaseManager::Execute("UPDATE students SET status = 'WITHDRAWN' WHERE person_id = @id",
						"@id", selectedPersonId);
				}
				catch (Exception^ ex2) { ShowError(ex2); return; }
			}
			ClearFields();
			LoadGrid();
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) { ClearFields(); }

		System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadGrid(); }
			catch (Exception^ ex) { ShowError(ex); }
		}
	};
}
