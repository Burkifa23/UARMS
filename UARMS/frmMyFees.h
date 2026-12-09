#pragma once
// My Fees: the logged-in student's charges, payments and balance.
#include "Student.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmMyFees : public System::Windows::Forms::Form
	{
	public:
		frmMyFees(Student^ student)
		{
			InitializeComponent();
			try {
				DataRow^ b = DatabaseManager::Query(
					"SELECT billed, paid, balance FROM v_fee_balance WHERE person_id = @s", "@s", student->PersonId)->Rows[0];
				double balance = Convert::ToDouble(b["balance"]);
				lblBilled->Text = "Billed:  GHS " + Convert::ToDouble(b["billed"]).ToString("N2");
				lblPaid->Text = "Paid:  GHS " + Convert::ToDouble(b["paid"]).ToString("N2");
				lblBalance->Text = balance > 0 ? "Balance:  GHS " + balance.ToString("N2") : "Fully paid";
				lblBalance->ForeColor = balance > 0 ? Color::Firebrick : Color::DarkGreen;

				dgvFees->DataSource = DatabaseManager::Query(
					"SELECT CONCAT(t.term_type, ' ', t.academic_year) AS Term, f.description AS Item, "
					"       f.amount AS `Amount GHS`, f.due_date AS Due "
					"FROM fees f JOIN terms t ON t.term_id = f.term_id WHERE f.student_id = @s "
					"ORDER BY t.start_date DESC", "@s", student->PersonId);
				dgvPayments->DataSource = DatabaseManager::Query(
					"SELECT payment_date AS Date, amount AS `Amount GHS`, method AS Method, reference AS Reference "
					"FROM payments WHERE student_id = @s ORDER BY payment_date DESC", "@s", student->PersonId);
				dgvFees->Columns["Amount GHS"]->DefaultCellStyle->Format = "N2";
				dgvPayments->Columns["Amount GHS"]->DefaultCellStyle->Format = "N2";
			}
			catch (Exception^ ex) {
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

	protected:
		~frmMyFees()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::Label^ lblBilled;
		System::Windows::Forms::Label^ lblPaid;
		System::Windows::Forms::Label^ lblBalance;
		System::Windows::Forms::Label^ lblFees;
		System::Windows::Forms::DataGridView^ dgvFees;
		System::Windows::Forms::Label^ lblPayments;
		System::Windows::Forms::DataGridView^ dgvPayments;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvFeesHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvFeesCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvFeesAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvPaymentsHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvPaymentsCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvPaymentsAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblBilled = (gcnew System::Windows::Forms::Label());
			this->lblPaid = (gcnew System::Windows::Forms::Label());
			this->lblBalance = (gcnew System::Windows::Forms::Label());
			this->lblFees = (gcnew System::Windows::Forms::Label());
			this->dgvFees = (gcnew System::Windows::Forms::DataGridView());
			this->lblPayments = (gcnew System::Windows::Forms::Label());
			this->dgvPayments = (gcnew System::Windows::Forms::DataGridView());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->BeginInit();
			this->SuspendLayout();
			//
			// three summary labels (bold 13)
			//
			this->lblBilled->AutoSize = true;
			this->lblBilled->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold));
			this->lblBilled->Location = System::Drawing::Point(25, 20);
			this->lblBilled->Name = L"lblBilled";
			this->lblBilled->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblBilled->Text = L"Billed:";
			this->lblPaid->AutoSize = true;
			this->lblPaid->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold));
			this->lblPaid->Location = System::Drawing::Point(290, 20);
			this->lblPaid->Name = L"lblPaid";
			this->lblPaid->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPaid->Text = L"Paid:";
			this->lblBalance->AutoSize = true;
			this->lblBalance->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold));
			this->lblBalance->Location = System::Drawing::Point(540, 20);
			this->lblBalance->Name = L"lblBalance";
			this->lblBalance->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblBalance->Text = L"Balance:";
			//
			// fees grid
			//
			this->lblFees->AutoSize = true;
			this->lblFees->Location = System::Drawing::Point(25, 65);
			this->lblFees->Name = L"lblFees";
			this->lblFees->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFees->Text = L"Fee items";
			this->dgvFees->AllowUserToAddRows = false;
			this->dgvFees->AllowUserToDeleteRows = false;
			this->dgvFees->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvFees->Location = System::Drawing::Point(25, 90);
			this->dgvFees->Name = L"dgvFees";
			this->dgvFees->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvFeesAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvFees->AlternatingRowsDefaultCellStyle = dgvFeesAltStyle;
			this->dgvFees->BackgroundColor = System::Drawing::Color::White;
			this->dgvFees->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvFees->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvFees->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvFeesHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvFeesHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvFeesHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvFeesHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvFeesHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvFeesHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvFeesHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvFees->ColumnHeadersDefaultCellStyle = dgvFeesHeaderStyle;
			this->dgvFees->ColumnHeadersHeight = 36;
			this->dgvFees->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvFeesCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvFeesCellStyle->BackColor = System::Drawing::Color::White;
			dgvFeesCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvFeesCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvFeesCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvFeesCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvFeesCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvFeesCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvFees->DefaultCellStyle = dgvFeesCellStyle;
			this->dgvFees->EnableHeadersVisualStyles = false;
			this->dgvFees->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvFees->RowTemplate->Height = 30;
			this->dgvFees->ReadOnly = true;
			this->dgvFees->RowHeadersVisible = false;
			this->dgvFees->Size = System::Drawing::Size(760, 170);
			this->dgvFees->TabIndex = 0;
			//
			// payments grid
			//
			this->lblPayments->AutoSize = true;
			this->lblPayments->Location = System::Drawing::Point(25, 275);
			this->lblPayments->Name = L"lblPayments";
			this->lblPayments->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPayments->Text = L"Payments";
			this->dgvPayments->AllowUserToAddRows = false;
			this->dgvPayments->AllowUserToDeleteRows = false;
			this->dgvPayments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvPayments->Location = System::Drawing::Point(25, 300);
			this->dgvPayments->Name = L"dgvPayments";
			this->dgvPayments->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvPaymentsAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvPayments->AlternatingRowsDefaultCellStyle = dgvPaymentsAltStyle;
			this->dgvPayments->BackgroundColor = System::Drawing::Color::White;
			this->dgvPayments->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvPayments->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvPayments->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvPaymentsHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvPaymentsHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvPaymentsHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvPaymentsHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvPaymentsHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvPaymentsHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvPaymentsHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvPayments->ColumnHeadersDefaultCellStyle = dgvPaymentsHeaderStyle;
			this->dgvPayments->ColumnHeadersHeight = 36;
			this->dgvPayments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvPaymentsCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvPaymentsCellStyle->BackColor = System::Drawing::Color::White;
			dgvPaymentsCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvPaymentsCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvPaymentsCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvPaymentsCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvPaymentsCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvPaymentsCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvPayments->DefaultCellStyle = dgvPaymentsCellStyle;
			this->dgvPayments->EnableHeadersVisualStyles = false;
			this->dgvPayments->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvPayments->RowTemplate->Height = 30;
			this->dgvPayments->ReadOnly = true;
			this->dgvPayments->RowHeadersVisible = false;
			this->dgvPayments->Size = System::Drawing::Size(760, 150);
			this->dgvPayments->TabIndex = 1;
			//
			// btnClose
			//
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(690, 465);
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
			this->btnClose->TabIndex = 2;
			this->btnClose->Text = L"Close";
			//
			// frmMyFees
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(810, 515);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvPayments);
			this->Controls->Add(this->lblPayments);
			this->Controls->Add(this->dgvFees);
			this->Controls->Add(this->lblFees);
			this->Controls->Add(this->lblBalance);
			this->Controls->Add(this->lblPaid);
			this->Controls->Add(this->lblBilled);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmMyFees";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"My Fees";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion
	};
}
