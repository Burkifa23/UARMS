#pragma once
// Change Password. Opened from Account > Change Password, and
#include "UserAccount.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Text::RegularExpressions;

	public ref class frmChangePassword : public System::Windows::Forms::Form
	{
	public:
		frmChangePassword(UserAccount^ account, bool forced)
		{
			InitializeComponent();
			this->account = account;
			if (forced) {
				lblIntro->Text = "You are using a temporary password. Choose your own password to continue.";
				btnCancel->Text = "Log out";
			}
		}

	protected:
		~frmChangePassword()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		UserAccount^ account;

		System::Windows::Forms::Label^ lblIntro;
		System::Windows::Forms::Label^ lblCurrent;
		System::Windows::Forms::TextBox^ txtCurrent;
		System::Windows::Forms::Label^ lblNew;
		System::Windows::Forms::TextBox^ txtNew;
		System::Windows::Forms::Label^ lblConfirm;
		System::Windows::Forms::TextBox^ txtConfirm;
		System::Windows::Forms::Label^ lblRules;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnCancel;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblIntro = (gcnew System::Windows::Forms::Label());
			this->lblCurrent = (gcnew System::Windows::Forms::Label());
			this->txtCurrent = (gcnew System::Windows::Forms::TextBox());
			this->lblNew = (gcnew System::Windows::Forms::Label());
			this->txtNew = (gcnew System::Windows::Forms::TextBox());
			this->lblConfirm = (gcnew System::Windows::Forms::Label());
			this->txtConfirm = (gcnew System::Windows::Forms::TextBox());
			this->lblRules = (gcnew System::Windows::Forms::Label());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			//
			// lblIntro
			//
			this->lblIntro->Location = System::Drawing::Point(20, 15);
			this->lblIntro->Name = L"lblIntro";
			this->lblIntro->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblIntro->Size = System::Drawing::Size(400, 40);
			this->lblIntro->Text = L"Change your password.";
			//
			// three password boxes (labels x = 20, boxes x = 200)
			//
			this->lblCurrent->AutoSize = true;
			this->lblCurrent->Location = System::Drawing::Point(20, 68);
			this->lblCurrent->Name = L"lblCurrent";
			this->lblCurrent->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCurrent->Text = L"Current password";
			this->txtCurrent->Location = System::Drawing::Point(200, 65);
			this->txtCurrent->MaxLength = 64;
			this->txtCurrent->Name = L"txtCurrent";
			this->txtCurrent->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtCurrent->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtCurrent->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtCurrent->Size = System::Drawing::Size(220, 24);
			this->txtCurrent->TabIndex = 0;
			this->txtCurrent->UseSystemPasswordChar = true;
			this->lblNew->AutoSize = true;
			this->lblNew->Location = System::Drawing::Point(20, 103);
			this->lblNew->Name = L"lblNew";
			this->lblNew->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblNew->Text = L"New password";
			this->txtNew->Location = System::Drawing::Point(200, 100);
			this->txtNew->MaxLength = 64;
			this->txtNew->Name = L"txtNew";
			this->txtNew->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtNew->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtNew->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtNew->Size = System::Drawing::Size(220, 24);
			this->txtNew->TabIndex = 1;
			this->txtNew->UseSystemPasswordChar = true;
			this->lblConfirm->AutoSize = true;
			this->lblConfirm->Location = System::Drawing::Point(20, 138);
			this->lblConfirm->Name = L"lblConfirm";
			this->lblConfirm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblConfirm->Text = L"Confirm new password";
			this->txtConfirm->Location = System::Drawing::Point(200, 135);
			this->txtConfirm->MaxLength = 64;
			this->txtConfirm->Name = L"txtConfirm";
			this->txtConfirm->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtConfirm->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtConfirm->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtConfirm->Size = System::Drawing::Size(220, 24);
			this->txtConfirm->TabIndex = 2;
			this->txtConfirm->UseSystemPasswordChar = true;
			this->lblRules->AutoSize = true;
			this->lblRules->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->lblRules->ForeColor = System::Drawing::Color::DimGray;
			this->lblRules->Location = System::Drawing::Point(200, 165);
			this->lblRules->Name = L"lblRules";
			this->lblRules->Text = L"At least 8 characters, with a letter and a number.";
			//
			// buttons
			//
			this->btnSave->Location = System::Drawing::Point(220, 200);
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
			this->btnSave->Click += gcnew System::EventHandler(this, &frmChangePassword::btnSave_Click);
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(325, 200);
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
			this->btnCancel->TabIndex = 4;
			this->btnCancel->Text = L"Cancel";
			//
			// frmChangePassword
			//
			this->AcceptButton = this->btnSave;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(445, 250);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->lblRules);
			this->Controls->Add(this->txtConfirm);
			this->Controls->Add(this->lblConfirm);
			this->Controls->Add(this->txtNew);
			this->Controls->Add(this->lblNew);
			this->Controls->Add(this->txtCurrent);
			this->Controls->Add(this->lblCurrent);
			this->Controls->Add(this->lblIntro);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmChangePassword";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Change Password";
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// The same rule the label describes
		static bool IsStrong(String^ p)
		{
			return p->Length >= 8 && Regex::IsMatch(p, "[A-Za-z]") && Regex::IsMatch(p, "[0-9]");
		}

		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			String^ problem = nullptr;
			if (!IsStrong(txtNew->Text))
				problem = "The new password must have at least 8 characters, with a letter and a number.";
			else if (txtNew->Text != txtConfirm->Text)
				problem = "The two new passwords do not match.";
			else if (txtNew->Text == txtCurrent->Text)
				problem = "The new password must be different from the current one.";
			if (problem != nullptr) {
				MessageBox::Show(problem, "Change password", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			try {
				// new salt + hash inside
				if (!account->ChangePassword(txtCurrent->Text, txtNew->Text)) {
					MessageBox::Show("The current password is wrong.", "Change password",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
					txtCurrent->Clear();
					txtCurrent->Focus();
					return;
				}
				MessageBox::Show("Your password has been changed.", "Done");
				// closes the dialog
				this->DialogResult = System::Windows::Forms::DialogResult::OK;
			}
			catch (Exception^ ex) {
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	};
}
