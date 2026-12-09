#pragma once
// Compute & Publish Final Grades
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

	public ref class frmFinalGrades : public System::Windows::Forms::Form
	{
	public:
		frmFinalGrades(Lecturer^ lecturer)
		{
			InitializeComponent();
			try {
				DataTable^ offerings = lecturer->GetAssignedOfferings();
				offerings->Columns->Add("label", String::typeid, "course_code + ' ' + section + '  (' + term + ')'");
				cboOffering->DataSource = offerings;
				cboOffering->DisplayMember = "label";
				cboOffering->ValueMember = "offering_id";
				ready = true;
				LoadOffering();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmFinalGrades()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		bool ready = false;
		CourseOffering^ offering;
		// computed grades waiting to be published
		DataTable^ results;

		System::Windows::Forms::Label^ lblOffering;
		System::Windows::Forms::ComboBox^ cboOffering;
		System::Windows::Forms::Label^ lblStatus;
		System::Windows::Forms::DataGridView^ dgvFinal;
		System::Windows::Forms::Button^ btnCompute;
		System::Windows::Forms::Button^ btnPublish;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvFinalHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvFinalCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvFinalAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblOffering = (gcnew System::Windows::Forms::Label());
			this->cboOffering = (gcnew System::Windows::Forms::ComboBox());
			this->lblStatus = (gcnew System::Windows::Forms::Label());
			this->dgvFinal = (gcnew System::Windows::Forms::DataGridView());
			this->btnCompute = (gcnew System::Windows::Forms::Button());
			this->btnPublish = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFinal))->BeginInit();
			this->SuspendLayout();
			//
			// lblOffering / cboOffering / lblStatus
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
			this->cboOffering->Size = System::Drawing::Size(380, 26);
			this->cboOffering->TabIndex = 0;
			this->cboOffering->SelectedIndexChanged += gcnew System::EventHandler(this, &frmFinalGrades::cboOffering_SelectedIndexChanged);
			this->lblStatus->AutoSize = true;
			this->lblStatus->Location = System::Drawing::Point(25, 60);
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblStatus->Text = L"";
			//
			// dgvFinal
			//
			this->dgvFinal->AllowUserToAddRows = false;
			this->dgvFinal->AllowUserToDeleteRows = false;
			this->dgvFinal->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvFinal->Location = System::Drawing::Point(25, 90);
			this->dgvFinal->Name = L"dgvFinal";
			this->dgvFinal->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvFinalAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvFinal->AlternatingRowsDefaultCellStyle = dgvFinalAltStyle;
			this->dgvFinal->BackgroundColor = System::Drawing::Color::White;
			this->dgvFinal->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvFinal->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvFinal->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvFinalHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvFinalHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvFinalHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvFinalHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvFinalHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvFinalHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvFinalHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvFinal->ColumnHeadersDefaultCellStyle = dgvFinalHeaderStyle;
			this->dgvFinal->ColumnHeadersHeight = 36;
			this->dgvFinal->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvFinalCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvFinalCellStyle->BackColor = System::Drawing::Color::White;
			dgvFinalCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvFinalCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvFinalCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvFinalCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvFinalCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvFinalCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvFinal->DefaultCellStyle = dgvFinalCellStyle;
			this->dgvFinal->EnableHeadersVisualStyles = false;
			this->dgvFinal->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvFinal->RowTemplate->Height = 30;
			this->dgvFinal->ReadOnly = true;
			this->dgvFinal->RowHeadersVisible = false;
			this->dgvFinal->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvFinal->Size = System::Drawing::Size(720, 300);
			this->dgvFinal->TabIndex = 1;
			//
			// buttons
			//
			this->btnCompute->Location = System::Drawing::Point(25, 405);
			this->btnCompute->Name = L"btnCompute";
			this->btnCompute->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnCompute->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnCompute->FlatAppearance->BorderSize = 0;
			this->btnCompute->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnCompute->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnCompute->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnCompute->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnCompute->ForeColor = System::Drawing::Color::White;
			this->btnCompute->UseVisualStyleBackColor = false;
			this->btnCompute->Size = System::Drawing::Size(150, 34);
			this->btnCompute->TabIndex = 2;
			this->btnCompute->Text = L"&Compute Grades";
			this->btnCompute->Click += gcnew System::EventHandler(this, &frmFinalGrades::btnCompute_Click);
			this->btnPublish->Location = System::Drawing::Point(185, 405);
			this->btnPublish->Name = L"btnPublish";
			this->btnPublish->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnPublish->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnPublish->FlatAppearance->BorderSize = 0;
			this->btnPublish->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnPublish->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnPublish->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnPublish->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnPublish->ForeColor = System::Drawing::Color::White;
			this->btnPublish->UseVisualStyleBackColor = false;
			this->btnPublish->Size = System::Drawing::Size(170, 34);
			this->btnPublish->TabIndex = 3;
			this->btnPublish->Text = L"&Publish && Lock";
			this->btnPublish->Click += gcnew System::EventHandler(this, &frmFinalGrades::btnPublish_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(650, 405);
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
			// frmFinalGrades
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(770, 460);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnPublish);
			this->Controls->Add(this->btnCompute);
			this->Controls->Add(this->dgvFinal);
			this->Controls->Add(this->lblStatus);
			this->Controls->Add(this->cboOffering);
			this->Controls->Add(this->lblOffering);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmFinalGrades";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Compute & Publish Final Grades";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFinal))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// Grid table shared by the "already published" view and the computed preview
		static DataTable^ NewResultTable()
		{
			DataTable^ t = gcnew DataTable();
			t->Columns->Add("EnrollmentId", int::typeid);
			t->Columns->Add("Student ID", String::typeid);
			t->Columns->Add("Name", String::typeid);
			t->Columns->Add("Weighted %", double::typeid);
			t->Columns->Add("Letter", String::typeid);
			t->Columns->Add("Grade Point", double::typeid);
			return t;
		}

		void ShowResults(DataTable^ t)
		{
			dgvFinal->DataSource = t;
			dgvFinal->Columns["EnrollmentId"]->Visible = false;
			// failures in red
			for each (DataGridViewRow ^ row in dgvFinal->Rows)
				if (row->Cells["Letter"]->Value->ToString() == "E")
					row->DefaultCellStyle->ForeColor = Color::Firebrick;
		}

		void LoadOffering()
		{
			if (!ready || cboOffering->SelectedIndex == -1) return;
			offering = CourseOffering::Load(Convert::ToInt32(cboOffering->SelectedValue));
			results = nullptr;
			btnPublish->Enabled = false;

			if (offering->GradesPublished) {
				// show what was published; nothing can be changed any more
				DataTable^ t = NewResultTable();
				for each (DataRow ^ r in offering->GetClassList()->Rows)
					if (r["status"]->ToString() == "COMPLETED")
						t->Rows->Add(r["enrollment_id"], r["student_id"], r["full_name"],
							DatabaseManager::Dbl(r["final_percentage"]), DatabaseManager::Str(r["letter_grade"]),
							DatabaseManager::Dbl(r["grade_point"]));
				ShowResults(t);
				lblStatus->Text = "Grades for " + offering->CourseCode + " are published and locked.";
				lblStatus->ForeColor = Color::DarkGreen;
				btnCompute->Enabled = false;
			}
			else {
				dgvFinal->DataSource = nullptr;
				lblStatus->Text = "Not published yet. Click Compute Grades to preview.";
				lblStatus->ForeColor = Color::DimGray;
				btnCompute->Enabled = true;
			}
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		System::Void cboOffering_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadOffering(); } catch (Exception^ ex) { ShowError(ex); }
		}

		// weighted % -> letter grade -> grade point, for every registered student
		System::Void btnCompute_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try {
				if (!offering->IsGradingSchemeValid()) {
					MessageBox::Show("The grading scheme weights add up to " + offering->GetTotalWeight().ToString("0.##")
						+ "%, not 100%. Fix it in Faculty > Grading Scheme first.", "Grading scheme",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				results = NewResultTable();
				for each (DataRow ^ r in offering->GetClassList()->Rows) {
					if (r["status"]->ToString() != "REGISTERED") continue;
					Enrollment^ enrollment = gcnew Enrollment(Convert::ToInt32(r["enrollment_id"]));
					double percent = enrollment->ComputeFinalPercentage();
					GradeScale^ grade = GradeScale::Lookup(percent);
					results->Rows->Add(enrollment->EnrollmentId, r["student_id"], r["full_name"],
						percent, grade->Letter, grade->GradePoint);
				}
				ShowResults(results);
				lblStatus->Text = results->Rows->Count + " student(s) computed. Check them, then Publish.";
				btnPublish->Enabled = results->Rows->Count > 0;
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// write the grades, lock the enrolments, publish all or nothing
		System::Void btnPublish_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (results == nullptr) return;
			if (MessageBox::Show("Publishing locks all grades for " + offering->CourseCode +
				". Students will see them. Continue?", "Publish grades",
				MessageBoxButtons::YesNo, MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes)
				return;

			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				for each (DataRow ^ r in results->Rows)
					DatabaseManager::Execute(tx,
						"UPDATE enrollments SET final_percentage = @p, letter_grade = @l, grade_point = @g, "
						"status = 'COMPLETED', is_locked = 1 WHERE enrollment_id = @e",
						"@p", r["Weighted %"], "@l", r["Letter"], "@g", r["Grade Point"], "@e", r["EnrollmentId"]);
				DatabaseManager::Execute(tx,
					"UPDATE course_offerings SET grades_published = 1, status = 'CLOSED' WHERE offering_id = @o",
					"@o", offering->OfferingId);
				tx->Commit();
				MessageBox::Show("Grades published.", "Published");
				LoadOffering();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}
	};
}
