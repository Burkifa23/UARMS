#pragma once
// Attendance, Lecturer and FI: pick a course and a date, mark each
#include "Faculty.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmAttendance : public System::Windows::Forms::Form
	{
	public:
		frmAttendance(Faculty^ faculty)
		{
			InitializeComponent();
			this->faculty = faculty;
			// no attendance for the future
			dtpSession->MaxDate = DateTime::Today;
			try {
				DataTable^ offerings = faculty->GetAssignedOfferings();
				offerings->Columns->Add("label", String::typeid, "course_code + ' ' + section + '  (' + term + ')'");
				cboOffering->DataSource = offerings;
				cboOffering->DisplayMember = "label";
				cboOffering->ValueMember = "offering_id";
				LoadSession();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmAttendance()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		Faculty^ faculty;

		System::Windows::Forms::Label^ lblOffering;
		System::Windows::Forms::ComboBox^ cboOffering;
		System::Windows::Forms::Label^ lblDate;
		System::Windows::Forms::DateTimePicker^ dtpSession;
		System::Windows::Forms::Button^ btnLoad;
		System::Windows::Forms::Button^ btnAllPresent;
		System::Windows::Forms::DataGridView^ dgvAttendance;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colEnrollmentId;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colStudentId;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colName;
		System::Windows::Forms::DataGridViewComboBoxColumn^ colStatus;
		System::Windows::Forms::Label^ lblSummary;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvAttendanceHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvAttendanceCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvAttendanceAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblOffering = (gcnew System::Windows::Forms::Label());
			this->cboOffering = (gcnew System::Windows::Forms::ComboBox());
			this->lblDate = (gcnew System::Windows::Forms::Label());
			this->dtpSession = (gcnew System::Windows::Forms::DateTimePicker());
			this->btnLoad = (gcnew System::Windows::Forms::Button());
			this->btnAllPresent = (gcnew System::Windows::Forms::Button());
			this->dgvAttendance = (gcnew System::Windows::Forms::DataGridView());
			this->colEnrollmentId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colStudentId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colStatus = (gcnew System::Windows::Forms::DataGridViewComboBoxColumn());
			this->lblSummary = (gcnew System::Windows::Forms::Label());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAttendance))->BeginInit();
			this->SuspendLayout();
			//
			// course + date
			//
			this->lblOffering->AutoSize = true;
			this->lblOffering->Location = System::Drawing::Point(25, 23);
			this->lblOffering->Name = L"lblOffering";
			this->lblOffering->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblOffering->Text = L"Course:";
			this->cboOffering->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboOffering->Location = System::Drawing::Point(100, 20);
			this->cboOffering->Name = L"cboOffering";
			this->cboOffering->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboOffering->Size = System::Drawing::Size(360, 26);
			this->cboOffering->TabIndex = 0;
			this->lblDate->AutoSize = true;
			this->lblDate->Location = System::Drawing::Point(25, 60);
			this->lblDate->Name = L"lblDate";
			this->lblDate->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblDate->Text = L"Class date:";
			this->dtpSession->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpSession->Location = System::Drawing::Point(115, 57);
			this->dtpSession->Name = L"dtpSession";
			this->dtpSession->Size = System::Drawing::Size(130, 24);
			this->dtpSession->TabIndex = 1;
			this->btnLoad->Location = System::Drawing::Point(260, 53);
			this->btnLoad->Name = L"btnLoad";
			this->btnLoad->BackColor = System::Drawing::Color::White;
			this->btnLoad->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnLoad->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnLoad->FlatAppearance->BorderSize = 1;
			this->btnLoad->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnLoad->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnLoad->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnLoad->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnLoad->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnLoad->UseVisualStyleBackColor = false;
			this->btnLoad->Size = System::Drawing::Size(90, 32);
			this->btnLoad->TabIndex = 2;
			this->btnLoad->Text = L"&Load";
			this->btnLoad->Click += gcnew System::EventHandler(this, &frmAttendance::btnLoad_Click);
			this->btnAllPresent->Location = System::Drawing::Point(360, 53);
			this->btnAllPresent->Name = L"btnAllPresent";
			this->btnAllPresent->BackColor = System::Drawing::Color::White;
			this->btnAllPresent->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnAllPresent->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnAllPresent->FlatAppearance->BorderSize = 1;
			this->btnAllPresent->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnAllPresent->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnAllPresent->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnAllPresent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnAllPresent->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnAllPresent->UseVisualStyleBackColor = false;
			this->btnAllPresent->Size = System::Drawing::Size(160, 32);
			this->btnAllPresent->TabIndex = 3;
			this->btnAllPresent->Text = L"Mark All &Present";
			this->btnAllPresent->Click += gcnew System::EventHandler(this, &frmAttendance::btnAllPresent_Click);
			//
			// dgvAttendance (only the Status column is editable)
			//
			this->dgvAttendance->AllowUserToAddRows = false;
			this->dgvAttendance->AllowUserToDeleteRows = false;
			this->dgvAttendance->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvAttendance->Columns->AddRange(gcnew cli::array<System::Windows::Forms::DataGridViewColumn^>(4) {
				this->colEnrollmentId, this->colStudentId, this->colName, this->colStatus
			});
			this->dgvAttendance->EditMode = System::Windows::Forms::DataGridViewEditMode::EditOnEnter;
			this->dgvAttendance->Location = System::Drawing::Point(25, 100);
			this->dgvAttendance->Name = L"dgvAttendance";
			this->dgvAttendance->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvAttendanceAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvAttendance->AlternatingRowsDefaultCellStyle = dgvAttendanceAltStyle;
			this->dgvAttendance->BackgroundColor = System::Drawing::Color::White;
			this->dgvAttendance->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvAttendance->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvAttendance->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvAttendanceHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvAttendanceHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvAttendanceHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvAttendanceHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAttendanceHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvAttendanceHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAttendanceHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvAttendance->ColumnHeadersDefaultCellStyle = dgvAttendanceHeaderStyle;
			this->dgvAttendance->ColumnHeadersHeight = 36;
			this->dgvAttendance->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvAttendanceCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvAttendanceCellStyle->BackColor = System::Drawing::Color::White;
			dgvAttendanceCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvAttendanceCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAttendanceCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvAttendanceCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvAttendanceCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvAttendanceCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvAttendance->DefaultCellStyle = dgvAttendanceCellStyle;
			this->dgvAttendance->EnableHeadersVisualStyles = false;
			this->dgvAttendance->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvAttendance->RowTemplate->Height = 30;
			this->dgvAttendance->RowHeadersVisible = false;
			this->dgvAttendance->Size = System::Drawing::Size(620, 300);
			this->dgvAttendance->TabIndex = 4;
			this->dgvAttendance->CellValueChanged += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAttendance::dgvAttendance_CellValueChanged);
			this->dgvAttendance->CurrentCellDirtyStateChanged += gcnew System::EventHandler(this, &frmAttendance::dgvAttendance_CurrentCellDirtyStateChanged);
			this->colEnrollmentId->Name = L"colEnrollmentId";
			this->colEnrollmentId->Visible = false;
			this->colStudentId->HeaderText = L"Student ID";
			this->colStudentId->Name = L"colStudentId";
			this->colStudentId->ReadOnly = true;
			this->colName->HeaderText = L"Name";
			this->colName->Name = L"colName";
			this->colName->ReadOnly = true;
			this->colStatus->HeaderText = L"Status";
			this->colStatus->Items->AddRange(gcnew cli::array<System::Object^>(4) { L"PRESENT", L"ABSENT", L"LATE", L"EXCUSED" });
			this->colStatus->Name = L"colStatus";
			//
			// bottom strip
			//
			this->lblSummary->AutoSize = true;
			this->lblSummary->Location = System::Drawing::Point(25, 415);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblSummary->Text = L"";
			this->btnSave->Location = System::Drawing::Point(420, 410);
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
			this->btnSave->Size = System::Drawing::Size(120, 34);
			this->btnSave->TabIndex = 5;
			this->btnSave->Text = L"&Save";
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAttendance::btnSave_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(550, 410);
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
			this->btnClose->TabIndex = 6;
			this->btnClose->Text = L"Close";
			//
			// frmAttendance
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(670, 460);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->dgvAttendance);
			this->Controls->Add(this->btnAllPresent);
			this->Controls->Add(this->btnLoad);
			this->Controls->Add(this->dtpSession);
			this->Controls->Add(this->lblDate);
			this->Controls->Add(this->cboOffering);
			this->Controls->Add(this->lblOffering);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmAttendance";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Attendance";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAttendance))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// Class list for the chosen date; students not yet marked default to PRESENT
		void LoadSession()
		{
			dgvAttendance->Rows->Clear();
			if (cboOffering->SelectedIndex == -1) return;
			DataTable^ dt = DatabaseManager::Query(
				"SELECT e.enrollment_id, s.student_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name, "
				"       COALESCE(a.status, 'PRESENT') AS status, a.attendance_id "
				"FROM enrollments e JOIN students s ON s.person_id = e.student_id "
				"JOIN people p ON p.person_id = s.person_id "
				"LEFT JOIN attendance a ON a.enrollment_id = e.enrollment_id AND a.session_date = @d "
				"WHERE e.offering_id = @o AND e.status = 'REGISTERED' ORDER BY p.last_name, p.first_name",
				"@d", dtpSession->Value.Date, "@o", cboOffering->SelectedValue);
			bool alreadyTaken = false;
			for each (DataRow ^ r in dt->Rows) {
				dgvAttendance->Rows->Add(r["enrollment_id"], r["student_id"], r["full_name"], r["status"]);
				if (r["attendance_id"] != DBNull::Value) alreadyTaken = true;
			}
			this->Text = alreadyTaken ? "Attendance (saved earlier - you are editing it)" : "Attendance";
			UpdateSummary();
		}

		void UpdateSummary()
		{
			int present = 0, absent = 0, late = 0, excused = 0;
			for each (DataGridViewRow ^ row in dgvAttendance->Rows) {
				String^ s = row->Cells["colStatus"]->Value->ToString();
				if (s == "PRESENT") present++;
				else if (s == "ABSENT") absent++;
				else if (s == "LATE") late++;
				else excused++;
			}
			lblSummary->Text = "Present " + present + "  -  Absent " + absent + "  -  Late " + late + "  -  Excused " + excused;
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		System::Void btnLoad_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadSession(); } catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnAllPresent_Click(System::Object^ sender, System::EventArgs^ e)
		{
			for each (DataGridViewRow ^ row in dgvAttendance->Rows) row->Cells["colStatus"]->Value = "PRESENT";
			UpdateSummary();
		}

		// A ComboBox cell only "changes" when you leave it; commit at once so the summary updates
		System::Void dgvAttendance_CurrentCellDirtyStateChanged(System::Object^ sender, System::EventArgs^ e)
		{
			if (dgvAttendance->IsCurrentCellDirty) dgvAttendance->CommitEdit(DataGridViewDataErrorContexts::Commit);
		}

		System::Void dgvAttendance_CellValueChanged(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex >= 0) UpdateSummary();
		}

		// Insert or overwrite one row per student for this date (transaction)
		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (dgvAttendance->Rows->Count == 0) return;
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				for each (DataGridViewRow ^ row in dgvAttendance->Rows)
					DatabaseManager::Execute(tx,
						"INSERT INTO attendance (enrollment_id, session_date, status, recorded_by) VALUES (@e, @d, @s, @by) "
						"ON DUPLICATE KEY UPDATE status = VALUES(status), recorded_by = VALUES(recorded_by)",
						"@e", row->Cells["colEnrollmentId"]->Value, "@d", dtpSession->Value.Date,
						"@s", row->Cells["colStatus"]->Value, "@by", faculty->PersonId);
				tx->Commit();
				MessageBox::Show("Attendance saved for " + dtpSession->Value.ToString("dd MMM yyyy") + ".", "Saved");
				LoadSession();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}
	};
}
