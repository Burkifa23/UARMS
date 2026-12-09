#pragma once
// Login form
#include "PersonFactory.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class newfrmLogin : public System::Windows::Forms::Form
	{
	public:
		// Set when login succeeds; stays nullptr if the window is closed
		Person^ LoggedInPerson = nullptr;

		newfrmLogin(void)
		{
			InitializeComponent();
		}

	protected:
		~newfrmLogin()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::Panel^ pnlBranding;
		System::Windows::Forms::Label^ lblBrandTitle;
		System::Windows::Forms::Label^ lblBrandName;
		System::Windows::Forms::Label^ lblBrandWelcome;
		System::Windows::Forms::Label^ lblBrandText;
		System::Windows::Forms::Panel^ pnlLogin;
		System::Windows::Forms::Label^ lblWelcome;
		System::Windows::Forms::Label^ lblSubtitle;
		System::Windows::Forms::Label^ lblUsername;
		System::Windows::Forms::TextBox^ txtUsername;
		System::Windows::Forms::Label^ lblPassword;
		System::Windows::Forms::TextBox^ txtPassword;
		System::Windows::Forms::CheckBox^ chkShowPassword;
		System::Windows::Forms::Label^ lblError;
		System::Windows::Forms::Button^ btnLogin;
		System::Windows::Forms::Label^ lblFooter;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->pnlBranding = (gcnew System::Windows::Forms::Panel());
			this->lblBrandTitle = (gcnew System::Windows::Forms::Label());
			this->lblBrandName = (gcnew System::Windows::Forms::Label());
			this->lblBrandWelcome = (gcnew System::Windows::Forms::Label());
			this->lblBrandText = (gcnew System::Windows::Forms::Label());
			this->pnlLogin = (gcnew System::Windows::Forms::Panel());
			this->lblWelcome = (gcnew System::Windows::Forms::Label());
			this->lblSubtitle = (gcnew System::Windows::Forms::Label());
			this->lblUsername = (gcnew System::Windows::Forms::Label());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->chkShowPassword = (gcnew System::Windows::Forms::CheckBox());
			this->lblError = (gcnew System::Windows::Forms::Label());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->lblFooter = (gcnew System::Windows::Forms::Label());
			this->pnlBranding->SuspendLayout();
			this->pnlLogin->SuspendLayout();
			this->SuspendLayout();
			//
			// pnlBranding
			//
			this->pnlBranding->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->pnlBranding->Controls->Add(this->lblBrandTitle);
			this->pnlBranding->Controls->Add(this->lblBrandName);
			this->pnlBranding->Controls->Add(this->lblBrandWelcome);
			this->pnlBranding->Controls->Add(this->lblBrandText);
			this->pnlBranding->Dock = System::Windows::Forms::DockStyle::Left;
			this->pnlBranding->Name = L"pnlBranding";
			this->pnlBranding->Size = System::Drawing::Size(320, 600);
			this->pnlBranding->TabIndex = 1;
			this->lblBrandTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 30, System::Drawing::FontStyle::Bold));
			this->lblBrandTitle->ForeColor = System::Drawing::Color::White;
			this->lblBrandTitle->Location = System::Drawing::Point(20, 60);
			this->lblBrandTitle->Name = L"lblBrandTitle";
			this->lblBrandTitle->Size = System::Drawing::Size(280, 70);
			this->lblBrandTitle->Text = L"UARMS";
			this->lblBrandTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->lblBrandName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13));
			this->lblBrandName->ForeColor = System::Drawing::Color::White;
			this->lblBrandName->Location = System::Drawing::Point(30, 135);
			this->lblBrandName->Name = L"lblBrandName";
			this->lblBrandName->Size = System::Drawing::Size(260, 90);
			this->lblBrandName->Text = L"University Academic Record Management System";
			this->lblBrandName->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->lblBrandWelcome->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
			this->lblBrandWelcome->ForeColor = System::Drawing::Color::White;
			this->lblBrandWelcome->Location = System::Drawing::Point(30, 290);
			this->lblBrandWelcome->Name = L"lblBrandWelcome";
			this->lblBrandWelcome->Size = System::Drawing::Size(260, 40);
			this->lblBrandWelcome->Text = L"Welcome to UARMS";
			this->lblBrandWelcome->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->lblBrandText->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->lblBrandText->ForeColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->lblBrandText->Location = System::Drawing::Point(40, 335);
			this->lblBrandText->Name = L"lblBrandText";
			this->lblBrandText->Size = System::Drawing::Size(240, 70);
			this->lblBrandText->Text = L"Access your academic records and university services in one place.";
			this->lblBrandText->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			//
			// pnlLogin
			//
			this->pnlLogin->BackColor = System::Drawing::Color::White;
			this->pnlLogin->Controls->Add(this->lblWelcome);
			this->pnlLogin->Controls->Add(this->lblSubtitle);
			this->pnlLogin->Controls->Add(this->lblUsername);
			this->pnlLogin->Controls->Add(this->txtUsername);
			this->pnlLogin->Controls->Add(this->lblPassword);
			this->pnlLogin->Controls->Add(this->txtPassword);
			this->pnlLogin->Controls->Add(this->chkShowPassword);
			this->pnlLogin->Controls->Add(this->lblError);
			this->pnlLogin->Controls->Add(this->btnLogin);
			this->pnlLogin->Controls->Add(this->lblFooter);
			this->pnlLogin->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlLogin->Name = L"pnlLogin";
			this->pnlLogin->Size = System::Drawing::Size(640, 600);
			this->pnlLogin->TabIndex = 0;
			this->lblWelcome->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->lblWelcome->Font = (gcnew System::Drawing::Font(L"Segoe UI", 24, System::Drawing::FontStyle::Bold));
			this->lblWelcome->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblWelcome->Location = System::Drawing::Point(60, 60);
			this->lblWelcome->Name = L"lblWelcome";
			this->lblWelcome->Size = System::Drawing::Size(520, 55);
			this->lblWelcome->Text = L"Welcome Back";
			this->lblSubtitle->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->lblSubtitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->lblSubtitle->ForeColor = System::Drawing::Color::FromArgb(119, 119, 119);
			this->lblSubtitle->Location = System::Drawing::Point(64, 118);
			this->lblSubtitle->Name = L"lblSubtitle";
			this->lblSubtitle->Size = System::Drawing::Size(516, 25);
			this->lblSubtitle->Text = L"Sign in to continue to your academic records and university services.";
			//
			// username
			//
			this->lblUsername->AutoSize = true;
			this->lblUsername->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblUsername->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblUsername->Location = System::Drawing::Point(64, 175);
			this->lblUsername->Name = L"lblUsername";
			this->lblUsername->Text = L"Username / Student or Staff ID";
			this->txtUsername->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->txtUsername->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->txtUsername->Location = System::Drawing::Point(66, 202);
			this->txtUsername->MaxLength = 50;
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtUsername->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtUsername->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtUsername->Size = System::Drawing::Size(510, 34);
			this->txtUsername->TabIndex = 0;
			//
			// password
			//
			this->lblPassword->AutoSize = true;
			this->lblPassword->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->lblPassword->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblPassword->Location = System::Drawing::Point(64, 255);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Text = L"Password";
			this->txtPassword->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->txtPassword->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->txtPassword->Location = System::Drawing::Point(66, 282);
			this->txtPassword->MaxLength = 64;
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtPassword->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtPassword->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtPassword->Size = System::Drawing::Size(510, 34);
			this->txtPassword->TabIndex = 1;
			this->txtPassword->UseSystemPasswordChar = true;
			this->chkShowPassword->AutoSize = true;
			this->chkShowPassword->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->chkShowPassword->ForeColor = System::Drawing::Color::FromArgb(119, 119, 119);
			this->chkShowPassword->Location = System::Drawing::Point(66, 325);
			this->chkShowPassword->Name = L"chkShowPassword";
			this->chkShowPassword->TabIndex = 2;
			this->chkShowPassword->Text = L"Show password";
			this->chkShowPassword->CheckedChanged += gcnew System::EventHandler(this, &newfrmLogin::chkShowPassword_CheckedChanged);
			//
			// lblError
			//
			this->lblError->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->lblError->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			this->lblError->ForeColor = System::Drawing::Color::FromArgb(198, 40, 40);
			this->lblError->Location = System::Drawing::Point(64, 355);
			this->lblError->Name = L"lblError";
			this->lblError->Size = System::Drawing::Size(512, 40);
			this->lblError->Text = L"";
			//
			// btnLogin
			//
			this->btnLogin->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->btnLogin->Location = System::Drawing::Point(66, 400);
			this->btnLogin->Name = L"btnLogin";
			this->btnLogin->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnLogin->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnLogin->FlatAppearance->BorderSize = 0;
			this->btnLogin->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnLogin->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnLogin->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnLogin->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnLogin->ForeColor = System::Drawing::Color::White;
			this->btnLogin->UseVisualStyleBackColor = false;
			this->btnLogin->Size = System::Drawing::Size(510, 46);
			this->btnLogin->TabIndex = 3;
			this->btnLogin->Text = L"Sign In";
			this->btnLogin->Click += gcnew System::EventHandler(this, &newfrmLogin::btnLogin_Click);
			//
			// lblFooter
			//
			this->lblFooter->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->lblFooter->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->lblFooter->ForeColor = System::Drawing::Color::FromArgb(119, 119, 119);
			this->lblFooter->Location = System::Drawing::Point(64, 555);
			this->lblFooter->Name = L"lblFooter";
			this->lblFooter->Size = System::Drawing::Size(512, 24);
			this->lblFooter->Text = L"UARMS 2026  |  Gina, Olivia, Frank";
			this->lblFooter->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			//
			// newfrmLogin
			//
			this->AcceptButton = this->btnLogin;
			this->BackColor = System::Drawing::Color::White;
			this->ClientSize = System::Drawing::Size(960, 600);
			this->Controls->Add(this->pnlLogin);
			this->Controls->Add(this->pnlBranding);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->MinimumSize = System::Drawing::Size(900, 600);
			this->Name = L"newfrmLogin";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UARMS - Sign in";
			this->pnlBranding->ResumeLayout(false);
			this->pnlLogin->ResumeLayout(false);
			this->pnlLogin->PerformLayout();
			this->ResumeLayout(false);
		}
#pragma endregion

	private:
		System::Void chkShowPassword_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
		{
			txtPassword->UseSystemPasswordChar = !chkShowPassword->Checked;
		}

		System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e)
		{
			String^ username = txtUsername->Text->Trim();
			// no Trim: spaces can be part of a password
			String^ password = txtPassword->Text;

			if (username->Length == 0 || password->Length == 0) {
				ShowProblem("Please enter your username and password.");
				return;
			}

			try {
				UserAccount^ account = UserAccount::FindByUsername(username);

				// Same message whether the username or the password is wrong
				if (account == nullptr) {
					ShowProblem("Invalid username or password.");
					return;
				}
				if (!account->IsActive) {
					ShowProblem("This account is locked. Please contact the Registry.");
					return;
				}
				if (!account->VerifyPassword(password)) {
					account->RecordFailedAttempt();
					int left = UserAccount::MaxFailedAttempts - account->FailedAttempts;
					ShowProblem(left > 0
						? "Invalid username or password. " + left + " attempt(s) left."
						: "Too many wrong passwords. This account is now locked; contact the Registry.");
					return;
				}

				account->RecordSuccessfulLogin();
				// Student, Lecturer, AdminStaff...
				LoggedInPerson = PersonFactory::Load(account);
				this->Close();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Could not connect to the database. Check that MySQL is running in XAMPP.\n\n" + ex->Message,
					"Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		// Shows the problem in red under the password box (no pop-up)
		void ShowProblem(String^ message)
		{
			lblError->Text = message;
			txtPassword->Clear();
			txtPassword->Focus();
		}
	};
}
