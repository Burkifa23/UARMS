#pragma once
// At-Risk Report for the Counselor: tick the checks, set the thresholds
#include "Staff.h"
#include "frmTranscript.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmAtRisk : public System::Windows::Forms::Form
	{
	public:
		frmAtRisk(Counselor^ counselor)
		{
			InitializeComponent();
			this->counselor = counselor;
			try {
				cboTerm->DataSource = DatabaseManager::Query(
					"SELECT term_id, CONCAT(term_type, ' ', academic_year, IF(is_current, '  (current)', '')) AS label "
					"FROM terms ORDER BY is_current DESC, start_date DESC");
				cboTerm->DisplayMember = "label";
				cboTerm->ValueMember = "term_id";
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmAtRisk()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		Counselor^ counselor;

		System::Windows::Forms::GroupBox^ grpCriteria;
		System::Windows::Forms::Label^ lblTerm;
		System::Windows::Forms::ComboBox^ cboTerm;
		System::Windows::Forms::CheckBox^ chkScore;
		System::Windows::Forms::NumericUpDown^ nudScore;
		System::Windows::Forms::CheckBox^ chkCgpa;
		System::Windows::Forms::NumericUpDown^ nudCgpa;
		System::Windows::Forms::CheckBox^ chkAttendance;
		System::Windows::Forms::NumericUpDown^ nudAttendance;
		System::Windows::Forms::Button^ btnGenerate;
		System::Windows::Forms::DataGridView^ dgvAtRisk;
		System::Windows::Forms::Label^ lblCount;
		System::Windows::Forms::Button^ btnViewRecord;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvAtRiskHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvAtRiskCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvAtRiskAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->grpCriteria = (gcnew System::Windows::Forms::GroupBox());
			this->lblTerm = (gcnew System::Windows::Forms::Label());
			this->cboTerm = (gcnew System::Windows::Forms::ComboBox());
			this->chkScore = (gcnew System::Windows::Forms::CheckBox());
			this->nudScore = (gcnew System::Windows::Forms::NumericUpDown());
			this->chkCgpa = (gcnew System::Windows::Forms::CheckBox());
			this->nudCgpa = (gcnew System::Windows::Forms::NumericUpDown());
			this->chkAttendance = (gcnew System::Windows::Forms::CheckBox());
			this->nudAttendance = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnGenerate = (gcnew System::Windows::Forms::Button());
			this->dgvAtRisk = (gcnew System::Windows::Forms::DataGridView());
			this->lblCount = (gcnew System::Windows::Forms::Label());
			this->btnViewRecord = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->grpCriteria->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudScore))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCgpa))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudAttendance))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAtRisk))->BeginInit();
			this->SuspendLayout();
			//
			// grpCriteria
			//
			this->grpCriteria->Controls->Add(this->lblTerm);
			this->grpCriteria->Controls->Add(this->cboTerm);
			this->grpCriteria->Controls->Add(this->chkScore);
			this->grpCriteria->Controls->Add(this->nudScore);
			this->grpCriteria->Controls->Add(this->chkCgpa);
			this->grpCriteria->Controls->Add(this->nudCgpa);
			this->grpCriteria->Controls->Add(this->chkAttendance);
			this->grpCriteria->Controls->Add(this->nudAttendance);
			this->grpCriteria->Controls->Add(this->btnGenerate);
			this->grpCriteria->Location = System::Drawing::Point(20, 10);
			this->grpCriteria->Name = L"grpCriteria";
			this->grpCriteria->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->grpCriteria->Size = System::Drawing::Size(870, 105);
			this->grpCriteria->TabIndex = 0;
			this->grpCriteria->TabStop = false;
			this->grpCriteria->Text = L"Flag students when...";
			this->lblTerm->AutoSize = true;
			this->lblTerm->Location = System::Drawing::Point(15, 30);
			this->lblTerm->Name = L"lblTerm";
			this->lblTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblTerm->Text = L"Term:";
			this->cboTerm->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboTerm->Location = System::Drawing::Point(70, 27);
			this->cboTerm->Name = L"cboTerm";
			this->cboTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboTerm->Size = System::Drawing::Size(240, 26);
			this->cboTerm->TabIndex = 0;
			this->chkScore->AutoSize = true;
			this->chkScore->Checked = true;
			this->chkScore->Location = System::Drawing::Point(15, 67);
			this->chkScore->Name = L"chkScore";
			this->chkScore->TabIndex = 1;
			this->chkScore->Text = L"an assessment below %";
			this->nudScore->Location = System::Drawing::Point(205, 65);
			this->nudScore->Name = L"nudScore";
			this->nudScore->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudScore->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudScore->Size = System::Drawing::Size(60, 24);
			this->nudScore->TabIndex = 2;
			this->nudScore->Value = System::Decimal(50);
			this->chkCgpa->AutoSize = true;
			this->chkCgpa->Checked = true;
			this->chkCgpa->Location = System::Drawing::Point(300, 67);
			this->chkCgpa->Name = L"chkCgpa";
			this->chkCgpa->TabIndex = 3;
			this->chkCgpa->Text = L"CGPA below";
			this->nudCgpa->DecimalPlaces = 2;
			this->nudCgpa->Increment = System::Decimal(0.1);
			this->nudCgpa->Location = System::Drawing::Point(415, 65);
			this->nudCgpa->Maximum = System::Decimal(4);
			this->nudCgpa->Name = L"nudCgpa";
			this->nudCgpa->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudCgpa->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudCgpa->Size = System::Drawing::Size(65, 24);
			this->nudCgpa->TabIndex = 4;
			this->nudCgpa->Value = System::Decimal(2);
			this->chkAttendance->AutoSize = true;
			this->chkAttendance->Checked = true;
			this->chkAttendance->Location = System::Drawing::Point(510, 67);
			this->chkAttendance->Name = L"chkAttendance";
			this->chkAttendance->TabIndex = 5;
			this->chkAttendance->Text = L"attendance below %";
			this->nudAttendance->Location = System::Drawing::Point(680, 65);
			this->nudAttendance->Name = L"nudAttendance";
			this->nudAttendance->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudAttendance->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudAttendance->Size = System::Drawing::Size(60, 24);
			this->nudAttendance->TabIndex = 6;
			this->nudAttendance->Value = System::Decimal(75);
			this->btnGenerate->Location = System::Drawing::Point(680, 20);
			this->btnGenerate->Name = L"btnGenerate";
			this->btnGenerate->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnGenerate->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnGenerate->FlatAppearance->BorderSize = 0;
			this->btnGenerate->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnGenerate->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnGenerate->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnGenerate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnGenerate->ForeColor = System::Drawing::Color::White;
			this->btnGenerate->UseVisualStyleBackColor = false;
			this->btnGenerate->Size = System::Drawing::Size(170, 34);
			this->btnGenerate->TabIndex = 7;
			this->btnGenerate->Text = L"&Generate Report";
			this->btnGenerate->Click += gcnew System::EventHandler(this, &frmAtRisk::btnGenerate_Click);
			//
			// dgvAtRisk
			//
			this->dgvAtRisk->AllowUserToAddRows = false;
			this->dgvAtRisk->AllowUserToDeleteRows = false;
			this->dgvAtRisk->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvAtRisk->Location = System::Drawing::Point(20, 130);
			this->dgvAtRisk->MultiSelect = false;
			this->dgvAtRisk->Name = L"dgvAtRisk";
			this->dgvAtRisk->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvAtRiskAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvAtRisk->AlternatingRowsDefaultCellStyle = dgvAtRiskAltStyle;
			this->dgvAtRisk->BackgroundColor = System::Drawing::Color::White;
			this->dgvAtRisk->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvAtRisk->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvAtRisk->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvAtRiskHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvAtRiskHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvAtRiskHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvAtRiskHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAtRiskHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvAtRiskHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAtRiskHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvAtRisk->ColumnHeadersDefaultCellStyle = dgvAtRiskHeaderStyle;
			this->dgvAtRisk->ColumnHeadersHeight = 36;
			this->dgvAtRisk->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvAtRiskCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvAtRiskCellStyle->BackColor = System::Drawing::Color::White;
			dgvAtRiskCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvAtRiskCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAtRiskCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvAtRiskCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvAtRiskCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAtRiskCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvAtRisk->DefaultCellStyle = dgvAtRiskCellStyle;
			this->dgvAtRisk->EnableHeadersVisualStyles = false;
			this->dgvAtRisk->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvAtRisk->RowTemplate->Height = 30;
			this->dgvAtRisk->ReadOnly = true;
			this->dgvAtRisk->RowHeadersVisible = false;
			this->dgvAtRisk->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvAtRisk->Size = System::Drawing::Size(870, 290);
			this->dgvAtRisk->TabIndex = 1;
			this->dgvAtRisk->CellDoubleClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAtRisk::dgvAtRisk_CellDoubleClick);
			//
			// bottom strip
			//
			this->lblCount->AutoSize = true;
			this->lblCount->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblCount->Location = System::Drawing::Point(20, 440);
			this->lblCount->Name = L"lblCount";
			this->lblCount->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCount->Text = L"";
			this->btnViewRecord->Location = System::Drawing::Point(640, 433);
			this->btnViewRecord->Name = L"btnViewRecord";
			this->btnViewRecord->BackColor = System::Drawing::Color::White;
			this->btnViewRecord->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnViewRecord->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnViewRecord->FlatAppearance->BorderSize = 1;
			this->btnViewRecord->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnViewRecord->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnViewRecord->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnViewRecord->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnViewRecord->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnViewRecord->UseVisualStyleBackColor = false;
			this->btnViewRecord->Size = System::Drawing::Size(145, 34);
			this->btnViewRecord->TabIndex = 2;
			this->btnViewRecord->Text = L"&View Record";
			this->btnViewRecord->Click += gcnew System::EventHandler(this, &frmAtRisk::btnViewRecord_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(795, 433);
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
			this->btnClose->TabIndex = 3;
			this->btnClose->Text = L"Close";
			//
			// frmAtRisk
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(910, 485);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnViewRecord);
			this->Controls->Add(this->lblCount);
			this->Controls->Add(this->dgvAtRisk);
			this->Controls->Add(this->grpCriteria);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmAtRisk";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"At-Risk Report";
			this->grpCriteria->ResumeLayout(false);
			this->grpCriteria->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudScore))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCgpa))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudAttendance))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAtRisk))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// Unticked check = threshold -1 = skipped
		static double Threshold(CheckBox^ chk, NumericUpDown^ nud)
		{
			return chk->Checked ? Convert::ToDouble(nud->Value) : -1.0;
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		System::Void btnGenerate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (cboTerm->SelectedIndex == -1) return;
			try {
				DataTable^ report = counselor->GenerateAtRiskReport(Convert::ToInt32(cboTerm->SelectedValue),
					Threshold(chkScore, nudScore), Threshold(chkCgpa, nudCgpa), Threshold(chkAttendance, nudAttendance));
				dgvAtRisk->DataSource = report;
				dgvAtRisk->Columns["PersonId"]->Visible = false;
				// widest column
				dgvAtRisk->Columns["Reasons"]->FillWeight = 250;
				lblCount->Text = report->Rows->Count + " student(s) flagged";
				lblCount->ForeColor = report->Rows->Count > 0 ? Color::Firebrick : Color::DarkGreen;
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		void OpenRecord()
		{
			if (dgvAtRisk->CurrentRow == nullptr) { MessageBox::Show("Select a student first.", "Nothing selected"); return; }
			frmTranscript record(counselor, Convert::ToInt32(dgvAtRisk->CurrentRow->Cells["PersonId"]->Value));
			record.ShowDialog(this);
		}

		System::Void btnViewRecord_Click(System::Object^ sender, System::EventArgs^ e) { OpenRecord(); }

		System::Void dgvAtRisk_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex >= 0) OpenRecord();
		}
	};
}
