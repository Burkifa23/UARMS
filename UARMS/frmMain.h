#pragma once
// Main window: header, a menu bar that opens each screen as a pop-up form
#include "PersonFactory.h"
#include "frmDepartment.h"
#include "frmProgrammes.h"
#include "frmCourses.h"
#include "frmTerms.h"
#include "frmOfferings.h"
#include "frmStudent.h"
#include "frmStaff.h"
#include "frmCourseRegistration.h"
#include "frmGradingScheme.h"
#include "frmScoreEntry.h"
#include "frmFinalGrades.h"
#include "frmMyGrades.h"
#include "frmTranscript.h"
#include "frmMyFees.h"
#include "frmFees.h"
#include "frmGraduatingList.h"
#include "frmChangePassword.h"
#include "frmGradeRequests.h"
#include "frmAttendance.h"
#include "frmAtRisk.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmMain : public System::Windows::Forms::Form
	{
		// Menu highlight colours (soft maroon instead of Windows blue)
		ref class MenuColors : public ProfessionalColorTable
		{
		public:
			virtual property Color MenuItemSelected { Color get() override { return Color::FromArgb(246, 230, 234); } }
			virtual property Color MenuItemBorder { Color get() override { return Color::FromArgb(128, 0, 32); } }
			virtual property Color MenuItemSelectedGradientBegin { Color get() override { return Color::FromArgb(246, 230, 234); } }
			virtual property Color MenuItemSelectedGradientEnd { Color get() override { return Color::FromArgb(246, 230, 234); } }
			virtual property Color MenuItemPressedGradientBegin { Color get() override { return Color::FromArgb(236, 210, 216); } }
			virtual property Color MenuItemPressedGradientEnd { Color get() override { return Color::FromArgb(236, 210, 216); } }
			virtual property Color ButtonSelectedHighlight { Color get() override { return Color::FromArgb(246, 230, 234); } }
			virtual property Color ButtonSelectedGradientBegin { Color get() override { return Color::FromArgb(246, 230, 234); } }
			virtual property Color ButtonSelectedGradientMiddle { Color get() override { return Color::FromArgb(246, 230, 234); } }
			virtual property Color ButtonSelectedGradientEnd { Color get() override { return Color::FromArgb(246, 230, 234); } }
			virtual property Color ButtonSelectedBorder { Color get() override { return Color::FromArgb(128, 0, 32); } }
			virtual property Color ButtonPressedGradientBegin { Color get() override { return Color::FromArgb(236, 210, 216); } }
			virtual property Color ButtonPressedGradientMiddle { Color get() override { return Color::FromArgb(236, 210, 216); } }
			virtual property Color ButtonPressedGradientEnd { Color get() override { return Color::FromArgb(236, 210, 216); } }
			virtual property Color ToolStripGradientBegin { Color get() override { return Color::White; } }
			virtual property Color ToolStripGradientMiddle { Color get() override { return Color::White; } }
			virtual property Color ToolStripGradientEnd { Color get() override { return Color::White; } }
			virtual property Color ToolStripBorder { Color get() override { return Color::FromArgb(228, 228, 228); } }
			virtual property Color MenuBorder { Color get() override { return Color::FromArgb(228, 228, 228); } }
			virtual property Color ToolStripDropDownBackground { Color get() override { return Color::White; } }
			virtual property Color ImageMarginGradientBegin { Color get() override { return Color::White; } }
			virtual property Color ImageMarginGradientMiddle { Color get() override { return Color::White; } }
			virtual property Color ImageMarginGradientEnd { Color get() override { return Color::White; } }
		};

	public:
		Person^ currentPerson;
		// read by mainProgram.cpp
		bool LogOutRequested = false;

		frmMain(Person^ person)
		{
			InitializeComponent();
			currentPerson = person;

			this->Text = "UARMS - " + person->GetFullName();
			lblStatusUser->Text = "Signed in: " + person->GetFullName();
			lblStatusRole->Text = "Role: " + person->GetRole().ToString();
			lblHeaderUser->Text = person->GetFullName();
			lblHeaderRole->Text = RoleName(person->GetRole());
			menuStrip1->Renderer = gcnew ToolStripProfessionalRenderer(gcnew MenuColors());
			toolMain->Renderer = gcnew ToolStripProfessionalRenderer(gcnew MenuColors());
			ApplyRoleMenus();
			BuildDashboard();
		}

	protected:
		~frmMain()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::MenuStrip^ menuStrip1;
		System::Windows::Forms::ToolStripMenuItem^ mnuStudent;
		System::Windows::Forms::ToolStripMenuItem^ mnuRegisterCourses;
		System::Windows::Forms::ToolStripMenuItem^ mnuMyGrades;
		System::Windows::Forms::ToolStripMenuItem^ mnuMyTranscript;
		System::Windows::Forms::ToolStripMenuItem^ mnuMyFees;
		System::Windows::Forms::ToolStripMenuItem^ mnuFaculty;
		System::Windows::Forms::ToolStripMenuItem^ mnuGradingScheme;
		System::Windows::Forms::ToolStripMenuItem^ mnuScoreEntry;
		System::Windows::Forms::ToolStripMenuItem^ mnuAttendance;
		System::Windows::Forms::ToolStripMenuItem^ mnuFinalGrades;
		System::Windows::Forms::ToolStripMenuItem^ mnuGradeRequests;
		System::Windows::Forms::ToolStripMenuItem^ mnuCounselor;
		System::Windows::Forms::ToolStripMenuItem^ mnuAtRisk;
		System::Windows::Forms::ToolStripMenuItem^ mnuAdministration;
		System::Windows::Forms::ToolStripMenuItem^ mnuStudents;
		System::Windows::Forms::ToolStripMenuItem^ mnuStaff;
		System::Windows::Forms::ToolStripMenuItem^ mnuTerms;
		System::Windows::Forms::ToolStripMenuItem^ mnuOfferings;
		System::Windows::Forms::ToolStripMenuItem^ mnuFees;
		System::Windows::Forms::ToolStripMenuItem^ mnuTranscripts;
		System::Windows::Forms::ToolStripMenuItem^ mnuGraduatingList;
		System::Windows::Forms::ToolStripMenuItem^ mnuSystemSetup;
		System::Windows::Forms::ToolStripMenuItem^ mnuDepartments;
		System::Windows::Forms::ToolStripMenuItem^ mnuProgrammes;
		System::Windows::Forms::ToolStripMenuItem^ mnuCourses;
		System::Windows::Forms::ToolStripMenuItem^ mnuAccount;
		System::Windows::Forms::ToolStripMenuItem^ mnuProfile;
		System::Windows::Forms::ToolStripMenuItem^ mnuChangePassword;
		System::Windows::Forms::ToolStripMenuItem^ mnuLogout;
		System::Windows::Forms::ToolStripMenuItem^ mnuExit;
		System::Windows::Forms::ToolStrip^ toolMain;
		System::Windows::Forms::ToolStripButton^ tbStudents;
		System::Windows::Forms::ToolStripButton^ tbStaff;
		System::Windows::Forms::ToolStripButton^ tbCourses;
		System::Windows::Forms::ToolStripButton^ tbOfferings;
		System::Windows::Forms::ToolStripButton^ tbFees;
		System::Windows::Forms::ToolStripButton^ tbTranscripts;
		System::Windows::Forms::ToolStripButton^ tbGraduating;
		System::Windows::Forms::ToolStripButton^ tbRegister;
		System::Windows::Forms::ToolStripButton^ tbMyGrades;
		System::Windows::Forms::ToolStripButton^ tbMyTranscript;
		System::Windows::Forms::ToolStripButton^ tbMyFees;
		System::Windows::Forms::ToolStripButton^ tbScores;
		System::Windows::Forms::ToolStripButton^ tbFinalGrades;
		System::Windows::Forms::ToolStripButton^ tbAttendance;
		System::Windows::Forms::ToolStripButton^ tbRequests;
		System::Windows::Forms::ToolStripButton^ tbAtRisk;
		System::Windows::Forms::ToolStripSeparator^ tbSeparator;
		System::Windows::Forms::ToolStripButton^ tbProfile;
		System::Windows::Forms::ToolStripButton^ tbLogout;
		System::Windows::Forms::StatusStrip^ statusStrip1;
		System::Windows::Forms::ToolStripStatusLabel^ lblStatusUser;
		System::Windows::Forms::ToolStripStatusLabel^ lblStatusRole;
		System::Windows::Forms::Panel^ pnlHeader;
		System::Windows::Forms::Label^ lblHeaderTitle;
		System::Windows::Forms::Label^ lblHeaderSub;
		System::Windows::Forms::Label^ lblHeaderUser;
		System::Windows::Forms::Label^ lblHeaderRole;
		System::Windows::Forms::Panel^ pnlBody;
		System::Windows::Forms::Label^ lblGreeting;
		System::Windows::Forms::Label^ lblGreetingSub;
		System::Windows::Forms::FlowLayoutPanel^ flpCards;
		System::Windows::Forms::Label^ lblHint;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->mnuStudent = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuRegisterCourses = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuMyGrades = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuMyTranscript = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuMyFees = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuFaculty = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuGradingScheme = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuScoreEntry = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuAttendance = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuFinalGrades = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuGradeRequests = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuCounselor = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuAtRisk = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuAdministration = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuStudents = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuStaff = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuTerms = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuOfferings = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuFees = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuTranscripts = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuGraduatingList = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSystemSetup = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuDepartments = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuProgrammes = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuCourses = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuAccount = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuProfile = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuChangePassword = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuLogout = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuExit = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->toolMain = (gcnew System::Windows::Forms::ToolStrip());
			this->tbStudents = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbStaff = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbCourses = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbOfferings = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbFees = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbTranscripts = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbGraduating = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbRegister = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbMyGrades = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbMyTranscript = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbMyFees = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbScores = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbFinalGrades = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbAttendance = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbRequests = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbAtRisk = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbSeparator = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->tbProfile = (gcnew System::Windows::Forms::ToolStripButton());
			this->tbLogout = (gcnew System::Windows::Forms::ToolStripButton());
			this->statusStrip1 = (gcnew System::Windows::Forms::StatusStrip());
			this->lblStatusUser = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->lblStatusRole = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->pnlHeader = (gcnew System::Windows::Forms::Panel());
			this->lblHeaderTitle = (gcnew System::Windows::Forms::Label());
			this->lblHeaderSub = (gcnew System::Windows::Forms::Label());
			this->lblHeaderUser = (gcnew System::Windows::Forms::Label());
			this->lblHeaderRole = (gcnew System::Windows::Forms::Label());
			this->pnlBody = (gcnew System::Windows::Forms::Panel());
			this->lblGreeting = (gcnew System::Windows::Forms::Label());
			this->lblGreetingSub = (gcnew System::Windows::Forms::Label());
			this->flpCards = (gcnew System::Windows::Forms::FlowLayoutPanel());
			this->lblHint = (gcnew System::Windows::Forms::Label());
			this->pnlHeader->SuspendLayout();
			this->pnlBody->SuspendLayout();
			this->menuStrip1->SuspendLayout();
			this->toolMain->SuspendLayout();
			this->statusStrip1->SuspendLayout();
			this->SuspendLayout();
			//
			// menuStrip1
			//
			this->menuStrip1->BackColor = System::Drawing::Color::White;
			this->menuStrip1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.5F));
			this->menuStrip1->Padding = System::Windows::Forms::Padding(16, 6, 0, 6);
			this->menuStrip1->Items->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(6) {
				this->mnuStudent, this->mnuFaculty, this->mnuCounselor, this->mnuAdministration,
					this->mnuSystemSetup, this->mnuAccount
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1000, 28);
			this->menuStrip1->TabIndex = 0;
			//
			// mnuStudent
			//
			this->mnuStudent->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(4) {
				this->mnuRegisterCourses, this->mnuMyGrades, this->mnuMyTranscript, this->mnuMyFees
			});
			this->mnuStudent->Name = L"mnuStudent";
			this->mnuStudent->Text = L"Student";
			this->mnuRegisterCourses->Name = L"mnuRegisterCourses";
			this->mnuRegisterCourses->Text = L"Course Registration";
			this->mnuRegisterCourses->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuMyGrades->Name = L"mnuMyGrades";
			this->mnuMyGrades->Text = L"My Grades && Feedback";
			this->mnuMyGrades->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuMyTranscript->Name = L"mnuMyTranscript";
			this->mnuMyTranscript->Text = L"Academic History && Transcript";
			this->mnuMyTranscript->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuMyFees->Name = L"mnuMyFees";
			this->mnuMyFees->Text = L"My Fees";
			this->mnuMyFees->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			//
			// mnuFaculty
			//
			this->mnuFaculty->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(5) {
				this->mnuGradingScheme, this->mnuScoreEntry, this->mnuAttendance, this->mnuFinalGrades, this->mnuGradeRequests
			});
			this->mnuFaculty->Name = L"mnuFaculty";
			this->mnuFaculty->Text = L"Faculty";
			this->mnuGradingScheme->Name = L"mnuGradingScheme";
			this->mnuGradingScheme->Text = L"Grading Scheme";
			this->mnuGradingScheme->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuScoreEntry->Name = L"mnuScoreEntry";
			this->mnuScoreEntry->Text = L"Enter Scores";
			this->mnuScoreEntry->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuAttendance->Name = L"mnuAttendance";
			this->mnuAttendance->Text = L"Attendance";
			this->mnuAttendance->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuFinalGrades->Name = L"mnuFinalGrades";
			this->mnuFinalGrades->Text = L"Compute && Publish Grades";
			this->mnuFinalGrades->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuGradeRequests->Name = L"mnuGradeRequests";
			this->mnuGradeRequests->Text = L"Grade Change Requests";
			this->mnuGradeRequests->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			//
			// mnuCounselor
			//
			this->mnuCounselor->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(1) { this->mnuAtRisk });
			this->mnuCounselor->Name = L"mnuCounselor";
			this->mnuCounselor->Text = L"Counselor";
			this->mnuAtRisk->Name = L"mnuAtRisk";
			this->mnuAtRisk->Text = L"At-Risk Report";
			this->mnuAtRisk->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			//
			// mnuAdministration
			//
			this->mnuAdministration->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(7) {
				this->mnuStudents, this->mnuStaff, this->mnuTerms, this->mnuOfferings, this->mnuFees,
					this->mnuTranscripts, this->mnuGraduatingList
			});
			this->mnuAdministration->Name = L"mnuAdministration";
			this->mnuAdministration->Text = L"Administration";
			this->mnuStudents->Name = L"mnuStudents";
			this->mnuStudents->Text = L"Register Students";
			this->mnuStudents->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuStaff->Name = L"mnuStaff";
			this->mnuStaff->Text = L"Register Staff";
			this->mnuStaff->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuTerms->Name = L"mnuTerms";
			this->mnuTerms->Text = L"Semesters";
			this->mnuTerms->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuOfferings->Name = L"mnuOfferings";
			this->mnuOfferings->Text = L"Course Offerings";
			this->mnuOfferings->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuFees->Name = L"mnuFees";
			this->mnuFees->Text = L"Fees && Payments";
			this->mnuFees->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuTranscripts->Name = L"mnuTranscripts";
			this->mnuTranscripts->Text = L"Transcripts";
			this->mnuTranscripts->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuGraduatingList->Name = L"mnuGraduatingList";
			this->mnuGraduatingList->Text = L"Graduating List";
			this->mnuGraduatingList->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			//
			// mnuSystemSetup
			//
			this->mnuSystemSetup->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(3) {
				this->mnuDepartments, this->mnuProgrammes, this->mnuCourses
			});
			this->mnuSystemSetup->Name = L"mnuSystemSetup";
			this->mnuSystemSetup->Text = L"System Setup";
			this->mnuDepartments->Name = L"mnuDepartments";
			this->mnuDepartments->Text = L"Departments";
			this->mnuDepartments->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuProgrammes->Name = L"mnuProgrammes";
			this->mnuProgrammes->Text = L"Programmes";
			this->mnuProgrammes->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuCourses->Name = L"mnuCourses";
			this->mnuCourses->Text = L"Courses";
			this->mnuCourses->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			//
			// mnuAccount  (always visible)
			//
			this->mnuAccount->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(4) {
				this->mnuProfile, this->mnuChangePassword, this->mnuLogout, this->mnuExit
			});
			this->mnuAccount->Name = L"mnuAccount";
			this->mnuAccount->Text = L"Account";
			this->mnuProfile->Name = L"mnuProfile";
			this->mnuProfile->Text = L"My Profile";
			this->mnuProfile->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuChangePassword->Name = L"mnuChangePassword";
			this->mnuChangePassword->Text = L"Change Password";
			this->mnuChangePassword->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuLogout->Name = L"mnuLogout";
			this->mnuLogout->Text = L"Log Out";
			this->mnuLogout->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			this->mnuExit->Name = L"mnuExit";
			this->mnuExit->Text = L"Exit";
			this->mnuExit->Click += gcnew System::EventHandler(this, &frmMain::MenuItem_Click);
			//
			// toolMain (toolbar: quick buttons, shown per role like the menus)
			//
			this->toolMain->BackColor = System::Drawing::Color::White;
			this->toolMain->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			this->toolMain->GripStyle = System::Windows::Forms::ToolStripGripStyle::Hidden;
			this->toolMain->Items->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(19) { this->tbStudents, this->tbStaff, this->tbCourses, this->tbOfferings, this->tbFees, this->tbTranscripts, this->tbGraduating, this->tbRegister, this->tbMyGrades, this->tbMyTranscript, this->tbMyFees, this->tbScores, this->tbFinalGrades, this->tbAttendance, this->tbRequests, this->tbAtRisk, this->tbSeparator, this->tbProfile, this->tbLogout });
			this->toolMain->Name = L"toolMain";
			this->toolMain->Padding = System::Windows::Forms::Padding(14, 4, 0, 4);
			this->toolMain->Size = System::Drawing::Size(1000, 34);
			this->toolMain->TabIndex = 2;
			this->tbStudents->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbStudents->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbStudents->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbStudents->Name = L"tbStudents";
			this->tbStudents->Tag = L"mnuStudents";
			this->tbStudents->Text = L"Students";
			this->tbStudents->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbStaff->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbStaff->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbStaff->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbStaff->Name = L"tbStaff";
			this->tbStaff->Tag = L"mnuStaff";
			this->tbStaff->Text = L"Staff";
			this->tbStaff->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbCourses->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbCourses->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbCourses->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbCourses->Name = L"tbCourses";
			this->tbCourses->Tag = L"mnuCourses";
			this->tbCourses->Text = L"Courses";
			this->tbCourses->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbOfferings->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbOfferings->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbOfferings->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbOfferings->Name = L"tbOfferings";
			this->tbOfferings->Tag = L"mnuOfferings";
			this->tbOfferings->Text = L"Offerings";
			this->tbOfferings->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbFees->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbFees->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbFees->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbFees->Name = L"tbFees";
			this->tbFees->Tag = L"mnuFees";
			this->tbFees->Text = L"Fees";
			this->tbFees->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbTranscripts->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbTranscripts->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbTranscripts->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbTranscripts->Name = L"tbTranscripts";
			this->tbTranscripts->Tag = L"mnuTranscripts";
			this->tbTranscripts->Text = L"Transcripts";
			this->tbTranscripts->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbGraduating->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbGraduating->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbGraduating->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbGraduating->Name = L"tbGraduating";
			this->tbGraduating->Tag = L"mnuGraduatingList";
			this->tbGraduating->Text = L"Graduating List";
			this->tbGraduating->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbRegister->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbRegister->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbRegister->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbRegister->Name = L"tbRegister";
			this->tbRegister->Tag = L"mnuRegisterCourses";
			this->tbRegister->Text = L"Register Courses";
			this->tbRegister->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbMyGrades->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbMyGrades->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbMyGrades->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbMyGrades->Name = L"tbMyGrades";
			this->tbMyGrades->Tag = L"mnuMyGrades";
			this->tbMyGrades->Text = L"My Grades";
			this->tbMyGrades->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbMyTranscript->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbMyTranscript->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbMyTranscript->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbMyTranscript->Name = L"tbMyTranscript";
			this->tbMyTranscript->Tag = L"mnuMyTranscript";
			this->tbMyTranscript->Text = L"My Transcript";
			this->tbMyTranscript->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbMyFees->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbMyFees->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbMyFees->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbMyFees->Name = L"tbMyFees";
			this->tbMyFees->Tag = L"mnuMyFees";
			this->tbMyFees->Text = L"My Fees";
			this->tbMyFees->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbScores->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbScores->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbScores->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbScores->Name = L"tbScores";
			this->tbScores->Tag = L"mnuScoreEntry";
			this->tbScores->Text = L"Enter Scores";
			this->tbScores->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbFinalGrades->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbFinalGrades->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbFinalGrades->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbFinalGrades->Name = L"tbFinalGrades";
			this->tbFinalGrades->Tag = L"mnuFinalGrades";
			this->tbFinalGrades->Text = L"Final Grades";
			this->tbFinalGrades->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbAttendance->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbAttendance->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbAttendance->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbAttendance->Name = L"tbAttendance";
			this->tbAttendance->Tag = L"mnuAttendance";
			this->tbAttendance->Text = L"Attendance";
			this->tbAttendance->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbRequests->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbRequests->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbRequests->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbRequests->Name = L"tbRequests";
			this->tbRequests->Tag = L"mnuGradeRequests";
			this->tbRequests->Text = L"Grade Requests";
			this->tbRequests->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbAtRisk->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbAtRisk->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbAtRisk->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbAtRisk->Name = L"tbAtRisk";
			this->tbAtRisk->Tag = L"mnuAtRisk";
			this->tbAtRisk->Text = L"At-Risk Report";
			this->tbAtRisk->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbSeparator->Name = L"tbSeparator";
			this->tbProfile->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbProfile->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbProfile->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbProfile->Name = L"tbProfile";
			this->tbProfile->Tag = L"mnuProfile";
			this->tbProfile->Text = L"My Profile";
			this->tbProfile->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			this->tbLogout->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->tbLogout->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->tbLogout->Margin = System::Windows::Forms::Padding(2, 1, 2, 2);
			this->tbLogout->Name = L"tbLogout";
			this->tbLogout->Tag = L"mnuLogout";
			this->tbLogout->Text = L"Log Out";
			this->tbLogout->Click += gcnew System::EventHandler(this, &frmMain::ToolButton_Click);
			//
			// statusStrip1
			//
			this->statusStrip1->Items->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2) {
				this->lblStatusUser, this->lblStatusRole
			});
			this->statusStrip1->Location = System::Drawing::Point(0, 578);
			this->statusStrip1->BackColor = System::Drawing::Color::White;
			this->statusStrip1->Name = L"statusStrip1";
			this->statusStrip1->Size = System::Drawing::Size(1000, 22);
			this->statusStrip1->TabIndex = 1;
			this->lblStatusUser->Name = L"lblStatusUser";
			this->lblStatusUser->Text = L"Signed in:";
			this->lblStatusRole->Name = L"lblStatusRole";
			this->lblStatusRole->Text = L"Role:";
			//
			// pnlHeader (maroon band at the top, like the login branding panel)
			//
			this->pnlHeader->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->pnlHeader->Controls->Add(this->lblHeaderTitle);
			this->pnlHeader->Controls->Add(this->lblHeaderSub);
			this->pnlHeader->Controls->Add(this->lblHeaderUser);
			this->pnlHeader->Controls->Add(this->lblHeaderRole);
			this->pnlHeader->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlHeader->Name = L"pnlHeader";
			this->pnlHeader->Size = System::Drawing::Size(1000, 72);
			this->lblHeaderTitle->AutoSize = true;
			this->lblHeaderTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 20, System::Drawing::FontStyle::Bold));
			this->lblHeaderTitle->ForeColor = System::Drawing::Color::White;
			this->lblHeaderTitle->Location = System::Drawing::Point(20, 6);
			this->lblHeaderTitle->Name = L"lblHeaderTitle";
			this->lblHeaderTitle->Text = L"UARMS";
			this->lblHeaderSub->AutoSize = true;
			this->lblHeaderSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->lblHeaderSub->ForeColor = System::Drawing::Color::FromArgb(235, 210, 216);
			this->lblHeaderSub->Location = System::Drawing::Point(24, 46);
			this->lblHeaderSub->Name = L"lblHeaderSub";
			this->lblHeaderSub->Text = L"University Academic Record Management System";
			this->lblHeaderUser->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblHeaderUser->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold));
			this->lblHeaderUser->ForeColor = System::Drawing::Color::White;
			this->lblHeaderUser->Location = System::Drawing::Point(580, 12);
			this->lblHeaderUser->Name = L"lblHeaderUser";
			this->lblHeaderUser->Size = System::Drawing::Size(400, 26);
			this->lblHeaderUser->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			this->lblHeaderRole->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblHeaderRole->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			this->lblHeaderRole->ForeColor = System::Drawing::Color::FromArgb(235, 210, 216);
			this->lblHeaderRole->Location = System::Drawing::Point(580, 40);
			this->lblHeaderRole->Name = L"lblHeaderRole";
			this->lblHeaderRole->Size = System::Drawing::Size(400, 22);
			this->lblHeaderRole->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			//
			// pnlBody (home screen: greeting + figure cards)
			//
			this->pnlBody->BackColor = System::Drawing::Color::FromArgb(248, 248, 248);
			this->pnlBody->Controls->Add(this->lblGreeting);
			this->pnlBody->Controls->Add(this->lblGreetingSub);
			this->pnlBody->Controls->Add(this->flpCards);
			this->pnlBody->Controls->Add(this->lblHint);
			this->pnlBody->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlBody->Name = L"pnlBody";
			this->lblGreeting->AutoSize = true;
			this->lblGreeting->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
			this->lblGreeting->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblGreeting->Location = System::Drawing::Point(36, 28);
			this->lblGreeting->Name = L"lblGreeting";
			this->lblGreeting->Text = L"Welcome";
			this->lblGreetingSub->AutoSize = true;
			this->lblGreetingSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.5F));
			this->lblGreetingSub->ForeColor = System::Drawing::Color::FromArgb(119, 119, 119);
			this->lblGreetingSub->Location = System::Drawing::Point(40, 80);
			this->lblGreetingSub->Name = L"lblGreetingSub";
			this->lblGreetingSub->Text = L"";
			this->flpCards->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->flpCards->Location = System::Drawing::Point(40, 125);
			this->flpCards->Name = L"flpCards";
			this->flpCards->Size = System::Drawing::Size(920, 260);
			this->lblHint->AutoSize = true;
			this->lblHint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->lblHint->ForeColor = System::Drawing::Color::FromArgb(119, 119, 119);
			this->lblHint->Location = System::Drawing::Point(40, 250);
			this->lblHint->Name = L"lblHint";
			this->lblHint->Text = L"Use the menu or toolbar above to open a screen. The figures update when you close it.";
			//
			// frmMain
			//
			this->ClientSize = System::Drawing::Size(1000, 600);
			this->BackColor = System::Drawing::Color::White;
			this->Controls->Add(this->pnlBody);
			this->Controls->Add(this->statusStrip1);
			this->Controls->Add(this->toolMain);
			this->Controls->Add(this->menuStrip1);
			this->Controls->Add(this->pnlHeader);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->MinimumSize = System::Drawing::Size(1000, 640);
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"frmMain";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UARMS";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &frmMain::frmMain_FormClosing);
			this->Shown += gcnew System::EventHandler(this, &frmMain::frmMain_Shown);
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->pnlHeader->ResumeLayout(false);
			this->pnlHeader->PerformLayout();
			this->pnlBody->ResumeLayout(false);
			this->pnlBody->PerformLayout();
			this->toolMain->ResumeLayout(false);
			this->toolMain->PerformLayout();
			this->statusStrip1->ResumeLayout(false);
			this->statusStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// Show a screen, then refresh the home figures
		void Open(Form^ f)
		{
			f->ShowDialog(this);
			BuildDashboard();
		}

		static String^ RoleName(UserRole role)
		{
			switch (role) {
			case UserRole::STUDENT:        return "Student";
			case UserRole::LECTURER:       return "Lecturer";
			case UserRole::FACULTY_INTERN: return "Faculty Intern";
			case UserRole::COUNSELOR:      return "Counselor";
			default:                       return "Administrator (Registry)";
			}
		}

		// One white card on the home screen: small grey title, big number
		void AddCard(String^ title, String^ value)
		{
			Panel^ card = gcnew Panel();
			card->Size = System::Drawing::Size(215, 110);
			card->Margin = System::Windows::Forms::Padding(0, 0, 18, 18);
			card->BackColor = Color::White;
			Label^ t = gcnew Label();
			t->Text = title;
			t->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.5f);
			t->ForeColor = Color::FromArgb(119, 119, 119);
			t->Location = Point(20, 16);
			t->AutoSize = true;
			Label^ v = gcnew Label();
			v->Text = value;
			v->Font = gcnew System::Drawing::Font(L"Segoe UI", 20, FontStyle::Bold);
			v->ForeColor = Color::FromArgb(37, 37, 37);
			v->Location = Point(18, 46);
			v->AutoSize = true;
			card->Controls->Add(t);
			card->Controls->Add(v);
			flpCards->Controls->Add(card);
		}

		static String^ Count(String^ sql, ... cli::array<Object^>^ args)
		{
			return System::Convert::ToInt32(DatabaseManager::Scalar(sql, args)).ToString("N0");
		}

		// Home figures - different for each kind of Person (polymorphism via dynamic_cast)
		void BuildDashboard()
		{
			int hour = DateTime::Now.Hour;
			lblGreeting->Text = (hour < 12 ? "Good morning, " : hour < 17 ? "Good afternoon, " : "Good evening, ")
				+ currentPerson->FirstName;
			flpCards->Controls->Clear();
			try {
				AcademicTerm^ term = AcademicTerm::GetCurrent();
				String^ termText = term == nullptr ? "-" : term->TermType + " " + term->AcademicYear;
				lblGreetingSub->Text = RoleName(currentPerson->GetRole()) + "  -  current term: " + termText
					+ "  -  " + DateTime::Today.ToString("dddd d MMMM yyyy");

				Student^ student = dynamic_cast<Student^>(currentPerson);
				Faculty^ faculty = dynamic_cast<Faculty^>(currentPerson);
				if (student != nullptr) {
					AddCard("CGPA", student->CalculateCGPA().ToString("0.00"));
					AddCard("Credits earned", student->GetCreditsEarned().ToString("0.#"));
					AddCard("Courses this term", term == nullptr ? "0" : student->GetRegistrations(term->TermId)->Rows->Count.ToString());
					double balance = student->GetFeeBalance();
					AddCard("Fee balance (GHS)", balance > 0 ? balance.ToString("N2") : "Paid");
				}
				else if (faculty != nullptr) {
					AddCard("My courses", faculty->GetAssignedOfferings()->Rows->Count.ToString());
					String^ waiting = dynamic_cast<Lecturer^>(faculty) != nullptr
						? "g.status IN ('PENDING', 'FI_REVIEWED')" : "g.status = 'PENDING'";
					AddCard("Reviews waiting", Count(
						"SELECT COUNT(*) FROM grade_change_requests g "
						"JOIN assessment_scores sc ON sc.score_id = g.score_id "
						"JOIN enrollments e ON e.enrollment_id = sc.enrollment_id "
						"JOIN course_offerings o ON o.offering_id = e.offering_id "
						"WHERE (o.lecturer_id = @me OR o.offering_id IN (SELECT offering_id FROM offering_interns WHERE intern_id = @me)) AND "
						+ waiting, "@me", faculty->PersonId));
					AddCard("Students taught", Count(
						"SELECT COUNT(DISTINCT e.student_id) FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
						"WHERE e.status IN ('REGISTERED', 'COMPLETED') AND (o.lecturer_id = @me "
						"OR o.offering_id IN (SELECT offering_id FROM offering_interns WHERE intern_id = @me))", "@me", faculty->PersonId));
				}
				else if (dynamic_cast<Counselor^>(currentPerson) != nullptr) {
					AddCard("Active students", Count("SELECT COUNT(*) FROM students WHERE status = 'ACTIVE'"));
					AddCard("CGPA below 2.00", Count(
						"SELECT COUNT(*) FROM v_student_cgpa g JOIN students s ON s.person_id = g.person_id "
						"WHERE s.status = 'ACTIVE' AND g.cgpa < 2 AND EXISTS (SELECT 1 FROM v_transcript v WHERE v.person_id = g.person_id)"));
				}
				// AdminStaff
				else {
					AddCard("Active students", Count("SELECT COUNT(*) FROM students WHERE status = 'ACTIVE'"));
					AddCard("Staff", Count("SELECT COUNT(*) FROM staff"));
					AddCard("Courses this term", term == nullptr ? "0" : Count(
						"SELECT COUNT(*) FROM course_offerings WHERE term_id = @t AND status <> 'CANCELLED'", "@t", term->TermId));
					AddCard("Fees owed (GHS)", DatabaseManager::Dbl(DatabaseManager::Scalar(
						"SELECT SUM(balance) FROM v_fee_balance WHERE balance > 0")).ToString("N0"));
				}
			}
			catch (Exception^ ex) {
				lblGreetingSub->Text = "Could not load the figures: " + ex->Message;
			}
		}

		// Show only the menus this kind of Person may use.
		void ApplyRoleMenus()
		{
			// virtual call
			List<String^>^ allowed = currentPerson->GetMenus();

			for each (ToolStripItem ^ top in menuStrip1->Items) {
				ToolStripMenuItem^ menu = dynamic_cast<ToolStripMenuItem^>(top);
				if (menu == nullptr || menu->Name == "mnuAccount") continue;

				menu->Visible = allowed->Contains(menu->Name);
				for each (ToolStripItem ^ child in menu->DropDownItems)
					child->Visible = allowed->Contains(child->Name);
			}

			// toolbar buttons follow the same rule; Profile and Log Out are for everyone
			for each (ToolStripItem ^ item in toolMain->Items) {
				String^ target = dynamic_cast<String^>(item->Tag);
				if (target == nullptr || target == "mnuProfile" || target == "mnuLogout") continue;
				item->Visible = allowed->Contains(target);
			}
		}

		// A toolbar button opens the same screen as its menu item
		System::Void ToolButton_Click(System::Object^ sender, System::EventArgs^ e)
		{
			String^ target = safe_cast<String^>(safe_cast<ToolStripItem^>(sender)->Tag);
			cli::array<ToolStripItem^>^ found = menuStrip1->Items->Find(target, true);
			if (found->Length > 0) MenuItem_Click(found[0], e);
		}

		// One handler for every menu item: the item's Name says which screen to open
		System::Void MenuItem_Click(System::Object^ sender, System::EventArgs^ e)
		{
			String^ name = safe_cast<ToolStripItem^>(sender)->Name;

			if (name == "mnuDepartments") { Open(gcnew frmDepartment()); }
			else if (name == "mnuProgrammes") { Open(gcnew frmProgrammes()); }
			else if (name == "mnuCourses") { Open(gcnew frmCourses()); }
			else if (name == "mnuTerms") { Open(gcnew frmTerms()); }
			else if (name == "mnuOfferings") { Open(gcnew frmOfferings()); }
			else if (name == "mnuStudents") { Open(gcnew frmStudent()); }
			else if (name == "mnuStaff") { Open(gcnew frmStaff()); }
			// safe_cast is safe here: only a Student ever sees this menu item (GetMenus)
			else if (name == "mnuRegisterCourses") { Open(gcnew frmCourseRegistration(safe_cast<Student^>(currentPerson))); }
			else if (name == "mnuGradingScheme") { Open(gcnew frmGradingScheme(safe_cast<Lecturer^>(currentPerson))); }
			else if (name == "mnuScoreEntry") { Open(gcnew frmScoreEntry(safe_cast<Faculty^>(currentPerson))); }
			else if (name == "mnuFinalGrades") { Open(gcnew frmFinalGrades(safe_cast<Lecturer^>(currentPerson))); }
			else if (name == "mnuMyGrades") { Open(gcnew frmMyGrades(safe_cast<Student^>(currentPerson))); }
			// one screen, two behaviours: the Person^ decides (Student = own provisional copy, Admin = official)
			else if (name == "mnuMyTranscript" || name == "mnuTranscripts") { Open(gcnew frmTranscript(currentPerson)); }
			else if (name == "mnuMyFees") { Open(gcnew frmMyFees(safe_cast<Student^>(currentPerson))); }
			else if (name == "mnuFees") { Open(gcnew frmFees(safe_cast<AdminStaff^>(currentPerson))); }
			else if (name == "mnuGraduatingList") { Open(gcnew frmGraduatingList()); }
			else if (name == "mnuAttendance") { Open(gcnew frmAttendance(safe_cast<Faculty^>(currentPerson))); }
			else if (name == "mnuGradeRequests") { Open(gcnew frmGradeRequests(safe_cast<Faculty^>(currentPerson))); }
			else if (name == "mnuAtRisk") { Open(gcnew frmAtRisk(safe_cast<Counselor^>(currentPerson))); }
			else if (name == "mnuChangePassword") { Open(gcnew frmChangePassword(currentPerson->Account, false)); }
			else if (name == "mnuProfile") {
				MessageBox::Show(currentPerson->DisplayProfile(), "My Profile",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
			else if (name == "mnuLogout") {
				LogOutRequested = true;
				this->Close();
			}
			else if (name == "mnuExit") {
				this->Close();
			}
			else {
				MessageBox::Show("This screen is not available yet.",
					"Coming soon", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
		}

		// A temporary password must be changed before anything else.
		System::Void frmMain_Shown(System::Object^ sender, System::EventArgs^ e)
		{
			if (!currentPerson->Account->MustChangePassword) return;
			frmChangePassword^ f = gcnew frmChangePassword(currentPerson->Account, true);
			if (f->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) {
				// refused to change it: back to the login screen
				LogOutRequested = true;
				this->Close();
			}
		}

		System::Void frmMain_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e)
		{
			// no question when logging out
			if (LogOutRequested) return;

			if (MessageBox::Show("Do you want to exit UARMS?", "Confirm Exit",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question)
				== System::Windows::Forms::DialogResult::No) {
				e->Cancel = true;
			}
		}
	};
}
