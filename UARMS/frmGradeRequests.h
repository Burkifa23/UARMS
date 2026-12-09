#pragma once
// Grade Change Requests
#include "Faculty.h"
#include "GradeChangeRequest.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmGradeRequests : public System::Windows::Forms::Form
	{
	public:
		frmGradeRequests(Faculty^ faculty)
		{
			InitializeComponent();
			this->faculty = faculty;
			isLecturer = dynamic_cast<Lecturer^>(faculty) != nullptr;
			// show only the controls this role may use
			btnForward->Visible = !isLecturer;
			btnApprove->Visible = isLecturer;
			lblNewScore->Visible = isLecturer;
			nudNewScore->Visible = isLecturer;
			cboShow->Items->AddRange(gcnew cli::array<Object^>{ "Waiting for me", "All requests" });
			// fires SelectedIndexChanged -> LoadRequests()
			cboShow->SelectedIndex = 0;
		}

	protected:
		~frmGradeRequests()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		Faculty^ faculty;
		bool isLecturer;

		System::Windows::Forms::Label^ lblShow;
		System::Windows::Forms::ComboBox^ cboShow;
		System::Windows::Forms::DataGridView^ dgvRequests;
		System::Windows::Forms::Label^ lblReason;
		System::Windows::Forms::RichTextBox^ rtbReason;
		System::Windows::Forms::Label^ lblFiComment;
		System::Windows::Forms::Label^ lblComment;
		System::Windows::Forms::TextBox^ txtComment;
		System::Windows::Forms::Label^ lblNewScore;
		System::Windows::Forms::NumericUpDown^ nudNewScore;
		System::Windows::Forms::Button^ btnForward;
		System::Windows::Forms::Button^ btnApprove;
		System::Windows::Forms::Button^ btnReject;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvRequestsHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvRequestsCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvRequestsAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblShow = (gcnew System::Windows::Forms::Label());
			this->cboShow = (gcnew System::Windows::Forms::ComboBox());
			this->dgvRequests = (gcnew System::Windows::Forms::DataGridView());
			this->lblReason = (gcnew System::Windows::Forms::Label());
			this->rtbReason = (gcnew System::Windows::Forms::RichTextBox());
			this->lblFiComment = (gcnew System::Windows::Forms::Label());
			this->lblComment = (gcnew System::Windows::Forms::Label());
			this->txtComment = (gcnew System::Windows::Forms::TextBox());
			this->lblNewScore = (gcnew System::Windows::Forms::Label());
			this->nudNewScore = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnForward = (gcnew System::Windows::Forms::Button());
			this->btnApprove = (gcnew System::Windows::Forms::Button());
			this->btnReject = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRequests))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudNewScore))->BeginInit();
			this->SuspendLayout();
			//
			// filter
			//
			this->lblShow->AutoSize = true;
			this->lblShow->Location = System::Drawing::Point(25, 23);
			this->lblShow->Name = L"lblShow";
			this->lblShow->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblShow->Text = L"Show:";
			this->cboShow->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboShow->Location = System::Drawing::Point(85, 20);
			this->cboShow->Name = L"cboShow";
			this->cboShow->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboShow->Size = System::Drawing::Size(200, 26);
			this->cboShow->TabIndex = 0;
			this->cboShow->SelectedIndexChanged += gcnew System::EventHandler(this, &frmGradeRequests::cboShow_SelectedIndexChanged);
			//
			// dgvRequests
			//
			this->dgvRequests->AllowUserToAddRows = false;
			this->dgvRequests->AllowUserToDeleteRows = false;
			this->dgvRequests->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvRequests->Location = System::Drawing::Point(25, 60);
			this->dgvRequests->MultiSelect = false;
			this->dgvRequests->Name = L"dgvRequests";
			this->dgvRequests->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvRequestsAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvRequests->AlternatingRowsDefaultCellStyle = dgvRequestsAltStyle;
			this->dgvRequests->BackgroundColor = System::Drawing::Color::White;
			this->dgvRequests->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvRequests->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvRequests->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvRequestsHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvRequestsHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvRequestsHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvRequestsHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvRequestsHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvRequestsHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvRequestsHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvRequests->ColumnHeadersDefaultCellStyle = dgvRequestsHeaderStyle;
			this->dgvRequests->ColumnHeadersHeight = 36;
			this->dgvRequests->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvRequestsCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvRequestsCellStyle->BackColor = System::Drawing::Color::White;
			dgvRequestsCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvRequestsCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvRequestsCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvRequestsCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvRequestsCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvRequestsCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvRequests->DefaultCellStyle = dgvRequestsCellStyle;
			this->dgvRequests->EnableHeadersVisualStyles = false;
			this->dgvRequests->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvRequests->RowTemplate->Height = 30;
			this->dgvRequests->ReadOnly = true;
			this->dgvRequests->RowHeadersVisible = false;
			this->dgvRequests->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvRequests->Size = System::Drawing::Size(860, 200);
			this->dgvRequests->TabIndex = 1;
			this->dgvRequests->SelectionChanged += gcnew System::EventHandler(this, &frmGradeRequests::dgvRequests_SelectionChanged);
			//
			// details
			//
			this->lblReason->AutoSize = true;
			this->lblReason->Location = System::Drawing::Point(25, 272);
			this->lblReason->Name = L"lblReason";
			this->lblReason->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblReason->Text = L"Student's explanation:";
			this->rtbReason->Location = System::Drawing::Point(25, 297);
			this->rtbReason->Name = L"rtbReason";
			this->rtbReason->BackColor = System::Drawing::Color::White;
			this->rtbReason->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->rtbReason->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->rtbReason->ReadOnly = true;
			this->rtbReason->Size = System::Drawing::Size(520, 100);
			this->rtbReason->TabIndex = 2;
			this->rtbReason->Text = L"";
			this->lblFiComment->Location = System::Drawing::Point(25, 405);
			this->lblFiComment->Name = L"lblFiComment";
			this->lblFiComment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFiComment->Size = System::Drawing::Size(520, 40);
			this->lblFiComment->Text = L"";
			this->lblComment->AutoSize = true;
			this->lblComment->Location = System::Drawing::Point(570, 272);
			this->lblComment->Name = L"lblComment";
			this->lblComment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblComment->Text = L"Your comment (required to reject):";
			this->txtComment->Location = System::Drawing::Point(570, 297);
			this->txtComment->MaxLength = 1000;
			this->txtComment->Multiline = true;
			this->txtComment->Name = L"txtComment";
			this->txtComment->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtComment->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtComment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtComment->Size = System::Drawing::Size(315, 100);
			this->txtComment->TabIndex = 3;
			this->lblNewScore->AutoSize = true;
			this->lblNewScore->Location = System::Drawing::Point(570, 410);
			this->lblNewScore->Name = L"lblNewScore";
			this->lblNewScore->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblNewScore->Text = L"New score:";
			this->nudNewScore->DecimalPlaces = 1;
			this->nudNewScore->Increment = System::Decimal(0.5);
			this->nudNewScore->Location = System::Drawing::Point(660, 407);
			this->nudNewScore->Name = L"nudNewScore";
			this->nudNewScore->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudNewScore->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudNewScore->Size = System::Drawing::Size(90, 24);
			this->nudNewScore->TabIndex = 4;
			//
			// buttons (y = 455)
			//
			this->btnForward->Location = System::Drawing::Point(570, 455);
			this->btnForward->Name = L"btnForward";
			this->btnForward->BackColor = System::Drawing::Color::White;
			this->btnForward->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnForward->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnForward->FlatAppearance->BorderSize = 1;
			this->btnForward->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnForward->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnForward->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnForward->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnForward->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnForward->UseVisualStyleBackColor = false;
			this->btnForward->Size = System::Drawing::Size(190, 34);
			this->btnForward->TabIndex = 5;
			this->btnForward->Text = L"&Forward to Lecturer";
			this->btnForward->Click += gcnew System::EventHandler(this, &frmGradeRequests::btnForward_Click);
			this->btnApprove->BackColor = System::Drawing::Color::DarkGreen;
			this->btnApprove->ForeColor = System::Drawing::Color::White;
			this->btnApprove->Location = System::Drawing::Point(570, 455);
			this->btnApprove->Name = L"btnApprove";
			this->btnApprove->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnApprove->FlatAppearance->BorderSize = 0;
			this->btnApprove->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnApprove->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnApprove->Size = System::Drawing::Size(120, 34);
			this->btnApprove->TabIndex = 6;
			this->btnApprove->Text = L"&Approve";
			this->btnApprove->UseVisualStyleBackColor = false;
			this->btnApprove->Click += gcnew System::EventHandler(this, &frmGradeRequests::btnApprove_Click);
			this->btnReject->BackColor = System::Drawing::Color::Firebrick;
			this->btnReject->ForeColor = System::Drawing::Color::White;
			this->btnReject->Location = System::Drawing::Point(700, 455);
			this->btnReject->Name = L"btnReject";
			this->btnReject->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnReject->FlatAppearance->BorderSize = 0;
			this->btnReject->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnReject->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnReject->Size = System::Drawing::Size(90, 34);
			this->btnReject->TabIndex = 7;
			this->btnReject->Text = L"&Reject";
			this->btnReject->UseVisualStyleBackColor = false;
			this->btnReject->Click += gcnew System::EventHandler(this, &frmGradeRequests::btnReject_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(800, 455);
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
			this->btnClose->Size = System::Drawing::Size(85, 34);
			this->btnClose->TabIndex = 8;
			this->btnClose->Text = L"Close";
			//
			// frmGradeRequests
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(910, 505);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnReject);
			this->Controls->Add(this->btnApprove);
			this->Controls->Add(this->btnForward);
			this->Controls->Add(this->nudNewScore);
			this->Controls->Add(this->lblNewScore);
			this->Controls->Add(this->txtComment);
			this->Controls->Add(this->lblComment);
			this->Controls->Add(this->lblFiComment);
			this->Controls->Add(this->rtbReason);
			this->Controls->Add(this->lblReason);
			this->Controls->Add(this->dgvRequests);
			this->Controls->Add(this->cboShow);
			this->Controls->Add(this->lblShow);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmGradeRequests";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Grade Change Requests";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRequests))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudNewScore))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// Requests for the offerings this person teaches or assists in
		void LoadRequests()
		{
			// the status list is fixed text chosen by role, never user input
			String^ waiting = isLecturer ? "g.status IN ('PENDING', 'FI_REVIEWED')" : "g.status = 'PENDING'";
			String^ filter = cboShow->SelectedIndex == 0 ? " AND " + waiting : "";
			dgvRequests->DataSource = DatabaseManager::Query(
				"SELECT g.request_id AS ID, DATE(g.created_at) AS Date, CONCAT(p.first_name, ' ', p.last_name) AS Student, "
				"       c.course_code AS Course, a.title AS Assessment, sc.score AS Current, g.requested_score AS Requested, "
				"       a.max_score AS `Out of`, g.status AS Status, g.reason AS Reason, g.fi_comment AS FiComment "
				"FROM grade_change_requests g "
				"JOIN assessment_scores sc ON sc.score_id = g.score_id "
				"JOIN assessments a ON a.assessment_id = sc.assessment_id "
				"JOIN enrollments e ON e.enrollment_id = sc.enrollment_id "
				"JOIN course_offerings o ON o.offering_id = e.offering_id "
				"JOIN courses c ON c.course_id = o.course_id "
				"JOIN people p ON p.person_id = g.student_id "
				"WHERE (o.lecturer_id = @me OR o.offering_id IN (SELECT offering_id FROM offering_interns WHERE intern_id = @me))"
				+ filter + " ORDER BY g.created_at", "@me", faculty->PersonId);
			for each (String ^ c in gcnew cli::array<String^>{ "ID", "Reason", "FiComment" })
				dgvRequests->Columns[c]->Visible = false;
			if (dgvRequests->Rows->Count == 0) { rtbReason->Clear(); lblFiComment->Text = ""; }
		}

		// The request currently selected, or nullptr
		GradeChangeRequest^ Selected()
		{
			if (dgvRequests->CurrentRow == nullptr) {
				MessageBox::Show("Select a request first.", "Nothing selected");
				return nullptr;
			}
			return GradeChangeRequest::Load(Convert::ToInt32(dgvRequests->CurrentRow->Cells["ID"]->Value));
		}

		void Done(bool ok, String^ message)
		{
			MessageBox::Show(ok ? message : "This request was already decided by someone else.", "Grade change");
			txtComment->Clear();
			LoadRequests();
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// events

		System::Void cboShow_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadRequests(); } catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void dgvRequests_SelectionChanged(System::Object^ sender, System::EventArgs^ e)
		{
			DataGridViewRow^ row = dgvRequests->CurrentRow;
			if (row == nullptr) return;
			rtbReason->Text = row->Cells["Reason"]->Value->ToString();
			String^ fi = DatabaseManager::Str(row->Cells["FiComment"]->Value);
			lblFiComment->Text = fi == "" ? "" : "Faculty Intern's comment: " + fi;
			nudNewScore->Maximum = Convert::ToDecimal(row->Cells["Out of"]->Value);
			nudNewScore->Value = Convert::ToDecimal(row->Cells["Requested"]->Value);
		}

		System::Void btnForward_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try {
				GradeChangeRequest^ r = Selected();
				if (r != nullptr) Done(r->Forward(faculty->PersonId, txtComment->Text), "Forwarded to the lecturer.");
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnApprove_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try {
				GradeChangeRequest^ r = Selected();
				if (r == nullptr) return;
				double newScore = Convert::ToDouble(nudNewScore->Value);
				if (MessageBox::Show("Change the score from " + r->CurrentScore.ToString("0.##") + " to "
					+ newScore.ToString("0.##") + "?", "Approve", MessageBoxButtons::YesNo, MessageBoxIcon::Question)
					!= System::Windows::Forms::DialogResult::Yes) return;
				Done(r->Approve(faculty->PersonId, newScore, txtComment->Text),
					r->GradesPublished ? "Approved. The score and the published final grade were updated."
					                   : "Approved. The score was updated.");
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnReject_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (txtComment->Text->Trim() == "") {
				MessageBox::Show("Tell the student why: a comment is required to reject.", "Comment required");
				return;
			}
			try {
				GradeChangeRequest^ r = Selected();
				if (r != nullptr) Done(r->Reject(faculty->PersonId, isLecturer, txtComment->Text->Trim()), "Request rejected.");
			}
			catch (Exception^ ex) { ShowError(ex); }
		}
	};
}
