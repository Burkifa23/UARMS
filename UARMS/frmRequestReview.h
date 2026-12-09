#pragma once
// Request Grade Review
#include "Student.h"
#include "GradeChangeRequest.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmRequestReview : public System::Windows::Forms::Form
	{
	public:
		frmRequestReview(Student^ student, int scoreId, String^ assessment, double currentScore, double maxScore)
		{
			InitializeComponent();
			this->student = student;
			this->scoreId = scoreId;
			lblAssessment->Text = "Assessment:  " + assessment;
			lblCurrent->Text = "Current score:  " + currentScore.ToString("0.##") + " / " + maxScore.ToString("0.##");
			nudRequested->Maximum = Convert::ToDecimal(maxScore);
			nudRequested->Value = Convert::ToDecimal(currentScore);
			UpdateCount();
		}

	protected:
		~frmRequestReview()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		Student^ student;
		int scoreId;

		System::Windows::Forms::Label^ lblAssessment;
		System::Windows::Forms::Label^ lblCurrent;
		System::Windows::Forms::Label^ lblRequested;
		System::Windows::Forms::NumericUpDown^ nudRequested;
		System::Windows::Forms::Label^ lblReason;
		System::Windows::Forms::TextBox^ txtReason;
		System::Windows::Forms::Label^ lblCharCount;
		System::Windows::Forms::Button^ btnSubmit;
		System::Windows::Forms::Button^ btnCancel;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblAssessment = (gcnew System::Windows::Forms::Label());
			this->lblCurrent = (gcnew System::Windows::Forms::Label());
			this->lblRequested = (gcnew System::Windows::Forms::Label());
			this->nudRequested = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblReason = (gcnew System::Windows::Forms::Label());
			this->txtReason = (gcnew System::Windows::Forms::TextBox());
			this->lblCharCount = (gcnew System::Windows::Forms::Label());
			this->btnSubmit = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudRequested))->BeginInit();
			this->SuspendLayout();
			//
			// read-only details
			//
			this->lblAssessment->AutoSize = true;
			this->lblAssessment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblAssessment->Location = System::Drawing::Point(20, 18);
			this->lblAssessment->Name = L"lblAssessment";
			this->lblAssessment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblAssessment->Text = L"Assessment:";
			this->lblCurrent->AutoSize = true;
			this->lblCurrent->Location = System::Drawing::Point(20, 48);
			this->lblCurrent->Name = L"lblCurrent";
			this->lblCurrent->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCurrent->Text = L"Current score:";
			//
			// requested score
			//
			this->lblRequested->AutoSize = true;
			this->lblRequested->Location = System::Drawing::Point(20, 83);
			this->lblRequested->Name = L"lblRequested";
			this->lblRequested->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblRequested->Text = L"Score you expected:";
			this->nudRequested->DecimalPlaces = 1;
			this->nudRequested->Increment = System::Decimal(0.5);
			this->nudRequested->Location = System::Drawing::Point(190, 80);
			this->nudRequested->Name = L"nudRequested";
			this->nudRequested->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudRequested->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudRequested->Size = System::Drawing::Size(90, 24);
			this->nudRequested->TabIndex = 0;
			//
			// reason
			//
			this->lblReason->AutoSize = true;
			this->lblReason->Location = System::Drawing::Point(20, 118);
			this->lblReason->Name = L"lblReason";
			this->lblReason->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblReason->Text = L"Describe the problem:";
			this->txtReason->Location = System::Drawing::Point(20, 143);
			this->txtReason->MaxLength = 1000;
			this->txtReason->Multiline = true;
			this->txtReason->Name = L"txtReason";
			this->txtReason->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtReason->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtReason->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtReason->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->txtReason->Size = System::Drawing::Size(420, 150);
			this->txtReason->TabIndex = 1;
			this->txtReason->TextChanged += gcnew System::EventHandler(this, &frmRequestReview::txtReason_TextChanged);
			this->lblCharCount->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->lblCharCount->ForeColor = System::Drawing::Color::DimGray;
			this->lblCharCount->Location = System::Drawing::Point(240, 298);
			this->lblCharCount->Name = L"lblCharCount";
			this->lblCharCount->Size = System::Drawing::Size(200, 18);
			this->lblCharCount->Text = L"0 / 1000 (min 20)";
			this->lblCharCount->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			//
			// buttons
			//
			this->btnSubmit->Location = System::Drawing::Point(240, 328);
			this->btnSubmit->Name = L"btnSubmit";
			this->btnSubmit->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnSubmit->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnSubmit->FlatAppearance->BorderSize = 0;
			this->btnSubmit->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnSubmit->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnSubmit->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnSubmit->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnSubmit->ForeColor = System::Drawing::Color::White;
			this->btnSubmit->UseVisualStyleBackColor = false;
			this->btnSubmit->Size = System::Drawing::Size(100, 32);
			this->btnSubmit->TabIndex = 2;
			this->btnSubmit->Text = L"&Submit";
			this->btnSubmit->Click += gcnew System::EventHandler(this, &frmRequestReview::btnSubmit_Click);
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(345, 328);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->BackColor = System::Drawing::Color::White;
			this->btnCancel->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnCancel->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnCancel->FlatAppearance->BorderSize = 1;
			this->btnCancel->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnCancel->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnCancel->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnCancel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnCancel->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnCancel->UseVisualStyleBackColor = false;
			this->btnCancel->Size = System::Drawing::Size(95, 32);
			this->btnCancel->TabIndex = 3;
			this->btnCancel->Text = L"Cancel";
			//
			// frmRequestReview
			//
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(465, 378);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnSubmit);
			this->Controls->Add(this->lblCharCount);
			this->Controls->Add(this->txtReason);
			this->Controls->Add(this->lblReason);
			this->Controls->Add(this->nudRequested);
			this->Controls->Add(this->lblRequested);
			this->Controls->Add(this->lblCurrent);
			this->Controls->Add(this->lblAssessment);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmRequestReview";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Request Grade Review";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudRequested))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void UpdateCount()
		{
			int n = txtReason->Text->Trim()->Length;
			lblCharCount->Text = txtReason->Text->Length + " / 1000 (min " + GradeChangeRequest::MinReasonLength + ")";
			btnSubmit->Enabled = n >= GradeChangeRequest::MinReasonLength;
		}

		System::Void txtReason_TextChanged(System::Object^ sender, System::EventArgs^ e) { UpdateCount(); }

		System::Void btnSubmit_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try {
				String^ problem = GradeChangeRequest::Submit(student->PersonId, scoreId,
					Convert::ToDouble(nudRequested->Value), txtReason->Text);
				if (problem != "") {
					MessageBox::Show(problem, "Cannot submit", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				MessageBox::Show("Your request was sent. You can follow its status in My Grades.", "Submitted");
				this->DialogResult = System::Windows::Forms::DialogResult::OK;
			}
			catch (Exception^ ex) {
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	};
}
