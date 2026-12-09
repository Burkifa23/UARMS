#pragma once
// Fees & Payments, Admin only. Three tabs
#include "Staff.h"
#include "CsvExport.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmFees : public System::Windows::Forms::Form
	{
	public:
		frmFees(AdminStaff^ admin)
		{
			InitializeComponent();
			this->admin = admin;
			cboMethod->Items->AddRange(gcnew cli::array<Object^>{ "BANK_TRANSFER", "MOBILE_MONEY", "CARD", "CASH" });
			try {
				cboTerm->DataSource = Terms();
				cboTerm->DisplayMember = "label";
				cboTerm->ValueMember = "term_id";
				cboPayTerm->DataSource = Terms();
				cboPayTerm->DisplayMember = "label";
				cboPayTerm->ValueMember = "term_id";
				cboProgramme->DataSource = DatabaseManager::Query(
					"SELECT programme_id, CONCAT(code, ' - ', name) AS label FROM programmes ORDER BY code");
				cboProgramme->DisplayMember = "label";
				cboProgramme->ValueMember = "programme_id";
				ready = true;
				LoadCharged();
				LoadOutstanding();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmFees()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		// recorded as the person who took each payment
		AdminStaff^ admin;
		bool ready = false;
		// person_id of the student found on the Payment tab
		int foundStudentId = 0;

		System::Windows::Forms::TabControl^ tabFees;
		System::Windows::Forms::TabPage^ tabCharge;
		System::Windows::Forms::TabPage^ tabPayment;
		System::Windows::Forms::TabPage^ tabOutstanding;
		System::Windows::Forms::TabPage^ tabEdit;
		// Charge
		System::Windows::Forms::Label^ lblTerm;
		System::Windows::Forms::ComboBox^ cboTerm;
		System::Windows::Forms::Label^ lblProgramme;
		System::Windows::Forms::ComboBox^ cboProgramme;
		System::Windows::Forms::Label^ lblDescription;
		System::Windows::Forms::TextBox^ txtDescription;
		System::Windows::Forms::Label^ lblAmount;
		System::Windows::Forms::NumericUpDown^ nudAmount;
		System::Windows::Forms::Label^ lblDue;
		System::Windows::Forms::DateTimePicker^ dtpDue;
		System::Windows::Forms::Button^ btnChargeAll;
		System::Windows::Forms::DataGridView^ dgvCharged;
		// Payment
		System::Windows::Forms::Label^ lblFind;
		System::Windows::Forms::TextBox^ txtFindStudent;
		System::Windows::Forms::Button^ btnFind;
		System::Windows::Forms::Label^ lblFoundName;
		System::Windows::Forms::DataGridView^ dgvBalance;
		System::Windows::Forms::Label^ lblPayTerm;
		System::Windows::Forms::ComboBox^ cboPayTerm;
		System::Windows::Forms::Label^ lblPayAmount;
		System::Windows::Forms::NumericUpDown^ nudPayAmount;
		System::Windows::Forms::Label^ lblMethod;
		System::Windows::Forms::ComboBox^ cboMethod;
		System::Windows::Forms::Label^ lblReference;
		System::Windows::Forms::TextBox^ txtReference;
		System::Windows::Forms::Label^ lblPayDate;
		System::Windows::Forms::DateTimePicker^ dtpPayDate;
		System::Windows::Forms::Button^ btnRecordPayment;
		// Outstanding
		System::Windows::Forms::Label^ lblOutstandingTotal;
		System::Windows::Forms::DataGridView^ dgvOutstanding;
		System::Windows::Forms::Button^ btnRefresh;
		System::Windows::Forms::Button^ btnExportCsv;
		System::Windows::Forms::Label^ lblEditFind;
		System::Windows::Forms::TextBox^ txtEditStudent;
		System::Windows::Forms::Button^ btnEditFind;
		System::Windows::Forms::Label^ lblEditName;
		System::Windows::Forms::Label^ lblEditFees;
		System::Windows::Forms::DataGridView^ dgvEditFees;
		System::Windows::Forms::Label^ lblEditDescription;
		System::Windows::Forms::TextBox^ txtEditDescription;
		System::Windows::Forms::Label^ lblEditAmount;
		System::Windows::Forms::NumericUpDown^ nudEditAmount;
		System::Windows::Forms::Button^ btnUpdateFee;
		System::Windows::Forms::Button^ btnDeleteFee;
		System::Windows::Forms::Label^ lblEditPayments;
		System::Windows::Forms::DataGridView^ dgvEditPayments;
		System::Windows::Forms::Button^ btnDeletePayment;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvEditFeesHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvEditFeesCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvEditFeesAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvEditPaymentsHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvEditPaymentsCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvEditPaymentsAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvChargedHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvChargedCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvChargedAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvBalanceHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvBalanceCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvBalanceAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvOutstandingHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvOutstandingCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvOutstandingAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->tabFees = (gcnew System::Windows::Forms::TabControl());
			this->tabCharge = (gcnew System::Windows::Forms::TabPage());
			this->tabPayment = (gcnew System::Windows::Forms::TabPage());
			this->tabOutstanding = (gcnew System::Windows::Forms::TabPage());
			this->tabEdit = (gcnew System::Windows::Forms::TabPage());
			this->lblEditFind = (gcnew System::Windows::Forms::Label());
			this->txtEditStudent = (gcnew System::Windows::Forms::TextBox());
			this->btnEditFind = (gcnew System::Windows::Forms::Button());
			this->lblEditName = (gcnew System::Windows::Forms::Label());
			this->lblEditFees = (gcnew System::Windows::Forms::Label());
			this->dgvEditFees = (gcnew System::Windows::Forms::DataGridView());
			this->lblEditDescription = (gcnew System::Windows::Forms::Label());
			this->txtEditDescription = (gcnew System::Windows::Forms::TextBox());
			this->lblEditAmount = (gcnew System::Windows::Forms::Label());
			this->nudEditAmount = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnUpdateFee = (gcnew System::Windows::Forms::Button());
			this->btnDeleteFee = (gcnew System::Windows::Forms::Button());
			this->lblEditPayments = (gcnew System::Windows::Forms::Label());
			this->dgvEditPayments = (gcnew System::Windows::Forms::DataGridView());
			this->btnDeletePayment = (gcnew System::Windows::Forms::Button());
			this->lblTerm = (gcnew System::Windows::Forms::Label());
			this->cboTerm = (gcnew System::Windows::Forms::ComboBox());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->lblDescription = (gcnew System::Windows::Forms::Label());
			this->txtDescription = (gcnew System::Windows::Forms::TextBox());
			this->lblAmount = (gcnew System::Windows::Forms::Label());
			this->nudAmount = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblDue = (gcnew System::Windows::Forms::Label());
			this->dtpDue = (gcnew System::Windows::Forms::DateTimePicker());
			this->btnChargeAll = (gcnew System::Windows::Forms::Button());
			this->dgvCharged = (gcnew System::Windows::Forms::DataGridView());
			this->lblFind = (gcnew System::Windows::Forms::Label());
			this->txtFindStudent = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->lblFoundName = (gcnew System::Windows::Forms::Label());
			this->dgvBalance = (gcnew System::Windows::Forms::DataGridView());
			this->lblPayTerm = (gcnew System::Windows::Forms::Label());
			this->cboPayTerm = (gcnew System::Windows::Forms::ComboBox());
			this->lblPayAmount = (gcnew System::Windows::Forms::Label());
			this->nudPayAmount = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblMethod = (gcnew System::Windows::Forms::Label());
			this->cboMethod = (gcnew System::Windows::Forms::ComboBox());
			this->lblReference = (gcnew System::Windows::Forms::Label());
			this->txtReference = (gcnew System::Windows::Forms::TextBox());
			this->lblPayDate = (gcnew System::Windows::Forms::Label());
			this->dtpPayDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->btnRecordPayment = (gcnew System::Windows::Forms::Button());
			this->lblOutstandingTotal = (gcnew System::Windows::Forms::Label());
			this->dgvOutstanding = (gcnew System::Windows::Forms::DataGridView());
			this->btnRefresh = (gcnew System::Windows::Forms::Button());
			this->btnExportCsv = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->tabFees->SuspendLayout();
			this->tabCharge->SuspendLayout();
			this->tabPayment->SuspendLayout();
			this->tabOutstanding->SuspendLayout();
			this->tabEdit->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEditFees))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEditPayments))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudEditAmount))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudAmount))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCharged))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvBalance))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudPayAmount))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOutstanding))->BeginInit();
			this->SuspendLayout();
			//
			// tabFees
			//
			this->tabFees->Controls->Add(this->tabCharge);
			this->tabFees->Controls->Add(this->tabPayment);
			this->tabFees->Controls->Add(this->tabOutstanding);
			this->tabFees->Controls->Add(this->tabEdit);
			this->tabFees->Location = System::Drawing::Point(15, 15);
			this->tabFees->Name = L"tabFees";
			this->tabFees->SelectedIndex = 0;
			this->tabFees->Size = System::Drawing::Size(860, 470);
			this->tabFees->TabIndex = 0;
			//
			// tabCharge  (labels x = 15, inputs x = 150)
			//
			this->tabCharge->Controls->Add(this->lblTerm);
			this->tabCharge->Controls->Add(this->cboTerm);
			this->tabCharge->Controls->Add(this->lblProgramme);
			this->tabCharge->Controls->Add(this->cboProgramme);
			this->tabCharge->Controls->Add(this->lblDescription);
			this->tabCharge->Controls->Add(this->txtDescription);
			this->tabCharge->Controls->Add(this->lblAmount);
			this->tabCharge->Controls->Add(this->nudAmount);
			this->tabCharge->Controls->Add(this->lblDue);
			this->tabCharge->Controls->Add(this->dtpDue);
			this->tabCharge->Controls->Add(this->btnChargeAll);
			this->tabCharge->Controls->Add(this->dgvCharged);
			this->tabCharge->Name = L"tabCharge";
			this->tabCharge->BackColor = System::Drawing::Color::White;
			this->tabCharge->Text = L"Charge Fees";
			this->lblTerm->AutoSize = true;
			this->lblTerm->Location = System::Drawing::Point(15, 18);
			this->lblTerm->Name = L"lblTerm";
			this->lblTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblTerm->Text = L"Term";
			this->cboTerm->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboTerm->Location = System::Drawing::Point(150, 15);
			this->cboTerm->Name = L"cboTerm";
			this->cboTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboTerm->Size = System::Drawing::Size(240, 26);
			this->cboTerm->TabIndex = 0;
			this->cboTerm->SelectedIndexChanged += gcnew System::EventHandler(this, &frmFees::ChargeFilter_Changed);
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Location = System::Drawing::Point(15, 53);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblProgramme->Text = L"Programme";
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Location = System::Drawing::Point(150, 50);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboProgramme->Size = System::Drawing::Size(340, 26);
			this->cboProgramme->TabIndex = 1;
			this->cboProgramme->SelectedIndexChanged += gcnew System::EventHandler(this, &frmFees::ChargeFilter_Changed);
			this->lblDescription->AutoSize = true;
			this->lblDescription->Location = System::Drawing::Point(15, 88);
			this->lblDescription->Name = L"lblDescription";
			this->lblDescription->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDescription->Text = L"Fee item";
			this->txtDescription->Location = System::Drawing::Point(150, 85);
			this->txtDescription->MaxLength = 100;
			this->txtDescription->Name = L"txtDescription";
			this->txtDescription->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtDescription->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtDescription->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtDescription->Size = System::Drawing::Size(240, 24);
			this->txtDescription->TabIndex = 2;
			this->txtDescription->Text = L"Tuition";
			this->lblAmount->AutoSize = true;
			this->lblAmount->Location = System::Drawing::Point(15, 123);
			this->lblAmount->Name = L"lblAmount";
			this->lblAmount->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblAmount->Text = L"Amount (GHS)";
			this->nudAmount->DecimalPlaces = 2;
			this->nudAmount->Location = System::Drawing::Point(150, 120);
			this->nudAmount->Maximum = System::Decimal(1000000);
			this->nudAmount->Name = L"nudAmount";
			this->nudAmount->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudAmount->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudAmount->Size = System::Drawing::Size(140, 24);
			this->nudAmount->TabIndex = 3;
			this->nudAmount->ThousandsSeparator = true;
			this->lblDue->AutoSize = true;
			this->lblDue->Location = System::Drawing::Point(310, 123);
			this->lblDue->Name = L"lblDue";
			this->lblDue->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDue->Text = L"Due";
			this->dtpDue->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDue->Location = System::Drawing::Point(355, 120);
			this->dtpDue->Name = L"dtpDue";
			this->dtpDue->Size = System::Drawing::Size(135, 24);
			this->dtpDue->TabIndex = 4;
			this->btnChargeAll->Location = System::Drawing::Point(150, 160);
			this->btnChargeAll->Name = L"btnChargeAll";
			this->btnChargeAll->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnChargeAll->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnChargeAll->FlatAppearance->BorderSize = 0;
			this->btnChargeAll->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnChargeAll->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnChargeAll->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnChargeAll->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnChargeAll->ForeColor = System::Drawing::Color::White;
			this->btnChargeAll->UseVisualStyleBackColor = false;
			this->btnChargeAll->Size = System::Drawing::Size(260, 34);
			this->btnChargeAll->TabIndex = 5;
			this->btnChargeAll->Text = L"&Charge All Active Students";
			this->btnChargeAll->Click += gcnew System::EventHandler(this, &frmFees::btnChargeAll_Click);
			this->dgvCharged->AllowUserToAddRows = false;
			this->dgvCharged->AllowUserToDeleteRows = false;
			this->dgvCharged->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvCharged->Location = System::Drawing::Point(15, 210);
			this->dgvCharged->Name = L"dgvCharged";
			this->dgvCharged->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvChargedAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvCharged->AlternatingRowsDefaultCellStyle = dgvChargedAltStyle;
			this->dgvCharged->BackgroundColor = System::Drawing::Color::White;
			this->dgvCharged->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvCharged->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvCharged->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvChargedHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvChargedHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvChargedHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvChargedHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvChargedHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvChargedHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvChargedHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvCharged->ColumnHeadersDefaultCellStyle = dgvChargedHeaderStyle;
			this->dgvCharged->ColumnHeadersHeight = 36;
			this->dgvCharged->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvChargedCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvChargedCellStyle->BackColor = System::Drawing::Color::White;
			dgvChargedCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvChargedCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvChargedCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvChargedCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvChargedCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvChargedCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvCharged->DefaultCellStyle = dgvChargedCellStyle;
			this->dgvCharged->EnableHeadersVisualStyles = false;
			this->dgvCharged->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvCharged->RowTemplate->Height = 30;
			this->dgvCharged->ReadOnly = true;
			this->dgvCharged->RowHeadersVisible = false;
			this->dgvCharged->Size = System::Drawing::Size(820, 210);
			this->dgvCharged->TabIndex = 6;
			//
			// tabPayment  (left: find + balances; right: new payment at x = 450 / 570)
			//
			this->tabPayment->Controls->Add(this->lblFind);
			this->tabPayment->Controls->Add(this->txtFindStudent);
			this->tabPayment->Controls->Add(this->btnFind);
			this->tabPayment->Controls->Add(this->lblFoundName);
			this->tabPayment->Controls->Add(this->dgvBalance);
			this->tabPayment->Controls->Add(this->lblPayTerm);
			this->tabPayment->Controls->Add(this->cboPayTerm);
			this->tabPayment->Controls->Add(this->lblPayAmount);
			this->tabPayment->Controls->Add(this->nudPayAmount);
			this->tabPayment->Controls->Add(this->lblMethod);
			this->tabPayment->Controls->Add(this->cboMethod);
			this->tabPayment->Controls->Add(this->lblReference);
			this->tabPayment->Controls->Add(this->txtReference);
			this->tabPayment->Controls->Add(this->lblPayDate);
			this->tabPayment->Controls->Add(this->dtpPayDate);
			this->tabPayment->Controls->Add(this->btnRecordPayment);
			this->tabPayment->Name = L"tabPayment";
			this->tabPayment->BackColor = System::Drawing::Color::White;
			this->tabPayment->Text = L"Record Payment";
			this->lblFind->AutoSize = true;
			this->lblFind->Location = System::Drawing::Point(15, 18);
			this->lblFind->Name = L"lblFind";
			this->lblFind->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFind->Text = L"Student ID";
			this->txtFindStudent->Location = System::Drawing::Point(110, 15);
			this->txtFindStudent->Name = L"txtFindStudent";
			this->txtFindStudent->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtFindStudent->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtFindStudent->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtFindStudent->Size = System::Drawing::Size(180, 24);
			this->txtFindStudent->TabIndex = 0;
			this->btnFind->Location = System::Drawing::Point(300, 12);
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
			this->btnFind->TabIndex = 1;
			this->btnFind->Text = L"&Find";
			this->btnFind->Click += gcnew System::EventHandler(this, &frmFees::btnFind_Click);
			this->lblFoundName->AutoSize = true;
			this->lblFoundName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblFoundName->Location = System::Drawing::Point(15, 55);
			this->lblFoundName->Name = L"lblFoundName";
			this->lblFoundName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFoundName->Text = L"(no student selected)";
			this->dgvBalance->AllowUserToAddRows = false;
			this->dgvBalance->AllowUserToDeleteRows = false;
			this->dgvBalance->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvBalance->Location = System::Drawing::Point(15, 85);
			this->dgvBalance->Name = L"dgvBalance";
			this->dgvBalance->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvBalanceAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvBalance->AlternatingRowsDefaultCellStyle = dgvBalanceAltStyle;
			this->dgvBalance->BackgroundColor = System::Drawing::Color::White;
			this->dgvBalance->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvBalance->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvBalance->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvBalanceHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvBalanceHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvBalanceHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvBalanceHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvBalanceHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvBalanceHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvBalanceHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvBalance->ColumnHeadersDefaultCellStyle = dgvBalanceHeaderStyle;
			this->dgvBalance->ColumnHeadersHeight = 36;
			this->dgvBalance->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvBalanceCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvBalanceCellStyle->BackColor = System::Drawing::Color::White;
			dgvBalanceCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvBalanceCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvBalanceCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvBalanceCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvBalanceCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvBalanceCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvBalance->DefaultCellStyle = dgvBalanceCellStyle;
			this->dgvBalance->EnableHeadersVisualStyles = false;
			this->dgvBalance->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvBalance->RowTemplate->Height = 30;
			this->dgvBalance->ReadOnly = true;
			this->dgvBalance->RowHeadersVisible = false;
			this->dgvBalance->Size = System::Drawing::Size(400, 330);
			this->dgvBalance->TabIndex = 2;
			this->lblPayTerm->AutoSize = true;
			this->lblPayTerm->Location = System::Drawing::Point(450, 18);
			this->lblPayTerm->Name = L"lblPayTerm";
			this->lblPayTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPayTerm->Text = L"Term";
			this->cboPayTerm->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboPayTerm->Location = System::Drawing::Point(570, 15);
			this->cboPayTerm->Name = L"cboPayTerm";
			this->cboPayTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboPayTerm->Size = System::Drawing::Size(260, 26);
			this->cboPayTerm->TabIndex = 3;
			this->lblPayAmount->AutoSize = true;
			this->lblPayAmount->Location = System::Drawing::Point(450, 53);
			this->lblPayAmount->Name = L"lblPayAmount";
			this->lblPayAmount->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPayAmount->Text = L"Amount (GHS)";
			this->nudPayAmount->DecimalPlaces = 2;
			this->nudPayAmount->Location = System::Drawing::Point(570, 50);
			this->nudPayAmount->Maximum = System::Decimal(1000000);
			this->nudPayAmount->Name = L"nudPayAmount";
			this->nudPayAmount->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudPayAmount->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudPayAmount->Size = System::Drawing::Size(140, 24);
			this->nudPayAmount->TabIndex = 4;
			this->nudPayAmount->ThousandsSeparator = true;
			this->lblMethod->AutoSize = true;
			this->lblMethod->Location = System::Drawing::Point(450, 88);
			this->lblMethod->Name = L"lblMethod";
			this->lblMethod->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblMethod->Text = L"Method";
			this->cboMethod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboMethod->Location = System::Drawing::Point(570, 85);
			this->cboMethod->Name = L"cboMethod";
			this->cboMethod->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboMethod->Size = System::Drawing::Size(180, 26);
			this->cboMethod->TabIndex = 5;
			this->lblReference->AutoSize = true;
			this->lblReference->Location = System::Drawing::Point(450, 123);
			this->lblReference->Name = L"lblReference";
			this->lblReference->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblReference->Text = L"Reference *";
			this->txtReference->Location = System::Drawing::Point(570, 120);
			this->txtReference->MaxLength = 50;
			this->txtReference->Name = L"txtReference";
			this->txtReference->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtReference->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtReference->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtReference->Size = System::Drawing::Size(200, 24);
			this->txtReference->TabIndex = 6;
			this->lblPayDate->AutoSize = true;
			this->lblPayDate->Location = System::Drawing::Point(450, 158);
			this->lblPayDate->Name = L"lblPayDate";
			this->lblPayDate->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPayDate->Text = L"Date paid";
			this->dtpPayDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpPayDate->Location = System::Drawing::Point(570, 155);
			this->dtpPayDate->Name = L"dtpPayDate";
			this->dtpPayDate->Size = System::Drawing::Size(135, 24);
			this->dtpPayDate->TabIndex = 7;
			this->btnRecordPayment->Location = System::Drawing::Point(570, 195);
			this->btnRecordPayment->Name = L"btnRecordPayment";
			this->btnRecordPayment->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnRecordPayment->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnRecordPayment->FlatAppearance->BorderSize = 0;
			this->btnRecordPayment->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnRecordPayment->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnRecordPayment->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnRecordPayment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnRecordPayment->ForeColor = System::Drawing::Color::White;
			this->btnRecordPayment->UseVisualStyleBackColor = false;
			this->btnRecordPayment->Size = System::Drawing::Size(180, 34);
			this->btnRecordPayment->TabIndex = 8;
			this->btnRecordPayment->Text = L"&Record Payment";
			this->btnRecordPayment->Click += gcnew System::EventHandler(this, &frmFees::btnRecordPayment_Click);
			//
			// tabOutstanding
			//
			this->tabOutstanding->Controls->Add(this->lblOutstandingTotal);
			this->tabOutstanding->Controls->Add(this->dgvOutstanding);
			this->tabOutstanding->Controls->Add(this->btnRefresh);
			this->tabOutstanding->Controls->Add(this->btnExportCsv);
			this->tabOutstanding->Name = L"tabOutstanding";
			this->tabOutstanding->BackColor = System::Drawing::Color::White;
			this->tabOutstanding->Text = L"Outstanding Balances";
			this->lblOutstandingTotal->AutoSize = true;
			this->lblOutstandingTotal->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblOutstandingTotal->Location = System::Drawing::Point(15, 18);
			this->lblOutstandingTotal->Name = L"lblOutstandingTotal";
			this->lblOutstandingTotal->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblOutstandingTotal->Text = L"";
			this->dgvOutstanding->AllowUserToAddRows = false;
			this->dgvOutstanding->AllowUserToDeleteRows = false;
			this->dgvOutstanding->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvOutstanding->Location = System::Drawing::Point(15, 50);
			this->dgvOutstanding->Name = L"dgvOutstanding";
			this->dgvOutstanding->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvOutstandingAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvOutstanding->AlternatingRowsDefaultCellStyle = dgvOutstandingAltStyle;
			this->dgvOutstanding->BackgroundColor = System::Drawing::Color::White;
			this->dgvOutstanding->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvOutstanding->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvOutstanding->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvOutstandingHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvOutstandingHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvOutstandingHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvOutstandingHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvOutstandingHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvOutstandingHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvOutstandingHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvOutstanding->ColumnHeadersDefaultCellStyle = dgvOutstandingHeaderStyle;
			this->dgvOutstanding->ColumnHeadersHeight = 36;
			this->dgvOutstanding->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvOutstandingCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvOutstandingCellStyle->BackColor = System::Drawing::Color::White;
			dgvOutstandingCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvOutstandingCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvOutstandingCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvOutstandingCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvOutstandingCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvOutstandingCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvOutstanding->DefaultCellStyle = dgvOutstandingCellStyle;
			this->dgvOutstanding->EnableHeadersVisualStyles = false;
			this->dgvOutstanding->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvOutstanding->RowTemplate->Height = 30;
			this->dgvOutstanding->ReadOnly = true;
			this->dgvOutstanding->RowHeadersVisible = false;
			this->dgvOutstanding->Size = System::Drawing::Size(820, 320);
			this->dgvOutstanding->TabIndex = 0;
			this->btnRefresh->Location = System::Drawing::Point(15, 380);
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->BackColor = System::Drawing::Color::White;
			this->btnRefresh->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnRefresh->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnRefresh->FlatAppearance->BorderSize = 1;
			this->btnRefresh->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnRefresh->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnRefresh->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnRefresh->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnRefresh->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnRefresh->UseVisualStyleBackColor = false;
			this->btnRefresh->Size = System::Drawing::Size(110, 32);
			this->btnRefresh->TabIndex = 1;
			this->btnRefresh->Text = L"Re&fresh";
			this->btnRefresh->Click += gcnew System::EventHandler(this, &frmFees::btnRefresh_Click);
			this->btnExportCsv->Location = System::Drawing::Point(135, 380);
			this->btnExportCsv->Name = L"btnExportCsv";
			this->btnExportCsv->BackColor = System::Drawing::Color::White;
			this->btnExportCsv->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnExportCsv->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnExportCsv->FlatAppearance->BorderSize = 1;
			this->btnExportCsv->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnExportCsv->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnExportCsv->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnExportCsv->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnExportCsv->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnExportCsv->UseVisualStyleBackColor = false;
			this->btnExportCsv->Size = System::Drawing::Size(140, 32);
			this->btnExportCsv->TabIndex = 2;
			this->btnExportCsv->Text = L"&Export CSV";
			this->btnExportCsv->Click += gcnew System::EventHandler(this, &frmFees::btnExportCsv_Click);
			//
			// tabEdit (change or remove a student's fee items and payments)
			//
			this->tabEdit->Controls->Add(this->lblEditFind);
			this->tabEdit->Controls->Add(this->txtEditStudent);
			this->tabEdit->Controls->Add(this->btnEditFind);
			this->tabEdit->Controls->Add(this->lblEditName);
			this->tabEdit->Controls->Add(this->lblEditFees);
			this->tabEdit->Controls->Add(this->dgvEditFees);
			this->tabEdit->Controls->Add(this->lblEditDescription);
			this->tabEdit->Controls->Add(this->txtEditDescription);
			this->tabEdit->Controls->Add(this->lblEditAmount);
			this->tabEdit->Controls->Add(this->nudEditAmount);
			this->tabEdit->Controls->Add(this->btnUpdateFee);
			this->tabEdit->Controls->Add(this->btnDeleteFee);
			this->tabEdit->Controls->Add(this->lblEditPayments);
			this->tabEdit->Controls->Add(this->dgvEditPayments);
			this->tabEdit->Controls->Add(this->btnDeletePayment);
			this->tabEdit->Name = L"tabEdit";
			this->tabEdit->BackColor = System::Drawing::Color::White;
			this->tabEdit->Text = L"Edit Fees";
			this->lblEditFind->AutoSize = true;
			this->lblEditFind->Location = System::Drawing::Point(15, 18);
			this->lblEditFind->Name = L"lblEditFind";
			this->lblEditFind->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEditFind->Text = L"Student ID";
			this->txtEditStudent->Location = System::Drawing::Point(110, 15);
			this->txtEditStudent->Name = L"txtEditStudent";
			this->txtEditStudent->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtEditStudent->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtEditStudent->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtEditStudent->Size = System::Drawing::Size(180, 24);
			this->txtEditStudent->TabIndex = 0;
			this->btnEditFind->Location = System::Drawing::Point(300, 12);
			this->btnEditFind->Name = L"btnEditFind";
			this->btnEditFind->BackColor = System::Drawing::Color::White;
			this->btnEditFind->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnEditFind->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnEditFind->FlatAppearance->BorderSize = 1;
			this->btnEditFind->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnEditFind->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnEditFind->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnEditFind->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnEditFind->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnEditFind->UseVisualStyleBackColor = false;
			this->btnEditFind->Size = System::Drawing::Size(85, 32);
			this->btnEditFind->TabIndex = 1;
			this->btnEditFind->Text = L"&Find";
			this->btnEditFind->Click += gcnew System::EventHandler(this, &frmFees::btnEditFind_Click);
			this->lblEditName->AutoSize = true;
			this->lblEditName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblEditName->Location = System::Drawing::Point(15, 55);
			this->lblEditName->Name = L"lblEditName";
			this->lblEditName->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEditName->Text = L"(no student selected)";
			this->lblEditFees->AutoSize = true;
			this->lblEditFees->Location = System::Drawing::Point(15, 85);
			this->lblEditFees->Name = L"lblEditFees";
			this->lblEditFees->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEditFees->Text = L"Fee items (click one to edit)";
			this->dgvEditFees->AllowUserToAddRows = false;
			this->dgvEditFees->AllowUserToDeleteRows = false;
			this->dgvEditFees->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvEditFees->Location = System::Drawing::Point(15, 108);
			this->dgvEditFees->MultiSelect = false;
			this->dgvEditFees->Name = L"dgvEditFees";
			this->dgvEditFees->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvEditFeesAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvEditFees->AlternatingRowsDefaultCellStyle = dgvEditFeesAltStyle;
			this->dgvEditFees->BackgroundColor = System::Drawing::Color::White;
			this->dgvEditFees->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvEditFees->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvEditFees->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvEditFeesHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvEditFeesHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvEditFeesHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvEditFeesHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvEditFeesHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvEditFeesHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvEditFeesHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvEditFees->ColumnHeadersDefaultCellStyle = dgvEditFeesHeaderStyle;
			this->dgvEditFees->ColumnHeadersHeight = 36;
			this->dgvEditFees->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvEditFeesCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvEditFeesCellStyle->BackColor = System::Drawing::Color::White;
			dgvEditFeesCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvEditFeesCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvEditFeesCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvEditFeesCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvEditFeesCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvEditFeesCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvEditFees->DefaultCellStyle = dgvEditFeesCellStyle;
			this->dgvEditFees->EnableHeadersVisualStyles = false;
			this->dgvEditFees->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvEditFees->RowTemplate->Height = 30;
			this->dgvEditFees->ReadOnly = true;
			this->dgvEditFees->RowHeadersVisible = false;
			this->dgvEditFees->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvEditFees->Size = System::Drawing::Size(520, 150);
			this->dgvEditFees->TabIndex = 2;
			this->dgvEditFees->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmFees::dgvEditFees_CellClick);
			this->lblEditDescription->AutoSize = true;
			this->lblEditDescription->Location = System::Drawing::Point(555, 108);
			this->lblEditDescription->Name = L"lblEditDescription";
			this->lblEditDescription->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEditDescription->Text = L"Fee item";
			this->txtEditDescription->Location = System::Drawing::Point(555, 131);
			this->txtEditDescription->MaxLength = 100;
			this->txtEditDescription->Name = L"txtEditDescription";
			this->txtEditDescription->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtEditDescription->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtEditDescription->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtEditDescription->Size = System::Drawing::Size(280, 24);
			this->txtEditDescription->TabIndex = 3;
			this->lblEditAmount->AutoSize = true;
			this->lblEditAmount->Location = System::Drawing::Point(555, 165);
			this->lblEditAmount->Name = L"lblEditAmount";
			this->lblEditAmount->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEditAmount->Text = L"Amount (GHS)";
			this->nudEditAmount->Location = System::Drawing::Point(555, 188);
			this->nudEditAmount->DecimalPlaces = 2;
			this->nudEditAmount->Maximum = System::Decimal(1000000);
			this->nudEditAmount->ThousandsSeparator = true;
			this->nudEditAmount->Name = L"nudEditAmount";
			this->nudEditAmount->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudEditAmount->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudEditAmount->Size = System::Drawing::Size(140, 24);
			this->nudEditAmount->TabIndex = 4;
			this->btnUpdateFee->Location = System::Drawing::Point(555, 226);
			this->btnUpdateFee->Name = L"btnUpdateFee";
			this->btnUpdateFee->BackColor = System::Drawing::Color::White;
			this->btnUpdateFee->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnUpdateFee->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnUpdateFee->FlatAppearance->BorderSize = 1;
			this->btnUpdateFee->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnUpdateFee->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnUpdateFee->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnUpdateFee->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnUpdateFee->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnUpdateFee->UseVisualStyleBackColor = false;
			this->btnUpdateFee->Size = System::Drawing::Size(135, 32);
			this->btnUpdateFee->TabIndex = 5;
			this->btnUpdateFee->Text = L"&Update Fee";
			this->btnUpdateFee->Click += gcnew System::EventHandler(this, &frmFees::btnUpdateFee_Click);
			this->btnDeleteFee->Location = System::Drawing::Point(700, 226);
			this->btnDeleteFee->Name = L"btnDeleteFee";
			this->btnDeleteFee->BackColor = System::Drawing::Color::White;
			this->btnDeleteFee->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnDeleteFee->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDeleteFee->FlatAppearance->BorderSize = 1;
			this->btnDeleteFee->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnDeleteFee->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnDeleteFee->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnDeleteFee->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnDeleteFee->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDeleteFee->UseVisualStyleBackColor = false;
			this->btnDeleteFee->Size = System::Drawing::Size(135, 32);
			this->btnDeleteFee->TabIndex = 6;
			this->btnDeleteFee->Text = L"&Delete Fee";
			this->btnDeleteFee->Click += gcnew System::EventHandler(this, &frmFees::btnDeleteFee_Click);
			this->lblEditPayments->AutoSize = true;
			this->lblEditPayments->Location = System::Drawing::Point(15, 272);
			this->lblEditPayments->Name = L"lblEditPayments";
			this->lblEditPayments->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblEditPayments->Text = L"Payments (select one to reverse it)";
			this->dgvEditPayments->AllowUserToAddRows = false;
			this->dgvEditPayments->AllowUserToDeleteRows = false;
			this->dgvEditPayments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvEditPayments->Location = System::Drawing::Point(15, 295);
			this->dgvEditPayments->MultiSelect = false;
			this->dgvEditPayments->Name = L"dgvEditPayments";
			this->dgvEditPayments->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvEditPaymentsAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvEditPayments->AlternatingRowsDefaultCellStyle = dgvEditPaymentsAltStyle;
			this->dgvEditPayments->BackgroundColor = System::Drawing::Color::White;
			this->dgvEditPayments->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvEditPayments->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvEditPayments->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvEditPaymentsHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvEditPaymentsHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvEditPaymentsHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvEditPaymentsHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvEditPaymentsHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvEditPaymentsHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvEditPaymentsHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvEditPayments->ColumnHeadersDefaultCellStyle = dgvEditPaymentsHeaderStyle;
			this->dgvEditPayments->ColumnHeadersHeight = 36;
			this->dgvEditPayments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvEditPaymentsCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvEditPaymentsCellStyle->BackColor = System::Drawing::Color::White;
			dgvEditPaymentsCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvEditPaymentsCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvEditPaymentsCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvEditPaymentsCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvEditPaymentsCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvEditPaymentsCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvEditPayments->DefaultCellStyle = dgvEditPaymentsCellStyle;
			this->dgvEditPayments->EnableHeadersVisualStyles = false;
			this->dgvEditPayments->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvEditPayments->RowTemplate->Height = 30;
			this->dgvEditPayments->ReadOnly = true;
			this->dgvEditPayments->RowHeadersVisible = false;
			this->dgvEditPayments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvEditPayments->Size = System::Drawing::Size(520, 130);
			this->dgvEditPayments->TabIndex = 7;
			this->btnDeletePayment->Location = System::Drawing::Point(555, 295);
			this->btnDeletePayment->Name = L"btnDeletePayment";
			this->btnDeletePayment->BackColor = System::Drawing::Color::White;
			this->btnDeletePayment->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnDeletePayment->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDeletePayment->FlatAppearance->BorderSize = 1;
			this->btnDeletePayment->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnDeletePayment->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnDeletePayment->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnDeletePayment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnDeletePayment->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDeletePayment->UseVisualStyleBackColor = false;
			this->btnDeletePayment->Size = System::Drawing::Size(200, 32);
			this->btnDeletePayment->TabIndex = 8;
			this->btnDeletePayment->Text = L"Delete &Payment";
			this->btnDeletePayment->Click += gcnew System::EventHandler(this, &frmFees::btnDeletePayment_Click);
			//
			// btnClose
			//
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(780, 495);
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
			this->btnClose->Size = System::Drawing::Size(95, 34);
			this->btnClose->TabIndex = 1;
			this->btnClose->Text = L"Close";
			//
			// frmFees
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(890, 545);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->tabFees);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmFees";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Fees & Payments";
			this->tabFees->ResumeLayout(false);
			this->tabCharge->ResumeLayout(false);
			this->tabCharge->PerformLayout();
			this->tabPayment->ResumeLayout(false);
			this->tabPayment->PerformLayout();
			this->tabOutstanding->ResumeLayout(false);
			this->tabOutstanding->PerformLayout();
			this->tabEdit->ResumeLayout(false);
			this->tabEdit->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudAmount))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCharged))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvBalance))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudPayAmount))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOutstanding))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEditFees))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEditPayments))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudEditAmount))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		static DataTable^ Terms()
		{
			return DatabaseManager::Query(
				"SELECT term_id, CONCAT(term_type, ' ', academic_year, IF(is_current, '  (current)', '')) AS label "
				"FROM terms ORDER BY is_current DESC, start_date DESC");
		}

		// Charge Fees tab

		// What has already been charged for this term + programme
		void LoadCharged()
		{
			if (!ready || cboTerm->SelectedIndex == -1 || cboProgramme->SelectedIndex == -1) return;
			dgvCharged->DataSource = DatabaseManager::Query(
				"SELECT f.description AS `Fee item`, COUNT(*) AS Students, SUM(f.amount) AS `Total GHS` "
				"FROM fees f JOIN students s ON s.person_id = f.student_id "
				"WHERE f.term_id = @t AND s.programme_id = @p GROUP BY f.description ORDER BY f.description",
				"@t", cboTerm->SelectedValue, "@p", cboProgramme->SelectedValue);
			dgvCharged->Columns["Total GHS"]->DefaultCellStyle->Format = "N2";
		}

		System::Void ChargeFilter_Changed(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadCharged(); } catch (Exception^ ex) { ShowError(ex); }
		}

		// One INSERT ... SELECT charges every active student of the programme at once
		System::Void btnChargeAll_Click(System::Object^ sender, System::EventArgs^ e)
		{
			String^ item = txtDescription->Text->Trim();
			if (item == "" || nudAmount->Value <= 0) {
				MessageBox::Show("Enter the fee item and an amount above 0.", "Missing data");
				return;
			}
			try {
				int students = Convert::ToInt32(DatabaseManager::Scalar(
					"SELECT COUNT(*) FROM students WHERE programme_id = @p AND status = 'ACTIVE'",
					"@p", cboProgramme->SelectedValue));
				if (students == 0) { MessageBox::Show("This programme has no active students.", "Nobody to charge"); return; }

				int already = Convert::ToInt32(DatabaseManager::Scalar(
					"SELECT COUNT(*) FROM fees f JOIN students s ON s.person_id = f.student_id "
					"WHERE f.term_id = @t AND s.programme_id = @p AND f.description = @d",
					"@t", cboTerm->SelectedValue, "@p", cboProgramme->SelectedValue, "@d", item));
				String^ question = "Add " + item + " of GHS " + nudAmount->Value.ToString("N2") + " for "
					+ students + " student(s)?";
				if (already > 0) question = "WARNING: '" + item + "' was already charged " + already
					+ " time(s) this term.\n\n" + question;
				if (MessageBox::Show(question, "Charge fees", MessageBoxButtons::YesNo, MessageBoxIcon::Question)
					!= System::Windows::Forms::DialogResult::Yes) return;

				DatabaseManager::Execute(
					"INSERT INTO fees (student_id, term_id, description, amount, due_date) "
					"SELECT person_id, @t, @d, @a, @due FROM students WHERE programme_id = @p AND status = 'ACTIVE'",
					"@t", cboTerm->SelectedValue, "@d", item, "@a", nudAmount->Value,
					"@due", dtpDue->Value.Date, "@p", cboProgramme->SelectedValue);
				LoadCharged();
				LoadOutstanding();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// Record Payment tab

		void LoadBalances()
		{
			DataTable^ t = DatabaseManager::Query(
				"SELECT * FROM ("
				"  SELECT t.term_id, CONCAT(t.term_type, ' ', t.academic_year) AS Term, t.start_date, "
				"   COALESCE((SELECT SUM(amount) FROM fees f WHERE f.student_id = @s AND f.term_id = t.term_id), 0) AS Billed, "
				"   COALESCE((SELECT SUM(amount) FROM payments p WHERE p.student_id = @s AND p.term_id = t.term_id), 0) AS Paid "
				"  FROM terms t) x "
				"WHERE Billed > 0 OR Paid > 0 ORDER BY start_date DESC", "@s", foundStudentId);
			// calculated column
			t->Columns->Add("Balance", Decimal::typeid, "Billed - Paid");
			dgvBalance->DataSource = t;
			dgvBalance->Columns["term_id"]->Visible = false;
			dgvBalance->Columns["start_date"]->Visible = false;
			for each (String ^ c in gcnew cli::array<String^>{ "Billed", "Paid", "Balance" })
				dgvBalance->Columns[c]->DefaultCellStyle->Format = "N2";
		}

		// Balance of one term for the found student
		double TermBalance(Object^ termId)
		{
			return DatabaseManager::Dbl(DatabaseManager::Scalar(
				"SELECT COALESCE((SELECT SUM(amount) FROM fees WHERE student_id = @s AND term_id = @t), 0) "
				"     - COALESCE((SELECT SUM(amount) FROM payments WHERE student_id = @s AND term_id = @t), 0)",
				"@s", foundStudentId, "@t", termId));
		}

		System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try {
				DataTable^ dt = DatabaseManager::Query(
					"SELECT s.person_id, CONCAT(p.first_name, ' ', p.last_name, '  (', s.student_id, ', ', pr.code, ')') AS label "
					"FROM students s JOIN people p ON p.person_id = s.person_id "
					"JOIN programmes pr ON pr.programme_id = s.programme_id WHERE s.student_id = @id",
					"@id", txtFindStudent->Text->Trim());
				if (dt->Rows->Count == 0) {
					foundStudentId = 0;
					lblFoundName->Text = "(no student with that ID)";
					dgvBalance->DataSource = nullptr;
					return;
				}
				DataRow^ row = dt->Rows[0];
				foundStudentId = Convert::ToInt32(row["person_id"]);
				lblFoundName->Text = row["label"]->ToString();
				LoadBalances();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnRecordPayment_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (foundStudentId == 0) { MessageBox::Show("Find the student first.", "No student"); return; }
			if (cboMethod->SelectedIndex == -1 || txtReference->Text->Trim() == "") {
				MessageBox::Show("Choose the payment method and enter the reference number.", "Missing data");
				return;
			}
			try {
				double amount = Convert::ToDouble(nudPayAmount->Value);
				double balance = TermBalance(cboPayTerm->SelectedValue);
				if (amount <= 0 || amount > balance + 0.001) {
					MessageBox::Show("The amount must be more than 0 and at most the balance for that term (GHS "
						+ balance.ToString("N2") + ").", "Check the amount", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				DatabaseManager::Execute(
					"INSERT INTO payments (student_id, term_id, amount, payment_date, method, reference, recorded_by) "
					"VALUES (@s, @t, @a, @d, @m, @r, @by)",
					"@s", foundStudentId, "@t", cboPayTerm->SelectedValue, "@a", nudPayAmount->Value,
					"@d", dtpPayDate->Value.Date, "@m", cboMethod->Text, "@r", txtReference->Text->Trim(),
					"@by", admin->PersonId);
				MessageBox::Show("Payment of GHS " + amount.ToString("N2") + " recorded.", "Saved");
				txtReference->Clear();
				nudPayAmount->Value = 0;
				LoadBalances();
				LoadOutstanding();
			}
			catch (Exception^ ex) {
				if (DatabaseManager::IsDuplicateError(ex))
					MessageBox::Show("A payment with this reference number is already recorded.", "Duplicate",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				else ShowError(ex);
			}
		}

		// Outstanding tab

		void LoadOutstanding()
		{
			DataTable^ t = DatabaseManager::Query(
				"SELECT b.student_id AS `Student ID`, CONCAT(p.first_name, ' ', p.last_name) AS Name, "
				"       pr.code AS Programme, b.billed AS Billed, b.paid AS Paid, b.balance AS Balance "
				"FROM v_fee_balance b JOIN people p ON p.person_id = b.person_id "
				"JOIN students s ON s.person_id = b.person_id JOIN programmes pr ON pr.programme_id = s.programme_id "
				"WHERE b.balance > 0 ORDER BY b.balance DESC LIMIT 500");
			dgvOutstanding->DataSource = t;
			for each (String ^ c in gcnew cli::array<String^>{ "Billed", "Paid", "Balance" })
				dgvOutstanding->Columns[c]->DefaultCellStyle->Format = "N2";
			double total = DatabaseManager::Dbl(DatabaseManager::Scalar(
				"SELECT SUM(balance) FROM v_fee_balance WHERE balance > 0"));
			lblOutstandingTotal->Text = "Total outstanding: GHS " + total.ToString("N2");
		}

		System::Void btnRefresh_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadOutstanding(); } catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnExportCsv_Click(System::Object^ sender, System::EventArgs^ e)
		{
			DataTable^ t = dynamic_cast<DataTable^>(dgvOutstanding->DataSource);
			if (t != nullptr && CsvExport::SaveWithDialog(t, "outstanding_fees.csv"))
				MessageBox::Show("Saved.", "Export");
		}

		// ---------- Edit Fees tab ----------

		int editStudentId = 0;
		int selectedFeeId = 0;

		void LoadEditGrids()
		{
			dgvEditFees->DataSource = DatabaseManager::Query(
				"SELECT f.fee_id AS ID, CONCAT(t.term_type, ' ', t.academic_year) AS Term, f.description AS Item, "
				"       f.amount AS Amount, f.due_date AS Due "
				"FROM fees f JOIN terms t ON t.term_id = f.term_id WHERE f.student_id = @s "
				"ORDER BY t.start_date DESC, f.description", "@s", editStudentId);
			dgvEditFees->Columns["ID"]->Visible = false;
			dgvEditFees->Columns["Amount"]->DefaultCellStyle->Format = "N2";
			dgvEditPayments->DataSource = DatabaseManager::Query(
				"SELECT p.payment_id AS ID, p.payment_date AS Date, CONCAT(t.term_type, ' ', t.academic_year) AS Term, "
				"       p.amount AS Amount, p.method AS Method, p.reference AS Reference "
				"FROM payments p JOIN terms t ON t.term_id = p.term_id WHERE p.student_id = @s "
				"ORDER BY p.payment_date DESC", "@s", editStudentId);
			dgvEditPayments->Columns["ID"]->Visible = false;
			dgvEditPayments->Columns["Amount"]->DefaultCellStyle->Format = "N2";
			selectedFeeId = 0;
			txtEditDescription->Clear();
			nudEditAmount->Value = 0;
		}

		System::Void btnEditFind_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try {
				DataTable^ dt = DatabaseManager::Query(
					"SELECT s.person_id, CONCAT(p.first_name, ' ', p.last_name, '  (', s.student_id, ')') AS label "
					"FROM students s JOIN people p ON p.person_id = s.person_id WHERE s.student_id = @id",
					"@id", txtEditStudent->Text->Trim());
				if (dt->Rows->Count == 0) {
					editStudentId = 0;
					lblEditName->Text = "(no student with that ID)";
					dgvEditFees->DataSource = nullptr;
					dgvEditPayments->DataSource = nullptr;
					return;
				}
				DataRow^ row = dt->Rows[0];
				editStudentId = Convert::ToInt32(row["person_id"]);
				lblEditName->Text = row["label"]->ToString();
				LoadEditGrids();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void dgvEditFees_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex < 0) return;
			DataGridViewRow^ row = dgvEditFees->Rows[e->RowIndex];
			selectedFeeId = Convert::ToInt32(row->Cells["ID"]->Value);
			txtEditDescription->Text = row->Cells["Item"]->Value->ToString();
			nudEditAmount->Value = Convert::ToDecimal(row->Cells["Amount"]->Value);
		}

		System::Void btnUpdateFee_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedFeeId == 0) { MessageBox::Show("Click a fee item first.", "Nothing selected"); return; }
			if (txtEditDescription->Text->Trim() == "") { MessageBox::Show("Enter the fee item name.", "Missing data"); return; }
			try {
				DatabaseManager::Execute("UPDATE fees SET description = @d, amount = @a WHERE fee_id = @id",
					"@d", txtEditDescription->Text->Trim(), "@a", nudEditAmount->Value, "@id", selectedFeeId);
				LoadEditGrids();
				LoadOutstanding();
				MessageBox::Show("Fee item updated.", "Updated");
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnDeleteFee_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (selectedFeeId == 0) { MessageBox::Show("Click a fee item first.", "Nothing selected"); return; }
			if (MessageBox::Show("Delete the fee item '" + txtEditDescription->Text + "'?", "Delete fee",
				MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes) return;
			try {
				DatabaseManager::Execute("DELETE FROM fees WHERE fee_id = @id", "@id", selectedFeeId);
				LoadEditGrids();
				LoadOutstanding();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// A payment entered by mistake is removed, which adds the amount back to the balance
		System::Void btnDeletePayment_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (dgvEditPayments->CurrentRow == nullptr) { MessageBox::Show("Select a payment first.", "Nothing selected"); return; }
			DataGridViewRow^ row = dgvEditPayments->CurrentRow;
			if (MessageBox::Show("Reverse payment " + row->Cells["Reference"]->Value->ToString() + " of GHS "
				+ Convert::ToDouble(row->Cells["Amount"]->Value).ToString("N2") + "? The amount goes back onto the balance.",
				"Delete payment", MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes) return;
			try {
				DatabaseManager::Execute("DELETE FROM payments WHERE payment_id = @id", "@id", row->Cells["ID"]->Value);
				LoadEditGrids();
				LoadOutstanding();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	};
}
