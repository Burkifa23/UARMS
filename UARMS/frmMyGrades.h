#pragma once
// My Grades & Feedback: scores per assessment, the lecturer's feedback
#include "Student.h"
#include "frmRequestReview.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class frmMyGrades : public System::Windows::Forms::Form
	{
	public:
		frmMyGrades(Student^ student)
		{
			InitializeComponent();
			this->student = student;
			try {
				cboCourse->DataSource = DatabaseManager::Query(
					"SELECT e.enrollment_id, CONCAT(c.course_code, ' - ', c.title, '  (', t.term_type, ' ', t.academic_year, ')') AS label "
					"FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
					"JOIN courses c ON c.course_id = o.course_id JOIN terms t ON t.term_id = o.term_id "
					"WHERE e.student_id = @s AND e.status IN ('REGISTERED', 'COMPLETED') "
					"ORDER BY t.start_date DESC, c.course_code", "@s", student->PersonId);
				cboCourse->DisplayMember = "label";
				cboCourse->ValueMember = "enrollment_id";
				ready = true;
				LoadScores();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmMyGrades()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		bool ready = false;
		Student^ student;

		System::Windows::Forms::Label^ lblCourse;
		System::Windows::Forms::ComboBox^ cboCourse;
		System::Windows::Forms::Label^ lblSummary;
		System::Windows::Forms::DataGridView^ dgvScores;
		System::Windows::Forms::Label^ lblFeedback;
		System::Windows::Forms::RichTextBox^ rtbFeedback;
		System::Windows::Forms::Button^ btnRequestReview;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvScoresHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvScoresCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvScoresAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblCourse = (gcnew System::Windows::Forms::Label());
			this->cboCourse = (gcnew System::Windows::Forms::ComboBox());
			this->lblSummary = (gcnew System::Windows::Forms::Label());
			this->dgvScores = (gcnew System::Windows::Forms::DataGridView());
			this->lblFeedback = (gcnew System::Windows::Forms::Label());
			this->rtbFeedback = (gcnew System::Windows::Forms::RichTextBox());
			this->btnRequestReview = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvScores))->BeginInit();
			this->SuspendLayout();
			//
			// lblCourse / cboCourse / lblSummary
			//
			this->lblCourse->AutoSize = true;
			this->lblCourse->Location = System::Drawing::Point(25, 23);
			this->lblCourse->Name = L"lblCourse";
			this->lblCourse->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCourse->Text = L"Course:";
			this->cboCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboCourse->Location = System::Drawing::Point(100, 20);
			this->cboCourse->Name = L"cboCourse";
			this->cboCourse->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboCourse->Size = System::Drawing::Size(560, 26);
			this->cboCourse->TabIndex = 0;
			this->cboCourse->SelectedIndexChanged += gcnew System::EventHandler(this, &frmMyGrades::cboCourse_SelectedIndexChanged);
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
			this->lblSummary->Location = System::Drawing::Point(25, 60);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblSummary->Text = L"";
			//
			// dgvScores
			//
			this->dgvScores->AllowUserToAddRows = false;
			this->dgvScores->AllowUserToDeleteRows = false;
			this->dgvScores->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvScores->Location = System::Drawing::Point(25, 95);
			this->dgvScores->MultiSelect = false;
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
			this->dgvScores->ReadOnly = true;
			this->dgvScores->RowHeadersVisible = false;
			this->dgvScores->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvScores->Size = System::Drawing::Size(740, 230);
			this->dgvScores->TabIndex = 1;
			this->dgvScores->SelectionChanged += gcnew System::EventHandler(this, &frmMyGrades::dgvScores_SelectionChanged);
			//
			// lblFeedback / rtbFeedback
			//
			this->lblFeedback->AutoSize = true;
			this->lblFeedback->Location = System::Drawing::Point(25, 340);
			this->lblFeedback->Name = L"lblFeedback";
			this->lblFeedback->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFeedback->Text = L"Lecturer feedback on the selected assessment:";
			this->rtbFeedback->Location = System::Drawing::Point(25, 365);
			this->rtbFeedback->Name = L"rtbFeedback";
			this->rtbFeedback->BackColor = System::Drawing::Color::White;
			this->rtbFeedback->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->rtbFeedback->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->rtbFeedback->ReadOnly = true;
			this->rtbFeedback->Size = System::Drawing::Size(740, 100);
			this->rtbFeedback->TabIndex = 2;
			this->rtbFeedback->Text = L"";
			//
			// btnClose
			//
			this->btnRequestReview->Location = System::Drawing::Point(25, 478);
			this->btnRequestReview->Name = L"btnRequestReview";
			this->btnRequestReview->BackColor = System::Drawing::Color::White;
			this->btnRequestReview->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnRequestReview->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnRequestReview->FlatAppearance->BorderSize = 1;
			this->btnRequestReview->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnRequestReview->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnRequestReview->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnRequestReview->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnRequestReview->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnRequestReview->UseVisualStyleBackColor = false;
			this->btnRequestReview->Size = System::Drawing::Size(200, 34);
			this->btnRequestReview->TabIndex = 4;
			this->btnRequestReview->Text = L"&Request Grade Review";
			this->btnRequestReview->Click += gcnew System::EventHandler(this, &frmMyGrades::btnRequestReview_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(670, 478);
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
			// frmMyGrades
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(790, 530);
			this->Controls->Add(this->btnRequestReview);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->rtbFeedback);
			this->Controls->Add(this->lblFeedback);
			this->Controls->Add(this->dgvScores);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->cboCourse);
			this->Controls->Add(this->lblCourse);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmMyGrades";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"My Grades & Feedback";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvScores))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void LoadScores()
		{
			rtbFeedback->Clear();
			if (!ready || cboCourse->SelectedIndex == -1) {
				lblSummary->Text = "You have no courses yet.";
				return;
			}
			int enrollmentId = Convert::ToInt32(cboCourse->SelectedValue);

			dgvScores->DataSource = DatabaseManager::Query(
				"SELECT gc.name AS Component, a.title AS Assessment, sc.score AS Score, a.max_score AS `Out of`, "
				"       ROUND(sc.score / a.max_score * 100, 1) AS `%`, gc.weight_percent AS `Weight %`, "
				"       sc.feedback AS Feedback, sc.score_id AS ScoreId, "
				"       (SELECT g.status FROM grade_change_requests g WHERE g.score_id = sc.score_id "
				"         ORDER BY g.created_at DESC, g.request_id DESC LIMIT 1) AS Review "
				"FROM enrollments e "
				"JOIN grading_components gc ON gc.offering_id = e.offering_id "
				"JOIN assessments a ON a.component_id = gc.component_id "
				"LEFT JOIN assessment_scores sc ON sc.assessment_id = a.assessment_id AND sc.enrollment_id = e.enrollment_id "
				"WHERE e.enrollment_id = @e ORDER BY gc.component_id, a.assessment_id", "@e", enrollmentId);
			// shown in the box below instead
			dgvScores->Columns["Feedback"]->Visible = false;
			dgvScores->Columns["ScoreId"]->Visible = false;

			// The final grade is only shown once the lecturer has published it
			DataRow^ r = DatabaseManager::Query(
				"SELECT e.final_percentage, e.letter_grade, e.grade_point, o.grades_published "
				"FROM enrollments e JOIN course_offerings o ON o.offering_id = e.offering_id "
				"WHERE e.enrollment_id = @e", "@e", enrollmentId)->Rows[0];
			if (Convert::ToBoolean(r["grades_published"])) {
				lblSummary->Text = "Final grade: " + r["letter_grade"]->ToString() + "  ("
					+ Convert::ToDouble(r["final_percentage"]).ToString("0.00") + "%, grade point "
					+ Convert::ToDouble(r["grade_point"]).ToString("0.0") + ")";
				lblSummary->ForeColor = Color::DarkGreen;
			}
			else {
				lblSummary->Text = "In progress - the final grade appears when the lecturer publishes it.";
				lblSummary->ForeColor = Color::DimGray;
			}
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		System::Void cboCourse_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadScores(); } catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void dgvScores_SelectionChanged(System::Object^ sender, System::EventArgs^ e)
		{
			if (dgvScores->CurrentRow == nullptr) return;
			String^ fb = DatabaseManager::Str(dgvScores->CurrentRow->Cells["Feedback"]->Value);
			rtbFeedback->Text = fb == "" ? "(no feedback for this assessment)" : fb;
		}
		// only for an assessment that already has a score
		System::Void btnRequestReview_Click(System::Object^ sender, System::EventArgs^ e)
		{
			DataGridViewRow^ row = dgvScores->CurrentRow;
			if (row == nullptr || row->Cells["ScoreId"]->Value == DBNull::Value) {
				MessageBox::Show("Select an assessment that has a score first.", "Nothing to review");
				return;
			}
			frmRequestReview dlg(student, Convert::ToInt32(row->Cells["ScoreId"]->Value),
				row->Cells["Assessment"]->Value->ToString(), Convert::ToDouble(row->Cells["Score"]->Value),
				Convert::ToDouble(row->Cells["Out of"]->Value));
			if (dlg.ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
				try { LoadScores(); } catch (Exception^ ex) { ShowError(ex); }
			}
		}
	};
}
