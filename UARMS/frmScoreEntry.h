#pragma once
// Enter Scores: Lecturer AND Faculty Intern.
#include "Faculty.h"
#include "Grading.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmScoreEntry : public System::Windows::Forms::Form
	{
	public:
		frmScoreEntry(Faculty^ faculty)
		{
			InitializeComponent();
			this->faculty = faculty;
			try {
				DataTable^ offerings = faculty->GetAssignedOfferings();
				offerings->Columns->Add("label", String::typeid, "course_code + ' ' + section + '  (' + term + ')'");
				cboOffering->DataSource = offerings;
				cboOffering->DisplayMember = "label";
				cboOffering->ValueMember = "offering_id";
				ready = true;
				LoadComponents();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmScoreEntry()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		// Lecturer or FacultyIntern: both can enter scores
		Faculty^ faculty;
		bool ready = false;
		bool locked = false;
		double maxScore = 0;

		System::Windows::Forms::Label^ lblOffering;
		System::Windows::Forms::ComboBox^ cboOffering;
		System::Windows::Forms::Label^ lblComponent;
		System::Windows::Forms::ComboBox^ cboComponent;
		System::Windows::Forms::Label^ lblAssessment;
		System::Windows::Forms::ComboBox^ cboAssessment;
		System::Windows::Forms::GroupBox^ grpNew;
		System::Windows::Forms::Label^ lblNewTitle;
		System::Windows::Forms::TextBox^ txtNewTitle;
		System::Windows::Forms::Label^ lblNewMax;
		System::Windows::Forms::NumericUpDown^ nudNewMax;
		System::Windows::Forms::Button^ btnAddAssessment;
		System::Windows::Forms::Label^ lblMax;
		System::Windows::Forms::DataGridView^ dgvScores;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colEnrollmentId;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colStudentId;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colName;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colScore;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colFeedback;
		System::Windows::Forms::Label^ lblProgress;
		System::Windows::Forms::Button^ btnDeleteScore;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvScoresHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvScoresCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvScoresAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblOffering = (gcnew System::Windows::Forms::Label());
			this->cboOffering = (gcnew System::Windows::Forms::ComboBox());
			this->lblComponent = (gcnew System::Windows::Forms::Label());
			this->cboComponent = (gcnew System::Windows::Forms::ComboBox());
			this->lblAssessment = (gcnew System::Windows::Forms::Label());
			this->cboAssessment = (gcnew System::Windows::Forms::ComboBox());
			this->grpNew = (gcnew System::Windows::Forms::GroupBox());
			this->lblNewTitle = (gcnew System::Windows::Forms::Label());
			this->txtNewTitle = (gcnew System::Windows::Forms::TextBox());
			this->lblNewMax = (gcnew System::Windows::Forms::Label());
			this->nudNewMax = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnAddAssessment = (gcnew System::Windows::Forms::Button());
			this->lblMax = (gcnew System::Windows::Forms::Label());
			this->dgvScores = (gcnew System::Windows::Forms::DataGridView());
			this->colEnrollmentId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colStudentId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colScore = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colFeedback = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->lblProgress = (gcnew System::Windows::Forms::Label());
			this->btnDeleteScore = (gcnew System::Windows::Forms::Button());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->grpNew->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudNewMax))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvScores))->BeginInit();
			this->SuspendLayout();
			//
			// selectors (left)
			//
			this->lblOffering->AutoSize = true;
			this->lblOffering->Location = System::Drawing::Point(25, 23);
			this->lblOffering->Name = L"lblOffering";
			this->lblOffering->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblOffering->Text = L"Course:";
			this->cboOffering->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboOffering->Location = System::Drawing::Point(130, 20);
			this->cboOffering->Name = L"cboOffering";
			this->cboOffering->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboOffering->Size = System::Drawing::Size(360, 26);
			this->cboOffering->TabIndex = 0;
			this->cboOffering->SelectedIndexChanged += gcnew System::EventHandler(this, &frmScoreEntry::cboOffering_SelectedIndexChanged);
			this->lblComponent->AutoSize = true;
			this->lblComponent->Location = System::Drawing::Point(25, 58);
			this->lblComponent->Name = L"lblComponent";
			this->lblComponent->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblComponent->Text = L"Component:";
			this->cboComponent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboComponent->Location = System::Drawing::Point(130, 55);
			this->cboComponent->Name = L"cboComponent";
			this->cboComponent->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboComponent->Size = System::Drawing::Size(260, 26);
			this->cboComponent->TabIndex = 1;
			this->cboComponent->SelectedIndexChanged += gcnew System::EventHandler(this, &frmScoreEntry::cboComponent_SelectedIndexChanged);
			this->lblAssessment->AutoSize = true;
			this->lblAssessment->Location = System::Drawing::Point(25, 93);
			this->lblAssessment->Name = L"lblAssessment";
			this->lblAssessment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblAssessment->Text = L"Assessment:";
			this->cboAssessment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboAssessment->Location = System::Drawing::Point(130, 90);
			this->cboAssessment->Name = L"cboAssessment";
			this->cboAssessment->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboAssessment->Size = System::Drawing::Size(260, 26);
			this->cboAssessment->TabIndex = 2;
			this->cboAssessment->SelectedIndexChanged += gcnew System::EventHandler(this, &frmScoreEntry::cboAssessment_SelectedIndexChanged);
			this->lblMax->AutoSize = true;
			this->lblMax->Location = System::Drawing::Point(400, 93);
			this->lblMax->Name = L"lblMax";
			this->lblMax->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblMax->Text = L"";
			//
			// grpNew: add an assessment to the chosen component
			//
			this->grpNew->Controls->Add(this->lblNewTitle);
			this->grpNew->Controls->Add(this->txtNewTitle);
			this->grpNew->Controls->Add(this->lblNewMax);
			this->grpNew->Controls->Add(this->nudNewMax);
			this->grpNew->Controls->Add(this->btnAddAssessment);
			this->grpNew->Location = System::Drawing::Point(520, 10);
			this->grpNew->Name = L"grpNew";
			this->grpNew->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->grpNew->Size = System::Drawing::Size(300, 115);
			this->grpNew->TabIndex = 3;
			this->grpNew->TabStop = false;
			this->grpNew->Text = L"New assessment";
			this->lblNewTitle->AutoSize = true;
			this->lblNewTitle->Location = System::Drawing::Point(10, 30);
			this->lblNewTitle->Name = L"lblNewTitle";
			this->lblNewTitle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblNewTitle->Text = L"Title:";
			this->txtNewTitle->Location = System::Drawing::Point(90, 27);
			this->txtNewTitle->MaxLength = 100;
			this->txtNewTitle->Name = L"txtNewTitle";
			this->txtNewTitle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtNewTitle->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtNewTitle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtNewTitle->Size = System::Drawing::Size(195, 24);
			this->txtNewTitle->TabIndex = 0;
			this->lblNewMax->AutoSize = true;
			this->lblNewMax->Location = System::Drawing::Point(10, 70);
			this->lblNewMax->Name = L"lblNewMax";
			this->lblNewMax->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblNewMax->Text = L"Out of:";
			this->nudNewMax->Location = System::Drawing::Point(90, 67);
			this->nudNewMax->Maximum = System::Decimal(1000);
			this->nudNewMax->Minimum = System::Decimal(1);
			this->nudNewMax->Name = L"nudNewMax";
			this->nudNewMax->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudNewMax->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudNewMax->Size = System::Drawing::Size(80, 24);
			this->nudNewMax->TabIndex = 1;
			this->nudNewMax->Value = System::Decimal(20);
			this->btnAddAssessment->Location = System::Drawing::Point(185, 63);
			this->btnAddAssessment->Name = L"btnAddAssessment";
			this->btnAddAssessment->BackColor = System::Drawing::Color::White;
			this->btnAddAssessment->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnAddAssessment->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnAddAssessment->FlatAppearance->BorderSize = 1;
			this->btnAddAssessment->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnAddAssessment->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnAddAssessment->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnAddAssessment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnAddAssessment->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnAddAssessment->UseVisualStyleBackColor = false;
			this->btnAddAssessment->Size = System::Drawing::Size(100, 32);
			this->btnAddAssessment->TabIndex = 2;
			this->btnAddAssessment->Text = L"+ &Add";
			this->btnAddAssessment->Click += gcnew System::EventHandler(this, &frmScoreEntry::btnAddAssessment_Click);
			//
			// dgvScores (editable: Score and Feedback only)
			//
			this->dgvScores->AllowUserToAddRows = false;
			this->dgvScores->AllowUserToDeleteRows = false;
			this->dgvScores->Columns->AddRange(gcnew cli::array<System::Windows::Forms::DataGridViewColumn^>(5) {
				this->colEnrollmentId, this->colStudentId, this->colName, this->colScore, this->colFeedback
			});
			this->dgvScores->Location = System::Drawing::Point(25, 140);
			this->dgvScores->Name = L"dgvScores";
			this->dgvScores->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvScoresAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvScores->AlternatingRowsDefaultCellStyle = dgvScoresAltStyle;
			this->dgvScores->BackgroundColor = System::Drawing::Color::White;
			this->dgvScores->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvScores->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvScores->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvScoresHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvScoresHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvScoresHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvScoresHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvScoresHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvScoresHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvScoresHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvScores->ColumnHeadersDefaultCellStyle = dgvScoresHeaderStyle;
			this->dgvScores->ColumnHeadersHeight = 36;
			this->dgvScores->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvScoresCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvScoresCellStyle->BackColor = System::Drawing::Color::White;
			dgvScoresCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvScoresCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvScoresCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvScoresCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvScoresCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvScoresCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvScores->DefaultCellStyle = dgvScoresCellStyle;
			this->dgvScores->EnableHeadersVisualStyles = false;
			this->dgvScores->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvScores->RowTemplate->Height = 30;
			this->dgvScores->RowHeadersVisible = false;
			this->dgvScores->Size = System::Drawing::Size(795, 300);
			this->dgvScores->TabIndex = 4;
			this->dgvScores->CellValidating += gcnew System::Windows::Forms::DataGridViewCellValidatingEventHandler(this, &frmScoreEntry::dgvScores_CellValidating);
			this->colEnrollmentId->Name = L"colEnrollmentId";
			this->colEnrollmentId->Visible = false;
			this->colStudentId->HeaderText = L"Student ID";
			this->colStudentId->Name = L"colStudentId";
			this->colStudentId->ReadOnly = true;
			this->colStudentId->Width = 110;
			this->colName->HeaderText = L"Name";
			this->colName->Name = L"colName";
			this->colName->ReadOnly = true;
			this->colName->Width = 200;
			this->colScore->HeaderText = L"Score";
			this->colScore->Name = L"colScore";
			this->colScore->Width = 80;
			this->colFeedback->AutoSizeMode = System::Windows::Forms::DataGridViewAutoSizeColumnMode::Fill;
			this->colFeedback->HeaderText = L"Feedback to student";
			this->colFeedback->Name = L"colFeedback";
			//
			// bottom strip
			//
			this->lblProgress->AutoSize = true;
			this->lblProgress->Location = System::Drawing::Point(25, 460);
			this->lblProgress->Name = L"lblProgress";
			this->lblProgress->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblProgress->Text = L"0 / 0 graded";
			this->btnDeleteScore->Location = System::Drawing::Point(460, 453);
			this->btnDeleteScore->Name = L"btnDeleteScore";
			this->btnDeleteScore->BackColor = System::Drawing::Color::White;
			this->btnDeleteScore->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnDeleteScore->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDeleteScore->FlatAppearance->BorderSize = 1;
			this->btnDeleteScore->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnDeleteScore->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnDeleteScore->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnDeleteScore->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnDeleteScore->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnDeleteScore->UseVisualStyleBackColor = false;
			this->btnDeleteScore->Size = System::Drawing::Size(130, 34);
			this->btnDeleteScore->TabIndex = 7;
			this->btnDeleteScore->Text = L"&Delete Score";
			this->btnDeleteScore->Click += gcnew System::EventHandler(this, &frmScoreEntry::btnDeleteScore_Click);
			this->btnSave->Location = System::Drawing::Point(600, 453);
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
			this->btnSave->Text = L"&Save Scores";
			this->btnSave->Click += gcnew System::EventHandler(this, &frmScoreEntry::btnSave_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(725, 453);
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
			// frmScoreEntry
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(845, 505);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnDeleteScore);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->lblProgress);
			this->Controls->Add(this->dgvScores);
			this->Controls->Add(this->lblMax);
			this->Controls->Add(this->grpNew);
			this->Controls->Add(this->cboAssessment);
			this->Controls->Add(this->lblAssessment);
			this->Controls->Add(this->cboComponent);
			this->Controls->Add(this->lblComponent);
			this->Controls->Add(this->cboOffering);
			this->Controls->Add(this->lblOffering);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmScoreEntry";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Enter Scores";
			this->grpNew->ResumeLayout(false);
			this->grpNew->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudNewMax))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvScores))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// loading: offering -> components -> assessments -> scores

		void LoadComponents()
		{
			if (!ready || cboOffering->SelectedIndex == -1) return;
			int offeringId = Convert::ToInt32(cboOffering->SelectedValue);
			locked = CourseOffering::Load(offeringId)->GradesPublished;
			cboComponent->DataSource = DatabaseManager::Query(
				"SELECT component_id, CONCAT(name, ' (', TRIM(TRAILING '.00' FROM weight_percent), '%)') AS label "
				"FROM grading_components WHERE offering_id = @o ORDER BY component_id", "@o", offeringId);
			cboComponent->DisplayMember = "label";
			cboComponent->ValueMember = "component_id";
			if (cboComponent->Items->Count == 0) {
				MessageBox::Show("The lecturer has not set the grading scheme for this course yet.",
					"No grading scheme", MessageBoxButtons::OK, MessageBoxIcon::Information);
				cboAssessment->DataSource = nullptr;
				dgvScores->Rows->Clear();
			}
			LoadAssessments();
		}

		void LoadAssessments()
		{
			if (!ready || cboComponent->SelectedIndex == -1) return;
			cboAssessment->DataSource = DatabaseManager::Query(
				"SELECT assessment_id, title, max_score FROM assessments WHERE component_id = @c ORDER BY assessment_id",
				"@c", cboComponent->SelectedValue);
			cboAssessment->DisplayMember = "title";
			cboAssessment->ValueMember = "assessment_id";
			grpNew->Enabled = !locked;
			LoadScores();
		}

		void LoadScores()
		{
			dgvScores->Rows->Clear();
			lblMax->Text = "";
			if (!ready || cboAssessment->SelectedIndex == -1) { UpdateProgress(); return; }

			DataRowView^ a = safe_cast<DataRowView^>(cboAssessment->SelectedItem);
			maxScore = Convert::ToDouble(a["max_score"]);
			lblMax->Text = "out of " + maxScore.ToString("0.##");

			DataTable^ dt = DatabaseManager::Query(
				"SELECT e.enrollment_id, s.student_id, CONCAT(p.first_name, ' ', p.last_name) AS full_name, "
				"       sc.score, sc.feedback "
				"FROM enrollments e JOIN students s ON s.person_id = e.student_id "
				"JOIN people p ON p.person_id = s.person_id "
				"LEFT JOIN assessment_scores sc ON sc.enrollment_id = e.enrollment_id AND sc.assessment_id = @a "
				"WHERE e.offering_id = @o AND e.status IN ('REGISTERED', 'COMPLETED') "
				"ORDER BY p.last_name, p.first_name",
				"@a", cboAssessment->SelectedValue, "@o", cboOffering->SelectedValue);
			for each (DataRow ^ r in dt->Rows)
				dgvScores->Rows->Add(r["enrollment_id"], r["student_id"], r["full_name"],
					r["score"] == DBNull::Value ? "" : Convert::ToDouble(r["score"]).ToString("0.##"),
					DatabaseManager::Str(r["feedback"]));

			dgvScores->ReadOnly = locked;
			btnSave->Enabled = !locked;
			btnDeleteScore->Enabled = !locked;
			UpdateProgress();
		}

		void UpdateProgress()
		{
			int graded = 0;
			for each (DataGridViewRow ^ row in dgvScores->Rows)
				if (row->Cells["colScore"]->Value != nullptr && row->Cells["colScore"]->Value->ToString() != "") graded++;
			lblProgress->Text = graded + " / " + dgvScores->Rows->Count + " graded"
				+ (locked ? "   (grades published - locked)" : "");
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// events

		System::Void cboOffering_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadComponents(); } catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void cboComponent_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadAssessments(); } catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void cboAssessment_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadScores(); } catch (Exception^ ex) { ShowError(ex); }
		}

		// Score must be empty (not graded yet) or a number from 0 to the maximum
		System::Void dgvScores_CellValidating(System::Object^ sender, System::Windows::Forms::DataGridViewCellValidatingEventArgs^ e)
		{
			if (dgvScores->Columns[e->ColumnIndex]->Name != "colScore") return;
			String^ text = e->FormattedValue->ToString()->Trim();
			double score;
			if (text != "" && (!Double::TryParse(text, score) || score < 0 || score > maxScore)) {
				dgvScores->Rows[e->RowIndex]->ErrorText = "Score must be between 0 and " + maxScore.ToString("0.##");
				e->Cancel = true;
			}
			else dgvScores->Rows[e->RowIndex]->ErrorText = "";
		}

		System::Void btnAddAssessment_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (cboComponent->SelectedIndex == -1 || txtNewTitle->Text->Trim() == "") {
				MessageBox::Show("Choose a component and type a title (e.g. Quiz 3).", "Missing data");
				return;
			}
			try {
				DatabaseManager::Execute(
					"INSERT INTO assessments (component_id, title, max_score) VALUES (@c, @t, @m)",
					"@c", cboComponent->SelectedValue, "@t", txtNewTitle->Text->Trim(), "@m", nudNewMax->Value);
				txtNewTitle->Clear();
				LoadAssessments();
				// jump to the new one
				cboAssessment->SelectedIndex = cboAssessment->Items->Count - 1;
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// Insert new scores and overwrite changed ones, in one transaction
		System::Void btnDeleteScore_Click(System::Object^ sender, System::EventArgs^ e)
		{
			DataGridViewRow^ row = dgvScores->CurrentRow;
			if (row == nullptr || cboAssessment->SelectedIndex == -1) return;
			Object^ v = row->Cells["colScore"]->Value;
			if (v == nullptr || v->ToString()->Trim() == "") { MessageBox::Show("This student has no score to delete.", "Nothing to delete"); return; }
			if (MessageBox::Show("Delete " + row->Cells["colName"]->Value->ToString() + "'s score for "
				+ cboAssessment->Text + "?", "Delete score", MessageBoxButtons::YesNo, MessageBoxIcon::Warning)
				!= System::Windows::Forms::DialogResult::Yes) return;
			try {
				DatabaseManager::Execute("DELETE FROM assessment_scores WHERE enrollment_id = @e AND assessment_id = @a",
					"@e", row->Cells["colEnrollmentId"]->Value, "@a", cboAssessment->SelectedValue);
				LoadScores();
			}
			catch (Exception^ ex) {
				if (DatabaseManager::IsForeignKeyError(ex))
					MessageBox::Show("This score has a grade review request, so it cannot be deleted.", "In use",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
				else ShowError(ex);
			}
		}

		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (cboAssessment->SelectedIndex == -1) return;
			// a cell still has an invalid value
			if (!dgvScores->EndEdit()) return;
			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				for each (DataGridViewRow ^ row in dgvScores->Rows) {
					Object^ v = row->Cells["colScore"]->Value;
					// not graded yet
					if (v == nullptr || v->ToString()->Trim() == "") continue;
					Object^ fb = row->Cells["colFeedback"]->Value;
					DatabaseManager::Execute(tx,
						"INSERT INTO assessment_scores (enrollment_id, assessment_id, score, feedback, graded_by) "
						"VALUES (@e, @a, @s, @f, @by) "
						"ON DUPLICATE KEY UPDATE score = VALUES(score), feedback = VALUES(feedback), "
						"graded_by = VALUES(graded_by), graded_at = NOW()",
						"@e", row->Cells["colEnrollmentId"]->Value, "@a", cboAssessment->SelectedValue,
						"@s", Convert::ToDouble(v->ToString()),
						"@f", DatabaseManager::NullIfEmpty(fb == nullptr ? "" : fb->ToString()),
						"@by", faculty->PersonId);
				}
				tx->Commit();
				MessageBox::Show("Scores saved.", "Saved");
				LoadScores();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}
	};
}
