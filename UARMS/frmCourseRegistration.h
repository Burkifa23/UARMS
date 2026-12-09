#pragma once
// Course Registration: the student registers for / drops offerings
#include "Student.h"
#include "AcademicTerm.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmCourseRegistration : public System::Windows::Forms::Form
	{
	public:
		frmCourseRegistration(Student^ student)
		{
			InitializeComponent();
			this->student = student;
			try {
				term = AcademicTerm::GetCurrent();
				if (term == nullptr) {
					lblTerm->Text = "No current term has been set by the Registry.";
					btnRegister->Enabled = false;
					btnDrop->Enabled = false;
					return;
				}
				lblTerm->Text = "Course Registration - " + term->GetLabel();
				bool open = term->IsRegistrationOpen();
				lblRegWindow->Text = open
					? "Registration open until " + term->RegistrationClose.ToString("dd MMM yyyy")
					: "Registration is closed (" + term->RegistrationOpen.ToString("dd MMM") + " - "
					  + term->RegistrationClose.ToString("dd MMM yyyy") + ")";
				lblRegWindow->ForeColor = open ? Color::DarkGreen : Color::Firebrick;
				btnRegister->Enabled = open;
				btnDrop->Enabled = open;
				LoadLists();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmCourseRegistration()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		Student^ student;
		AcademicTerm^ term;

		System::Windows::Forms::Label^ lblTerm;
		System::Windows::Forms::Label^ lblRegWindow;
		System::Windows::Forms::Label^ lblAvailable;
		System::Windows::Forms::DataGridView^ dgvAvailable;
		System::Windows::Forms::Button^ btnRegister;
		System::Windows::Forms::Label^ lblRegistered;
		System::Windows::Forms::DataGridView^ dgvRegistered;
		System::Windows::Forms::Label^ lblTotalCredits;
		System::Windows::Forms::Button^ btnDrop;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvAvailableHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvAvailableCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvAvailableAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvRegisteredHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvRegisteredCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvRegisteredAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblTerm = (gcnew System::Windows::Forms::Label());
			this->lblRegWindow = (gcnew System::Windows::Forms::Label());
			this->lblAvailable = (gcnew System::Windows::Forms::Label());
			this->dgvAvailable = (gcnew System::Windows::Forms::DataGridView());
			this->btnRegister = (gcnew System::Windows::Forms::Button());
			this->lblRegistered = (gcnew System::Windows::Forms::Label());
			this->dgvRegistered = (gcnew System::Windows::Forms::DataGridView());
			this->lblTotalCredits = (gcnew System::Windows::Forms::Label());
			this->btnDrop = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAvailable))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRegistered))->BeginInit();
			this->SuspendLayout();
			//
			// lblTerm / lblRegWindow
			//
			this->lblTerm->AutoSize = true;
			this->lblTerm->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13, System::Drawing::FontStyle::Bold));
			this->lblTerm->Location = System::Drawing::Point(25, 15);
			this->lblTerm->Name = L"lblTerm";
			this->lblTerm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblTerm->Text = L"Course Registration";
			this->lblRegWindow->AutoSize = true;
			this->lblRegWindow->Location = System::Drawing::Point(27, 48);
			this->lblRegWindow->Name = L"lblRegWindow";
			this->lblRegWindow->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblRegWindow->Text = L"Registration window";
			//
			// available offerings
			//
			this->lblAvailable->AutoSize = true;
			this->lblAvailable->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblAvailable->Location = System::Drawing::Point(25, 85);
			this->lblAvailable->Name = L"lblAvailable";
			this->lblAvailable->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblAvailable->Text = L"Available courses";
			this->dgvAvailable->AllowUserToAddRows = false;
			this->dgvAvailable->AllowUserToDeleteRows = false;
			this->dgvAvailable->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvAvailable->Location = System::Drawing::Point(25, 110);
			this->dgvAvailable->MultiSelect = false;
			this->dgvAvailable->Name = L"dgvAvailable";
			this->dgvAvailable->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvAvailableAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvAvailable->AlternatingRowsDefaultCellStyle = dgvAvailableAltStyle;
			this->dgvAvailable->BackgroundColor = System::Drawing::Color::White;
			this->dgvAvailable->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvAvailable->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvAvailable->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvAvailableHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvAvailableHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvAvailableHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvAvailableHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAvailableHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvAvailableHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAvailableHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvAvailable->ColumnHeadersDefaultCellStyle = dgvAvailableHeaderStyle;
			this->dgvAvailable->ColumnHeadersHeight = 36;
			this->dgvAvailable->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvAvailableCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvAvailableCellStyle->BackColor = System::Drawing::Color::White;
			dgvAvailableCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvAvailableCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAvailableCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvAvailableCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvAvailableCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAvailableCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvAvailable->DefaultCellStyle = dgvAvailableCellStyle;
			this->dgvAvailable->EnableHeadersVisualStyles = false;
			this->dgvAvailable->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvAvailable->RowTemplate->Height = 30;
			this->dgvAvailable->ReadOnly = true;
			this->dgvAvailable->RowHeadersVisible = false;
			this->dgvAvailable->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvAvailable->Size = System::Drawing::Size(800, 200);
			this->dgvAvailable->TabIndex = 0;
			this->btnRegister->Location = System::Drawing::Point(25, 318);
			this->btnRegister->Name = L"btnRegister";
			this->btnRegister->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnRegister->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnRegister->FlatAppearance->BorderSize = 0;
			this->btnRegister->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnRegister->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnRegister->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnRegister->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnRegister->ForeColor = System::Drawing::Color::White;
			this->btnRegister->UseVisualStyleBackColor = false;
			this->btnRegister->Size = System::Drawing::Size(150, 34);
			this->btnRegister->TabIndex = 1;
			this->btnRegister->Text = L"&Register";
			this->btnRegister->Click += gcnew System::EventHandler(this, &frmCourseRegistration::btnRegister_Click);
			//
			// my registrations
			//
			this->lblRegistered->AutoSize = true;
			this->lblRegistered->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblRegistered->Location = System::Drawing::Point(25, 370);
			this->lblRegistered->Name = L"lblRegistered";
			this->lblRegistered->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblRegistered->Text = L"My registered courses";
			this->dgvRegistered->AllowUserToAddRows = false;
			this->dgvRegistered->AllowUserToDeleteRows = false;
			this->dgvRegistered->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvRegistered->Location = System::Drawing::Point(25, 395);
			this->dgvRegistered->MultiSelect = false;
			this->dgvRegistered->Name = L"dgvRegistered";
			this->dgvRegistered->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvRegisteredAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvRegistered->AlternatingRowsDefaultCellStyle = dgvRegisteredAltStyle;
			this->dgvRegistered->BackgroundColor = System::Drawing::Color::White;
			this->dgvRegistered->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvRegistered->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvRegistered->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvRegisteredHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvRegisteredHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvRegisteredHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvRegisteredHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvRegisteredHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvRegisteredHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvRegisteredHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvRegistered->ColumnHeadersDefaultCellStyle = dgvRegisteredHeaderStyle;
			this->dgvRegistered->ColumnHeadersHeight = 36;
			this->dgvRegistered->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvRegisteredCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvRegisteredCellStyle->BackColor = System::Drawing::Color::White;
			dgvRegisteredCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvRegisteredCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvRegisteredCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvRegisteredCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvRegisteredCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvRegisteredCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvRegistered->DefaultCellStyle = dgvRegisteredCellStyle;
			this->dgvRegistered->EnableHeadersVisualStyles = false;
			this->dgvRegistered->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvRegistered->RowTemplate->Height = 30;
			this->dgvRegistered->ReadOnly = true;
			this->dgvRegistered->RowHeadersVisible = false;
			this->dgvRegistered->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvRegistered->Size = System::Drawing::Size(800, 160);
			this->dgvRegistered->TabIndex = 2;
			this->lblTotalCredits->AutoSize = true;
			this->lblTotalCredits->Location = System::Drawing::Point(25, 570);
			this->lblTotalCredits->Name = L"lblTotalCredits";
			this->lblTotalCredits->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblTotalCredits->Text = L"Total credits: 0.0";
			this->btnDrop->Location = System::Drawing::Point(570, 563);
			this->btnDrop->Name = L"btnDrop";
			this->btnDrop->BackColor = System::Drawing::Color::White;
			this->btnDrop->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnDrop->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDrop->FlatAppearance->BorderSize = 1;
			this->btnDrop->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnDrop->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnDrop->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnDrop->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnDrop->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDrop->UseVisualStyleBackColor = false;
			this->btnDrop->Size = System::Drawing::Size(150, 34);
			this->btnDrop->TabIndex = 3;
			this->btnDrop->Text = L"&Drop Course";
			this->btnDrop->Click += gcnew System::EventHandler(this, &frmCourseRegistration::btnDrop_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(730, 563);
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
			this->btnClose->TabIndex = 4;
			this->btnClose->Text = L"Close";
			//
			// frmCourseRegistration
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(850, 615);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnDrop);
			this->Controls->Add(this->lblTotalCredits);
			this->Controls->Add(this->dgvRegistered);
			this->Controls->Add(this->lblRegistered);
			this->Controls->Add(this->btnRegister);
			this->Controls->Add(this->dgvAvailable);
			this->Controls->Add(this->lblAvailable);
			this->Controls->Add(this->lblRegWindow);
			this->Controls->Add(this->lblTerm);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmCourseRegistration";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Course Registration";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAvailable))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRegistered))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadLists()
		{
			dgvAvailable->DataSource = student->GetAvailableOfferings(term->TermId);
			dgvAvailable->Columns["ID"]->Visible = false;
			// full offerings in grey
			for each (DataGridViewRow ^ row in dgvAvailable->Rows)
				if (Convert::ToInt32(row->Cells["Seats left"]->Value) <= 0)
					row->DefaultCellStyle->ForeColor = Color::Gray;

			DataTable^ mine = student->GetRegistrations(term->TermId);
			dgvRegistered->DataSource = mine;
			dgvRegistered->Columns["ID"]->Visible = false;

			double total = 0;
			for each (DataRow ^ r in mine->Rows) total += Convert::ToDouble(r["Credits"]);
			lblTotalCredits->Text = "Total credits: " + total.ToString("0.0")
				+ " (max " + Student::MaxCreditsPerTerm.ToString("0.0") + ")";
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		System::Void btnRegister_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (dgvAvailable->CurrentRow == nullptr) {
				MessageBox::Show("Select a course in the top list first.", "Nothing selected");
				return;
			}
			try {
				int offeringId = Convert::ToInt32(dgvAvailable->CurrentRow->Cells["ID"]->Value);
				String^ reason = student->CanRegister(offeringId);
				if (reason != "") {
					MessageBox::Show(reason, "Cannot register", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				student->RegisterCourse(offeringId);
				LoadLists();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnDrop_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (dgvRegistered->CurrentRow == nullptr) {
				MessageBox::Show("Select one of your courses in the bottom list first.", "Nothing selected");
				return;
			}
			String^ code = dgvRegistered->CurrentRow->Cells["Code"]->Value->ToString();
			if (MessageBox::Show("Drop " + code + "?", "Confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Question)
				!= System::Windows::Forms::DialogResult::Yes) return;
			try {
				student->DropCourse(Convert::ToInt32(dgvRegistered->CurrentRow->Cells["ID"]->Value));
				LoadLists();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}
	};
}
