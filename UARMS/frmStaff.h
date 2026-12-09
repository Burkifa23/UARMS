#pragma once
// Register Staff (Academic Staff Application Form)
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

	public ref class frmStaff : public System::Windows::Forms::Form
	{
	public:
		frmStaff(void)
		{
			InitializeComponent();
			cboGender->Items->AddRange(gcnew cli::array<Object^>{ "MALE", "FEMALE", "OTHER" });
			cboNationality->Items->AddRange(gcnew cli::array<Object^>{
				"Ghanaian", "Nigerian", "Kenyan", "Rwandan", "Ugandan", "Cameroonian", "Zimbabwean", "Other" });
			cboEmploymentType->Items->AddRange(gcnew cli::array<Object^>{ "FULL_TIME", "PART_TIME", "CONTRACT" });
			cboQualification->Items->AddRange(gcnew cli::array<Object^>{ "PhD", "MPhil", "MSc/MA", "BSc/BA" });
			cboRank->Items->AddRange(gcnew cli::array<Object^>{ "Lecturer", "Senior Lecturer", "Assoc. Prof.", "Professor" });
			cboPosition->Items->AddRange(gcnew cli::array<Object^>{ "Registrar", "Asst. Registrar", "Records Officer" });
			dtpDOB->MaxDate = DateTime::Today.AddYears(-18);
			try {
				cboDepartment->DataSource = DatabaseManager::Query(
					"SELECT department_id, CONCAT(code, ' - ', name) AS label FROM departments ORDER BY code");
				cboDepartment->DisplayMember = "label";
				cboDepartment->ValueMember = "department_id";
				cboSupervisor->DataSource = DatabaseManager::Query(
					"SELECT f.person_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name FROM faculty f "
					"JOIN people p ON p.person_id = f.person_id JOIN users u ON u.user_id = p.user_id "
					"WHERE u.role = 'LECTURER' ORDER BY full_name");
				cboSupervisor->DisplayMember = "full_name";
				cboSupervisor->ValueMember = "person_id";
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmStaff()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		int selectedPersonId = 0;

		System::Windows::Forms::TabControl^ tabStaff;
		System::Windows::Forms::TabPage^ tabPersonal;
		System::Windows::Forms::TabPage^ tabEmployment;
		System::Windows::Forms::TabPage^ tabDetails;
		// Personal
		System::Windows::Forms::Label^ lblFirstName;
		System::Windows::Forms::TextBox^ txtFirstName;
		System::Windows::Forms::Label^ lblLastName;
		System::Windows::Forms::TextBox^ txtLastName;
		System::Windows::Forms::Label^ lblDOB;
		System::Windows::Forms::DateTimePicker^ dtpDOB;
		System::Windows::Forms::Label^ lblGender;
		System::Windows::Forms::ComboBox^ cboGender;
		System::Windows::Forms::Label^ lblNationality;
		System::Windows::Forms::ComboBox^ cboNationality;
		System::Windows::Forms::Label^ lblEmail;
		System::Windows::Forms::TextBox^ txtEmail;
		System::Windows::Forms::Label^ lblPhone;
		System::Windows::Forms::MaskedTextBox^ mtbPhone;
		// Employment
		System::Windows::Forms::GroupBox^ grpRole;
		System::Windows::Forms::RadioButton^ rdoLecturer;
		System::Windows::Forms::RadioButton^ rdoFI;
		System::Windows::Forms::RadioButton^ rdoCounselor;
		System::Windows::Forms::RadioButton^ rdoAdmin;
		System::Windows::Forms::Label^ lblStaffIdCaption;
		System::Windows::Forms::Label^ lblStaffId;
		System::Windows::Forms::Label^ lblDepartment;
		System::Windows::Forms::ComboBox^ cboDepartment;
		System::Windows::Forms::Label^ lblJobTitle;
		System::Windows::Forms::TextBox^ txtJobTitle;
		System::Windows::Forms::Label^ lblHireDate;
		System::Windows::Forms::DateTimePicker^ dtpHireDate;
		System::Windows::Forms::Label^ lblEmploymentType;
		System::Windows::Forms::ComboBox^ cboEmploymentType;
		// Details
		System::Windows::Forms::GroupBox^ grpFaculty;
		System::Windows::Forms::Label^ lblQualification;
		System::Windows::Forms::ComboBox^ cboQualification;
		System::Windows::Forms::Label^ lblSpecialization;
		System::Windows::Forms::TextBox^ txtSpecialization;
		System::Windows::Forms::Label^ lblExperience;
		System::Windows::Forms::NumericUpDown^ nudExperience;
		System::Windows::Forms::Label^ lblRank;
		System::Windows::Forms::ComboBox^ cboRank;
		System::Windows::Forms::Label^ lblSupervisor;
		System::Windows::Forms::ComboBox^ cboSupervisor;
		System::Windows::Forms::GroupBox^ grpAdmin;
		System::Windows::Forms::Label^ lblPosition;
		System::Windows::Forms::ComboBox^ cboPosition;
		System::Windows::Forms::Label^ lblAccessLevel;
		System::Windows::Forms::NumericUpDown^ nudAccessLevel;
		// Buttons, grid
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnUpdate;
		System::Windows::Forms::Button^ btnToggleActive;
		System::Windows::Forms::Button^ btnDelete;
		System::Windows::Forms::Button^ btnClear;
		System::Windows::Forms::Button^ btnClose;
		System::Windows::Forms::DataGridView^ dgvStaff;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvStaffHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvStaffCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvStaffAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->tabStaff = (gcnew System::Windows::Forms::TabControl());
			this->tabPersonal = (gcnew System::Windows::Forms::TabPage());
			this->tabEmployment = (gcnew System::Windows::Forms::TabPage());
			this->tabDetails = (gcnew System::Windows::Forms::TabPage());
			this->lblFirstName = (gcnew System::Windows::Forms::Label());
			this->txtFirstName = (gcnew System::Windows::Forms::TextBox());
			this->lblLastName = (gcnew System::Windows::Forms::Label());
			this->txtLastName = (gcnew System::Windows::Forms::TextBox());
			this->lblDOB = (gcnew System::Windows::Forms::Label());
			this->dtpDOB = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblGender = (gcnew System::Windows::Forms::Label());
			this->cboGender = (gcnew System::Windows::Forms::ComboBox());
			this->lblNationality = (gcnew System::Windows::Forms::Label());
			this->cboNationality = (gcnew System::Windows::Forms::ComboBox());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->lblPhone = (gcnew System::Windows::Forms::Label());
			this->mtbPhone = (gcnew System::Windows::Forms::MaskedTextBox());
			this->grpRole = (gcnew System::Windows::Forms::GroupBox());
			this->rdoLecturer = (gcnew System::Windows::Forms::RadioButton());
			this->rdoFI = (gcnew System::Windows::Forms::RadioButton());
			this->rdoCounselor = (gcnew System::Windows::Forms::RadioButton());
			this->rdoAdmin = (gcnew System::Windows::Forms::RadioButton());
			this->lblStaffIdCaption = (gcnew System::Windows::Forms::Label());
			this->lblStaffId = (gcnew System::Windows::Forms::Label());
			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblJobTitle = (gcnew System::Windows::Forms::Label());
			this->txtJobTitle = (gcnew System::Windows::Forms::TextBox());
			this->lblHireDate = (gcnew System::Windows::Forms::Label());
			this->dtpHireDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblEmploymentType = (gcnew System::Windows::Forms::Label());
			this->cboEmploymentType = (gcnew System::Windows::Forms::ComboBox());
			this->grpFaculty = (gcnew System::Windows::Forms::GroupBox());
			this->lblQualification = (gcnew System::Windows::Forms::Label());
			this->cboQualification = (gcnew System::Windows::Forms::ComboBox());
			this->lblSpecialization = (gcnew System::Windows::Forms::Label());
			this->txtSpecialization = (gcnew System::Windows::Forms::TextBox());
			this->lblExperience = (gcnew System::Windows::Forms::Label());
			this->nudExperience = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblRank = (gcnew System::Windows::Forms::Label());
			this->cboRank = (gcnew System::Windows::Forms::ComboBox());
			this->lblSupervisor = (gcnew System::Windows::Forms::Label());
			this->cboSupervisor = (gcnew System::Windows::Forms::ComboBox());
			this->grpAdmin = (gcnew System::Windows::Forms::GroupBox());
			this->lblPosition = (gcnew System::Windows::Forms::Label());
			this->cboPosition = (gcnew System::Windows::Forms::ComboBox());
			this->lblAccessLevel = (gcnew System::Windows::Forms::Label());
			this->nudAccessLevel = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnToggleActive = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->dgvStaff = (gcnew System::Windows::Forms::DataGridView());
			this->tabStaff->SuspendLayout();
			this->tabPersonal->SuspendLayout();
			this->tabEmployment->SuspendLayout();
			this->tabDetails->SuspendLayout();
			this->grpRole->SuspendLayout();
			this->grpFaculty->SuspendLayout();
			this->grpAdmin->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudExperience))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudAccessLevel))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStaff))->BeginInit();
			this->SuspendLayout();
			//
			// tabStaff
			//
			this->tabStaff->Controls->Add(this->tabPersonal);
			this->tabStaff->Controls->Add(this->tabEmployment);
			this->tabStaff->Controls->Add(this->tabDetails);
			this->tabStaff->Location = System::Drawing::Point(20, 15);
			this->tabStaff->Name = L"tabStaff";
			this->tabStaff->SelectedIndex = 0;
			this->tabStaff->Size = System::Drawing::Size(880, 210);
			this->tabStaff->TabIndex = 0;
			//
			// tabPersonal  (labels x = 15 / 440, inputs x = 160 / 585)
			//
			this->tabPersonal->Controls->Add(this->lblFirstName);
			this->tabPersonal->Controls->Add(this->txtFirstName);
			this->tabPersonal->Controls->Add(this->lblLastName);
			this->tabPersonal->Controls->Add(this->txtLastName);
			this->tabPersonal->Controls->Add(this->lblDOB);
			this->tabPersonal->Controls->Add(this->dtpDOB);
			this->tabPersonal->Controls->Add(this->lblGender);
			this->tabPersonal->Controls->Add(this->cboGender);
			this->tabPersonal->Controls->Add(this->lblNationality);
			this->tabPersonal->Controls->Add(this->cboNationality);
			this->tabPersonal->Controls->Add(this->lblEmail);
			this->tabPersonal->Controls->Add(this->txtEmail);
			this->tabPersonal->Controls->Add(this->lblPhone);
			this->tabPersonal->Controls->Add(this->mtbPhone);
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
			this->lblLastName->AutoSize = true;
			this->lblLastName->Location = System::Drawing::Point(15, 53);
			this->lblLastName->Name = L"lblLastName";
			this->lblLastName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblLastName->Text = L"Last name *";
			this->txtLastName->Location = System::Drawing::Point(160, 50);
			this->txtLastName->MaxLength = 100;
			this->txtLastName->Name = L"txtLastName";
			this->txtLastName->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtLastName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtLastName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtLastName->Size = System::Drawing::Size(240, 24);
			this->txtLastName->TabIndex = 1;
			this->lblDOB->AutoSize = true;
			this->lblDOB->Location = System::Drawing::Point(15, 88);
			this->lblDOB->Name = L"lblDOB";
			this->lblDOB->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDOB->Text = L"Date of birth *";
			this->dtpDOB->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDOB->Location = System::Drawing::Point(160, 85);
			this->dtpDOB->Name = L"dtpDOB";
			this->dtpDOB->Size = System::Drawing::Size(140, 24);
			this->dtpDOB->TabIndex = 2;
			this->lblGender->AutoSize = true;
			this->lblGender->Location = System::Drawing::Point(15, 123);
			this->lblGender->Name = L"lblGender";
			this->lblGender->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblGender->Text = L"Gender *";
			this->cboGender->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboGender->Location = System::Drawing::Point(160, 120);
			this->cboGender->Name = L"cboGender";
			this->cboGender->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboGender->Size = System::Drawing::Size(140, 26);
			this->cboGender->TabIndex = 3;
			this->lblNationality->AutoSize = true;
			this->lblNationality->Location = System::Drawing::Point(440, 18);
			this->lblNationality->Name = L"lblNationality";
			this->lblNationality->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblNationality->Text = L"Nationality *";
			this->cboNationality->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboNationality->Location = System::Drawing::Point(585, 15);
			this->cboNationality->Name = L"cboNationality";
			this->cboNationality->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboNationality->Size = System::Drawing::Size(200, 26);
			this->cboNationality->TabIndex = 4;
			this->lblEmail->AutoSize = true;
			this->lblEmail->Location = System::Drawing::Point(440, 53);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEmail->Text = L"Email *";
			this->txtEmail->Location = System::Drawing::Point(585, 50);
			this->txtEmail->MaxLength = 150;
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtEmail->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtEmail->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtEmail->Size = System::Drawing::Size(260, 24);
			this->txtEmail->TabIndex = 5;
			this->lblPhone->AutoSize = true;
			this->lblPhone->Location = System::Drawing::Point(440, 88);
			this->lblPhone->Name = L"lblPhone";
			this->lblPhone->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPhone->Text = L"Phone";
			this->mtbPhone->Location = System::Drawing::Point(585, 85);
			this->mtbPhone->Mask = L"+233 00 000 0000";
			this->mtbPhone->Name = L"mtbPhone";
			this->mtbPhone->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->mtbPhone->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->mtbPhone->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->mtbPhone->Size = System::Drawing::Size(160, 24);
			this->mtbPhone->TabIndex = 6;
			//
			// tabEmployment
			//
			this->tabEmployment->Controls->Add(this->grpRole);
			this->tabEmployment->Controls->Add(this->lblStaffIdCaption);
			this->tabEmployment->Controls->Add(this->lblStaffId);
			this->tabEmployment->Controls->Add(this->lblDepartment);
			this->tabEmployment->Controls->Add(this->cboDepartment);
			this->tabEmployment->Controls->Add(this->lblJobTitle);
			this->tabEmployment->Controls->Add(this->txtJobTitle);
			this->tabEmployment->Controls->Add(this->lblHireDate);
			this->tabEmployment->Controls->Add(this->dtpHireDate);
			this->tabEmployment->Controls->Add(this->lblEmploymentType);
			this->tabEmployment->Controls->Add(this->cboEmploymentType);
			this->tabEmployment->Name = L"tabEmployment";
			this->tabEmployment->BackColor = System::Drawing::Color::White;
			this->tabEmployment->Text = L"Employment";
			this->grpRole->Controls->Add(this->rdoLecturer);
			this->grpRole->Controls->Add(this->rdoFI);
			this->grpRole->Controls->Add(this->rdoCounselor);
			this->grpRole->Controls->Add(this->rdoAdmin);
			this->grpRole->Location = System::Drawing::Point(15, 10);
			this->grpRole->Name = L"grpRole";
			this->grpRole->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->grpRole->Size = System::Drawing::Size(200, 150);
			this->grpRole->TabIndex = 0;
			this->grpRole->TabStop = false;
			this->grpRole->Text = L"Role *";
			this->rdoLecturer->AutoSize = true;
			this->rdoLecturer->Location = System::Drawing::Point(15, 28);
			this->rdoLecturer->Name = L"rdoLecturer";
			this->rdoLecturer->Text = L"Lecturer";
			this->rdoLecturer->CheckedChanged += gcnew System::EventHandler(this, &frmStaff::Role_CheckedChanged);
			this->rdoFI->AutoSize = true;
			this->rdoFI->Location = System::Drawing::Point(15, 58);
			this->rdoFI->Name = L"rdoFI";
			this->rdoFI->Text = L"Faculty Intern";
			this->rdoFI->CheckedChanged += gcnew System::EventHandler(this, &frmStaff::Role_CheckedChanged);
			this->rdoCounselor->AutoSize = true;
			this->rdoCounselor->Location = System::Drawing::Point(15, 88);
			this->rdoCounselor->Name = L"rdoCounselor";
			this->rdoCounselor->Text = L"Counselor";
			this->rdoCounselor->CheckedChanged += gcnew System::EventHandler(this, &frmStaff::Role_CheckedChanged);
			this->rdoAdmin->AutoSize = true;
			this->rdoAdmin->Location = System::Drawing::Point(15, 118);
			this->rdoAdmin->Name = L"rdoAdmin";
			this->rdoAdmin->Text = L"Admin (Registry)";
			this->rdoAdmin->CheckedChanged += gcnew System::EventHandler(this, &frmStaff::Role_CheckedChanged);
			this->lblStaffIdCaption->AutoSize = true;
			this->lblStaffIdCaption->Location = System::Drawing::Point(240, 18);
			this->lblStaffIdCaption->Name = L"lblStaffIdCaption";
			this->lblStaffIdCaption->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblStaffIdCaption->Text = L"Staff ID";
			this->lblStaffId->AutoSize = true;
			this->lblStaffId->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblStaffId->Location = System::Drawing::Point(380, 18);
			this->lblStaffId->Name = L"lblStaffId";
			this->lblStaffId->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblStaffId->Text = L"(new)";
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Location = System::Drawing::Point(240, 53);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDepartment->Text = L"Department";
			this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDepartment->Location = System::Drawing::Point(380, 50);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboDepartment->Size = System::Drawing::Size(340, 26);
			this->cboDepartment->TabIndex = 1;
			this->lblJobTitle->AutoSize = true;
			this->lblJobTitle->Location = System::Drawing::Point(240, 88);
			this->lblJobTitle->Name = L"lblJobTitle";
			this->lblJobTitle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblJobTitle->Text = L"Job title *";
			this->txtJobTitle->Location = System::Drawing::Point(380, 85);
			this->txtJobTitle->MaxLength = 100;
			this->txtJobTitle->Name = L"txtJobTitle";
			this->txtJobTitle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtJobTitle->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtJobTitle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtJobTitle->Size = System::Drawing::Size(240, 24);
			this->txtJobTitle->TabIndex = 2;
			this->lblHireDate->AutoSize = true;
			this->lblHireDate->Location = System::Drawing::Point(240, 123);
			this->lblHireDate->Name = L"lblHireDate";
			this->lblHireDate->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblHireDate->Text = L"Hire date";
			this->dtpHireDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpHireDate->Location = System::Drawing::Point(380, 120);
			this->dtpHireDate->Name = L"dtpHireDate";
			this->dtpHireDate->Size = System::Drawing::Size(140, 24);
			this->dtpHireDate->TabIndex = 3;
			this->lblEmploymentType->AutoSize = true;
			this->lblEmploymentType->Location = System::Drawing::Point(540, 123);
			this->lblEmploymentType->Name = L"lblEmploymentType";
			this->lblEmploymentType->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEmploymentType->Text = L"Type";
			this->cboEmploymentType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboEmploymentType->Location = System::Drawing::Point(590, 120);
			this->cboEmploymentType->Name = L"cboEmploymentType";
			this->cboEmploymentType->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboEmploymentType->Size = System::Drawing::Size(130, 26);
			this->cboEmploymentType->TabIndex = 4;
			//
			// tabDetails: one group for faculty, one for admin (shown by role)
			//
			this->tabDetails->Controls->Add(this->grpFaculty);
			this->tabDetails->Controls->Add(this->grpAdmin);
			this->tabDetails->Name = L"tabDetails";
			this->tabDetails->BackColor = System::Drawing::Color::White;
			this->tabDetails->Text = L"Role details";
			this->grpFaculty->Controls->Add(this->lblQualification);
			this->grpFaculty->Controls->Add(this->cboQualification);
			this->grpFaculty->Controls->Add(this->lblSpecialization);
			this->grpFaculty->Controls->Add(this->txtSpecialization);
			this->grpFaculty->Controls->Add(this->lblExperience);
			this->grpFaculty->Controls->Add(this->nudExperience);
			this->grpFaculty->Controls->Add(this->lblRank);
			this->grpFaculty->Controls->Add(this->cboRank);
			this->grpFaculty->Controls->Add(this->lblSupervisor);
			this->grpFaculty->Controls->Add(this->cboSupervisor);
			this->grpFaculty->Location = System::Drawing::Point(15, 10);
			this->grpFaculty->Name = L"grpFaculty";
			this->grpFaculty->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->grpFaculty->Size = System::Drawing::Size(530, 155);
			this->grpFaculty->TabIndex = 0;
			this->grpFaculty->TabStop = false;
			this->grpFaculty->Text = L"Faculty (Lecturer / Faculty Intern)";
			this->lblQualification->AutoSize = true;
			this->lblQualification->Location = System::Drawing::Point(15, 30);
			this->lblQualification->Name = L"lblQualification";
			this->lblQualification->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblQualification->Text = L"Highest qualification *";
			this->cboQualification->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboQualification->Location = System::Drawing::Point(190, 27);
			this->cboQualification->Name = L"cboQualification";
			this->cboQualification->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboQualification->Size = System::Drawing::Size(120, 26);
			this->cboQualification->TabIndex = 0;
			this->lblExperience->AutoSize = true;
			this->lblExperience->Location = System::Drawing::Point(330, 30);
			this->lblExperience->Name = L"lblExperience";
			this->lblExperience->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblExperience->Text = L"Years exp.";
			this->nudExperience->Location = System::Drawing::Point(430, 27);
			this->nudExperience->Maximum = System::Decimal(50);
			this->nudExperience->Name = L"nudExperience";
			this->nudExperience->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudExperience->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudExperience->Size = System::Drawing::Size(70, 24);
			this->nudExperience->TabIndex = 1;
			this->lblSpecialization->AutoSize = true;
			this->lblSpecialization->Location = System::Drawing::Point(15, 65);
			this->lblSpecialization->Name = L"lblSpecialization";
			this->lblSpecialization->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblSpecialization->Text = L"Specialization";
			this->txtSpecialization->Location = System::Drawing::Point(190, 62);
			this->txtSpecialization->MaxLength = 200;
			this->txtSpecialization->Name = L"txtSpecialization";
			this->txtSpecialization->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtSpecialization->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtSpecialization->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtSpecialization->Size = System::Drawing::Size(310, 24);
			this->txtSpecialization->TabIndex = 2;
			this->lblRank->AutoSize = true;
			this->lblRank->Location = System::Drawing::Point(15, 100);
			this->lblRank->Name = L"lblRank";
			this->lblRank->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblRank->Text = L"Rank (Lecturer)";
			this->cboRank->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboRank->Location = System::Drawing::Point(190, 97);
			this->cboRank->Name = L"cboRank";
			this->cboRank->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboRank->Size = System::Drawing::Size(180, 26);
			this->cboRank->TabIndex = 3;
			this->lblSupervisor->AutoSize = true;
			this->lblSupervisor->Location = System::Drawing::Point(15, 100);
			this->lblSupervisor->Name = L"lblSupervisor";
			this->lblSupervisor->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblSupervisor->Text = L"Supervisor (FI)";
			this->cboSupervisor->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSupervisor->Location = System::Drawing::Point(190, 97);
			this->cboSupervisor->Name = L"cboSupervisor";
			this->cboSupervisor->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboSupervisor->Size = System::Drawing::Size(240, 26);
			this->cboSupervisor->TabIndex = 4;
			this->grpAdmin->Controls->Add(this->lblPosition);
			this->grpAdmin->Controls->Add(this->cboPosition);
			this->grpAdmin->Controls->Add(this->lblAccessLevel);
			this->grpAdmin->Controls->Add(this->nudAccessLevel);
			this->grpAdmin->Location = System::Drawing::Point(15, 10);
			this->grpAdmin->Name = L"grpAdmin";
			this->grpAdmin->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->grpAdmin->Size = System::Drawing::Size(530, 100);
			this->grpAdmin->TabIndex = 1;
			this->grpAdmin->TabStop = false;
			this->grpAdmin->Text = L"Admin (Registry)";
			this->lblPosition->AutoSize = true;
			this->lblPosition->Location = System::Drawing::Point(15, 30);
			this->lblPosition->Name = L"lblPosition";
			this->lblPosition->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPosition->Text = L"Position *";
			this->cboPosition->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboPosition->Location = System::Drawing::Point(190, 27);
			this->cboPosition->Name = L"cboPosition";
			this->cboPosition->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboPosition->Size = System::Drawing::Size(200, 26);
			this->cboPosition->TabIndex = 0;
			this->lblAccessLevel->AutoSize = true;
			this->lblAccessLevel->Location = System::Drawing::Point(15, 65);
			this->lblAccessLevel->Name = L"lblAccessLevel";
			this->lblAccessLevel->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblAccessLevel->Text = L"Access level (1-3)";
			this->nudAccessLevel->Location = System::Drawing::Point(190, 62);
			this->nudAccessLevel->Maximum = System::Decimal(3);
			this->nudAccessLevel->Minimum = System::Decimal(1);
			this->nudAccessLevel->Name = L"nudAccessLevel";
			this->nudAccessLevel->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudAccessLevel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudAccessLevel->Size = System::Drawing::Size(70, 24);
			this->nudAccessLevel->TabIndex = 1;
			this->nudAccessLevel->Value = System::Decimal(1);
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
			this->btnSave->Click += gcnew System::EventHandler(this, &frmStaff::btnSave_Click);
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
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmStaff::btnUpdate_Click);
			this->btnToggleActive->Location = System::Drawing::Point(220, 235);
			this->btnToggleActive->Name = L"btnToggleActive";
			this->btnToggleActive->BackColor = System::Drawing::Color::White;
			this->btnToggleActive->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnToggleActive->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnToggleActive->FlatAppearance->BorderSize = 1;
			this->btnToggleActive->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnToggleActive->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnToggleActive->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnToggleActive->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnToggleActive->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnToggleActive->UseVisualStyleBackColor = false;
			this->btnToggleActive->Size = System::Drawing::Size(170, 32);
			this->btnToggleActive->TabIndex = 3;
			this->btnToggleActive->Text = L"&Activate / Deactivate";
			this->btnToggleActive->Click += gcnew System::EventHandler(this, &frmStaff::btnToggleActive_Click);
			this->btnDelete->Location = System::Drawing::Point(395, 235);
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
			this->btnDelete->TabIndex = 4;
			this->btnDelete->Text = L"&Delete";
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmStaff::btnDelete_Click);
			this->btnClear->Location = System::Drawing::Point(495, 235);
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
			this->btnClear->Click += gcnew System::EventHandler(this, &frmStaff::btnClear_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(595, 235);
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
			// dgvStaff
			//
			this->dgvStaff->AllowUserToAddRows = false;
			this->dgvStaff->AllowUserToDeleteRows = false;
			this->dgvStaff->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvStaff->Location = System::Drawing::Point(20, 280);
			this->dgvStaff->MultiSelect = false;
			this->dgvStaff->Name = L"dgvStaff";
			this->dgvStaff->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvStaffAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvStaff->AlternatingRowsDefaultCellStyle = dgvStaffAltStyle;
			this->dgvStaff->BackgroundColor = System::Drawing::Color::White;
			this->dgvStaff->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvStaff->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvStaff->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvStaffHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvStaffHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvStaffHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvStaffHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvStaffHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvStaffHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvStaffHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvStaff->ColumnHeadersDefaultCellStyle = dgvStaffHeaderStyle;
			this->dgvStaff->ColumnHeadersHeight = 36;
			this->dgvStaff->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvStaffCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvStaffCellStyle->BackColor = System::Drawing::Color::White;
			dgvStaffCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvStaffCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvStaffCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvStaffCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvStaffCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvStaffCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvStaff->DefaultCellStyle = dgvStaffCellStyle;
			this->dgvStaff->EnableHeadersVisualStyles = false;
			this->dgvStaff->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvStaff->RowTemplate->Height = 30;
			this->dgvStaff->ReadOnly = true;
			this->dgvStaff->RowHeadersVisible = false;
			this->dgvStaff->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvStaff->Size = System::Drawing::Size(880, 260);
			this->dgvStaff->TabIndex = 6;
			this->dgvStaff->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmStaff::dgvStaff_CellClick);
			//
			// frmStaff
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(920, 560);
			this->Controls->Add(this->dgvStaff);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnToggleActive);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->tabStaff);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmStaff";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Register Staff";
			this->tabStaff->ResumeLayout(false);
			this->tabPersonal->ResumeLayout(false);
			this->tabPersonal->PerformLayout();
			this->tabEmployment->ResumeLayout(false);
			this->tabEmployment->PerformLayout();
			this->tabDetails->ResumeLayout(false);
			this->grpRole->ResumeLayout(false);
			this->grpRole->PerformLayout();
			this->grpFaculty->ResumeLayout(false);
			this->grpFaculty->PerformLayout();
			this->grpAdmin->ResumeLayout(false);
			this->grpAdmin->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudExperience))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudAccessLevel))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStaff))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// helpers

		bool IsFacultyRole() { return rdoLecturer->Checked || rdoFI->Checked; }

		// users.role value for the ticked radio button
		String^ SelectedRole()
		{
			if (rdoLecturer->Checked) return "LECTURER";
			if (rdoFI->Checked) return "FACULTY_INTERN";
			if (rdoCounselor->Checked) return "COUNSELOR";
			if (rdoAdmin->Checked) return "ADMIN";
			return nullptr;
		}

		static Object^ ComboValue(ComboBox^ cbo)
		{
			return cbo->SelectedIndex == -1 ? (Object^)DBNull::Value : cbo->SelectedValue;
		}

		static Object^ ComboText(ComboBox^ cbo)
		{
			return cbo->SelectedIndex == -1 ? (Object^)DBNull::Value : (Object^)cbo->Text;
		}

		void LoadGrid()
		{
			dgvStaff->DataSource = DatabaseManager::Query(
				"SELECT s.person_id AS ID, s.staff_id AS `Staff ID`, CONCAT(p.first_name, ' ', p.last_name) AS Name, "
				"       u.role AS Role, d.code AS Dept, s.job_title AS `Job title`, u.username AS Username, "
				"       IF(u.is_active, 'Active', 'Inactive') AS Account "
				"FROM staff s JOIN people p ON p.person_id = s.person_id JOIN users u ON u.user_id = p.user_id "
				"LEFT JOIN departments d ON d.department_id = s.department_id ORDER BY s.staff_id");
			dgvStaff->Columns["ID"]->Visible = false;
		}

		void ClearFields()
		{
			selectedPersonId = 0;
			lblStaffId->Text = "(new)";
			// the role can only be chosen for a new person
			grpRole->Enabled = true;
			for each (Control ^ c in gcnew cli::array<Control^>{ txtFirstName, txtLastName, txtEmail, mtbPhone,
				txtJobTitle, txtSpecialization })
				c->Text = "";
			for each (ComboBox ^ c in gcnew cli::array<ComboBox^>{ cboGender, cboNationality, cboDepartment,
				cboQualification, cboRank, cboSupervisor, cboPosition })
				c->SelectedIndex = -1;
			dtpDOB->Value = dtpDOB->MaxDate;
			dtpHireDate->Value = DateTime::Today;
			cboEmploymentType->SelectedIndex = 0;
			nudExperience->Value = 0;
			nudAccessLevel->Value = 1;
			rdoLecturer->Checked = true;
			ShowRoleFields();
			tabStaff->SelectedTab = tabPersonal;
		}

		// Show only the fields that belong to the chosen role
		void ShowRoleFields()
		{
			grpFaculty->Visible = IsFacultyRole();
			grpAdmin->Visible = rdoAdmin->Checked;
			lblRank->Visible = rdoLecturer->Checked;
			cboRank->Visible = rdoLecturer->Checked;
			lblSupervisor->Visible = rdoFI->Checked;
			cboSupervisor->Visible = rdoFI->Checked;
		}

		bool InputIsValid()
		{
			String^ problem = nullptr;
			TabPage^ tab = tabPersonal;
			if (txtFirstName->Text->Trim() == "" || txtLastName->Text->Trim() == "")
				problem = "First and last name are required.";
			else if (cboGender->SelectedIndex == -1 || cboNationality->SelectedIndex == -1)
				problem = "Gender and nationality are required.";
			else if (!Regex::IsMatch(txtEmail->Text->Trim(), "^[^@\\s]+@[^@\\s]+\\.[^@\\s]+$"))
				problem = "Enter a valid email address.";
			else if (txtJobTitle->Text->Trim() == "") { problem = "Job title is required."; tab = tabEmployment; }
			else if (IsFacultyRole() && cboDepartment->SelectedIndex == -1) {
				problem = "Lecturers and FIs must belong to a department."; tab = tabEmployment;
			}
			else if (IsFacultyRole() && cboQualification->SelectedIndex == -1) {
				problem = "Choose the highest qualification."; tab = tabDetails;
			}
			else if (rdoAdmin->Checked && cboPosition->SelectedIndex == -1) {
				problem = "Choose the admin position."; tab = tabDetails;
			}
			if (problem == nullptr) return true;
			tabStaff->SelectedTab = tab;
			MessageBox::Show(problem, "Missing data", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return false;
		}

		void ShowError(Exception^ ex)
		{
			if (DatabaseManager::IsDuplicateError(ex))
				MessageBox::Show("Another person already uses this email address.", "Duplicate",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			else
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// people + staff columns are the same for INSERT and UPDATE
		void WritePersonAndStaff(MySqlTransaction^ tx, int userId, String^ staffId)
		{
			Object^ phone = mtbPhone->MaskCompleted ? (Object^)mtbPhone->Text : (Object^)DBNull::Value;
			if (selectedPersonId == 0) {
				selectedPersonId = DatabaseManager::Insert(tx,
					"INSERT INTO people (user_id, first_name, last_name, date_of_birth, gender, nationality, email, phone) "
					"VALUES (@uid, @fn, @ln, @dob, @g, @nat, @em, @ph)",
					"@uid", userId, "@fn", txtFirstName->Text->Trim(), "@ln", txtLastName->Text->Trim(),
					"@dob", dtpDOB->Value.Date, "@g", cboGender->Text, "@nat", cboNationality->Text,
					"@em", txtEmail->Text->Trim(), "@ph", phone);
				DatabaseManager::Execute(tx,
					"INSERT INTO staff (person_id, staff_id, department_id, job_title, hire_date, employment_type) "
					"VALUES (@pid, @sid, @d, @jt, @hd, @et)",
					"@pid", selectedPersonId, "@sid", staffId, "@d", ComboValue(cboDepartment),
					"@jt", txtJobTitle->Text->Trim(), "@hd", dtpHireDate->Value.Date, "@et", cboEmploymentType->Text);
			}
			else {
				DatabaseManager::Execute(tx,
					"UPDATE people SET first_name = @fn, last_name = @ln, date_of_birth = @dob, gender = @g, "
					"nationality = @nat, email = @em, phone = @ph WHERE person_id = @pid",
					"@fn", txtFirstName->Text->Trim(), "@ln", txtLastName->Text->Trim(), "@dob", dtpDOB->Value.Date,
					"@g", cboGender->Text, "@nat", cboNationality->Text, "@em", txtEmail->Text->Trim(),
					"@ph", phone, "@pid", selectedPersonId);
				DatabaseManager::Execute(tx,
					"UPDATE staff SET department_id = @d, job_title = @jt, hire_date = @hd, employment_type = @et "
					"WHERE person_id = @pid",
					"@d", ComboValue(cboDepartment), "@jt", txtJobTitle->Text->Trim(), "@hd", dtpHireDate->Value.Date,
					"@et", cboEmploymentType->Text, "@pid", selectedPersonId);
			}
		}

		// The child row that depends on the role.
		void WriteRoleRow(MySqlTransaction^ tx)
		{
			if (IsFacultyRole()) {
				DatabaseManager::Execute(tx,
					"INSERT INTO faculty (person_id, highest_qualification, specialization, years_experience, "
					"academic_rank, supervisor_id) VALUES (@pid, @q, @sp, @x, @r, @sup) "
					"ON DUPLICATE KEY UPDATE highest_qualification = VALUES(highest_qualification), "
					"specialization = VALUES(specialization), years_experience = VALUES(years_experience), "
					"academic_rank = VALUES(academic_rank), supervisor_id = VALUES(supervisor_id)",
					"@pid", selectedPersonId, "@q", cboQualification->Text,
					"@sp", DatabaseManager::NullIfEmpty(txtSpecialization->Text), "@x", nudExperience->Value,
					"@r", rdoLecturer->Checked ? ComboText(cboRank) : (Object^)DBNull::Value,
					"@sup", rdoFI->Checked ? ComboValue(cboSupervisor) : (Object^)DBNull::Value);
			}
			else if (rdoAdmin->Checked) {
				DatabaseManager::Execute(tx,
					"INSERT INTO admin_staff (person_id, position, access_level) VALUES (@pid, @pos, @lvl) "
					"ON DUPLICATE KEY UPDATE position = VALUES(position), access_level = VALUES(access_level)",
					"@pid", selectedPersonId, "@pos", cboPosition->Text, "@lvl", nudAccessLevel->Value);
			}
		}

		// events

		System::Void Role_CheckedChanged(System::Object^ sender, System::EventArgs^ e) { ShowRoleFields(); }

		System::Void dgvStaff_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex < 0) return;
			try {
				int personId = Convert::ToInt32(dgvStaff->Rows[e->RowIndex]->Cells["ID"]->Value);
				DataRow^ r = DatabaseManager::Query(
					"SELECT p.*, s.*, u.role, f.highest_qualification, f.specialization, f.years_experience, "
					"       f.academic_rank, f.supervisor_id, a.position, a.access_level "
					"FROM people p JOIN staff s ON s.person_id = p.person_id JOIN users u ON u.user_id = p.user_id "
					"LEFT JOIN faculty f ON f.person_id = p.person_id "
					"LEFT JOIN admin_staff a ON a.person_id = p.person_id WHERE p.person_id = @id",
					"@id", personId)->Rows[0];
				ClearFields();
				selectedPersonId = personId;
				lblStaffId->Text = r["staff_id"]->ToString();
				String^ role = r["role"]->ToString();
				rdoLecturer->Checked = role == "LECTURER";
				rdoFI->Checked = role == "FACULTY_INTERN";
				rdoCounselor->Checked = role == "COUNSELOR";
				rdoAdmin->Checked = role == "ADMIN";
				// changing role would change the class: not allowed
				grpRole->Enabled = false;
				txtFirstName->Text = r["first_name"]->ToString();
				txtLastName->Text = r["last_name"]->ToString();
				dtpDOB->Value = Convert::ToDateTime(r["date_of_birth"]);
				cboGender->SelectedItem = r["gender"]->ToString();
				cboNationality->SelectedItem = r["nationality"]->ToString();
				txtEmail->Text = r["email"]->ToString();
				mtbPhone->Text = DatabaseManager::Str(r["phone"]);
				if (r["department_id"] != DBNull::Value) cboDepartment->SelectedValue = r["department_id"];
				txtJobTitle->Text = r["job_title"]->ToString();
				dtpHireDate->Value = Convert::ToDateTime(r["hire_date"]);
				cboEmploymentType->SelectedItem = r["employment_type"]->ToString();
				cboQualification->SelectedItem = DatabaseManager::Str(r["highest_qualification"]);
				txtSpecialization->Text = DatabaseManager::Str(r["specialization"]);
				nudExperience->Value = DatabaseManager::Int(r["years_experience"]);
				cboRank->SelectedItem = DatabaseManager::Str(r["academic_rank"]);
				if (r["supervisor_id"] != DBNull::Value) cboSupervisor->SelectedValue = r["supervisor_id"];
				cboPosition->SelectedItem = DatabaseManager::Str(r["position"]);
				if (r["access_level"] != DBNull::Value) nudAccessLevel->Value = Convert::ToDecimal(r["access_level"]);
				ShowRoleFields();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// CREATE: users -> people -> staff -> faculty / admin_staff
		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			selectedPersonId = 0;
			if (!InputIsValid()) return;
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();

				int number = Convert::ToInt32(DatabaseManager::Scalar(tx,
					"SELECT COALESCE(MAX(CAST(SUBSTRING(staff_id, 4) AS UNSIGNED)), 0) + 1 FROM staff"));
				String^ staffId = "ST-" + number.ToString("0000");

				// username = firstname.lastname (+ number if already taken)
				String^ username = (txtFirstName->Text->Trim() + "." + txtLastName->Text->Trim())->ToLower()->Replace(" ", "");
				if (Convert::ToInt32(DatabaseManager::Scalar(tx, "SELECT COUNT(*) FROM users WHERE username = @u", "@u", username)) > 0)
					username += number;

				String^ tempPassword = UserAccount::NewTemporaryPassword();
				String^ salt = UserAccount::NewSalt();
				int userId = DatabaseManager::Insert(tx,
					"INSERT INTO users (username, password_hash, salt, role, must_change_password) "
					"VALUES (@u, @h, @s, @r, 1)",
					"@u", username, "@h", UserAccount::Hash(salt, tempPassword), "@s", salt, "@r", SelectedRole());

				WritePersonAndStaff(tx, userId, staffId);
				WriteRoleRow(tx);
				tx->Commit();

				MessageBox::Show("Staff member registered.\n\nStaff ID:  " + staffId + "\nUsername:  " + username +
					"\nTemporary password:  " + tempPassword + "\n\nThey must change the password at first login.",
					"Staff created", MessageBoxButtons::OK, MessageBoxIcon::Information);
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				selectedPersonId = 0;
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedPersonId == 0) { MessageBox::Show("Click a staff member in the list first.", "Nothing selected"); return; }
			if (!InputIsValid()) return;
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				WritePersonAndStaff(tx, 0, nullptr);
				WriteRoleRow(tx);
				tx->Commit();
				MessageBox::Show("Staff member updated.", "Updated");
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}

		// Staff are never deleted (their grades and payments must keep a name);
		System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedPersonId == 0) { MessageBox::Show("Click a staff member in the list first.", "Nothing selected"); return; }
			String^ name = txtFirstName->Text + " " + txtLastName->Text;
			if (MessageBox::Show("Delete " + name + " and their login permanently?", "Delete staff",
				MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes)
				return;
			try {
				// deleting the login removes the person, staff and faculty/admin rows too (ON DELETE CASCADE)
				DatabaseManager::Execute(
					"DELETE FROM users WHERE user_id = (SELECT user_id FROM people WHERE person_id = @id)",
					"@id", selectedPersonId);
				MessageBox::Show(name + " was deleted.", "Deleted");
			}
			catch (Exception^ ex) {
				if (!DatabaseManager::IsForeignKeyError(ex)) { ShowError(ex); return; }
				if (MessageBox::Show(name + " teaches courses or has recorded grades or payments, so the record must be kept.\n"
					"Deactivate their login instead?", "Cannot delete",
					MessageBoxButtons::YesNo, MessageBoxIcon::Information) != System::Windows::Forms::DialogResult::Yes)
					return;
				try {
					DatabaseManager::Execute(
						"UPDATE users u JOIN people p ON p.user_id = u.user_id SET u.is_active = 0 WHERE p.person_id = @id",
						"@id", selectedPersonId);
				}
				catch (Exception^ ex2) { ShowError(ex2); return; }
			}
			ClearFields();
			LoadGrid();
		}

		System::Void btnToggleActive_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedPersonId == 0) { MessageBox::Show("Click a staff member in the list first.", "Nothing selected"); return; }
			try {
				DatabaseManager::Execute(
					"UPDATE users u JOIN people p ON p.user_id = u.user_id "
					"SET u.is_active = NOT u.is_active, u.failed_attempts = 0 WHERE p.person_id = @id",
					"@id", selectedPersonId);
				ClearFields();
				LoadGrid();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) { ClearFields(); }
	};
}
