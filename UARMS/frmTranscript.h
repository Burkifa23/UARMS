#pragma once
// Transcript screen, shared by two kinds of user (polymorphism in the UI)
#include "Student.h"
#include "Staff.h"
#include "Transcript.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Drawing::Printing;

	public ref class frmTranscript : public System::Windows::Forms::Form
	{
	public:
		frmTranscript(Person^ viewer)
		{
			InitializeComponent();
			Student^ student = dynamic_cast<Student^>(viewer);
			// only Admin reaches this screen otherwise
			isRegistry = (student == nullptr);
			lblFind->Visible = isRegistry;
			txtFind->Visible = isRegistry;
			btnFind->Visible = isRegistry;
			btnPrint->Text = isRegistry ? "Print &Official" : "Print &Provisional";
			try {
				if (!isRegistry) ShowTranscript(student->PersonId);
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// The Counselor opens one flagged student's record (read-only, no printing)
		frmTranscript(Counselor^ viewer, int studentPersonId) : frmTranscript(viewer)
		{
			lblFind->Visible = false;
			txtFind->Visible = false;
			btnFind->Visible = false;
			btnPrint->Visible = false;
			try { ShowTranscript(studentPersonId); }
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmTranscript()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		bool isRegistry;
		Transcript^ transcript;
		// filled in BeginPrint, consumed page by page
		List<cli::array<String^>^>^ printLines;
		int nextLine;

		System::Windows::Forms::Label^ lblFind;
		System::Windows::Forms::TextBox^ txtFind;
		System::Windows::Forms::Button^ btnFind;
		System::Windows::Forms::Label^ lblStudent;
		System::Windows::Forms::Label^ lblMeta;
		System::Windows::Forms::DataGridView^ dgvTranscript;
		System::Windows::Forms::Label^ lblCgpa;
		System::Windows::Forms::Button^ btnPrint;
		System::Windows::Forms::Button^ btnClose;
		System::Drawing::Printing::PrintDocument^ printDoc;
		System::Windows::Forms::PrintPreviewDialog^ printPreview;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvTranscriptHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvTranscriptCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvTranscriptAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblFind = (gcnew System::Windows::Forms::Label());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->lblMeta = (gcnew System::Windows::Forms::Label());
			this->dgvTranscript = (gcnew System::Windows::Forms::DataGridView());
			this->lblCgpa = (gcnew System::Windows::Forms::Label());
			this->btnPrint = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->printDoc = (gcnew System::Drawing::Printing::PrintDocument());
			this->printPreview = (gcnew System::Windows::Forms::PrintPreviewDialog());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTranscript))->BeginInit();
			this->SuspendLayout();
			//
			// search (Admin only)
			//
			this->lblFind->AutoSize = true;
			this->lblFind->Location = System::Drawing::Point(25, 23);
			this->lblFind->Name = L"lblFind";
			this->lblFind->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblFind->Text = L"Student ID or name:";
			this->txtFind->Location = System::Drawing::Point(180, 20);
			this->txtFind->Name = L"txtFind";
			this->txtFind->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->txtFind->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtFind->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->txtFind->Size = System::Drawing::Size(220, 24);
			this->txtFind->TabIndex = 0;
			this->btnFind->Location = System::Drawing::Point(410, 17);
			this->btnFind->Name = L"btnFind";
			this->btnFind->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnFind->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnFind->FlatAppearance->BorderSize = 0;
			this->btnFind->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnFind->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnFind->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnFind->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnFind->ForeColor = System::Drawing::Color::White;
			this->btnFind->UseVisualStyleBackColor = false;
			this->btnFind->Size = System::Drawing::Size(85, 30);
			this->btnFind->TabIndex = 1;
			this->btnFind->Text = L"&Find";
			this->btnFind->Click += gcnew System::EventHandler(this, &frmTranscript::btnFind_Click);
			//
			// student header
			//
			this->lblStudent->AutoSize = true;
			this->lblStudent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold));
			this->lblStudent->Location = System::Drawing::Point(25, 60);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblStudent->Text = L"";
			this->lblMeta->AutoSize = true;
			this->lblMeta->ForeColor = System::Drawing::Color::DimGray;
			this->lblMeta->Location = System::Drawing::Point(27, 90);
			this->lblMeta->Name = L"lblMeta";
			this->lblMeta->Text = L"";
			//
			// dgvTranscript
			//
			this->dgvTranscript->AllowUserToAddRows = false;
			this->dgvTranscript->AllowUserToDeleteRows = false;
			this->dgvTranscript->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvTranscript->Location = System::Drawing::Point(25, 120);
			this->dgvTranscript->Name = L"dgvTranscript";
			this->dgvTranscript->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvTranscriptAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvTranscript->AlternatingRowsDefaultCellStyle = dgvTranscriptAltStyle;
			this->dgvTranscript->BackgroundColor = System::Drawing::Color::White;
			this->dgvTranscript->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvTranscript->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvTranscript->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvTranscriptHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvTranscriptHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvTranscriptHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvTranscriptHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvTranscriptHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvTranscriptHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvTranscriptHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvTranscript->ColumnHeadersDefaultCellStyle = dgvTranscriptHeaderStyle;
			this->dgvTranscript->ColumnHeadersHeight = 36;
			this->dgvTranscript->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvTranscriptCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvTranscriptCellStyle->BackColor = System::Drawing::Color::White;
			dgvTranscriptCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvTranscriptCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvTranscriptCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvTranscriptCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvTranscriptCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvTranscriptCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvTranscript->DefaultCellStyle = dgvTranscriptCellStyle;
			this->dgvTranscript->EnableHeadersVisualStyles = false;
			this->dgvTranscript->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvTranscript->RowTemplate->Height = 30;
			this->dgvTranscript->ReadOnly = true;
			this->dgvTranscript->RowHeadersVisible = false;
			this->dgvTranscript->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvTranscript->Size = System::Drawing::Size(760, 300);
			this->dgvTranscript->TabIndex = 2;
			//
			// lblCgpa / buttons
			//
			this->lblCgpa->AutoSize = true;
			this->lblCgpa->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
			this->lblCgpa->Location = System::Drawing::Point(25, 435);
			this->lblCgpa->Name = L"lblCgpa";
			this->lblCgpa->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCgpa->Text = L"";
			this->btnPrint->Location = System::Drawing::Point(470, 430);
			this->btnPrint->Name = L"btnPrint";
			this->btnPrint->BackColor = System::Drawing::Color::White;
			this->btnPrint->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnPrint->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnPrint->FlatAppearance->BorderSize = 1;
			this->btnPrint->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnPrint->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnPrint->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnPrint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnPrint->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnPrint->UseVisualStyleBackColor = false;
			this->btnPrint->Size = System::Drawing::Size(190, 34);
			this->btnPrint->TabIndex = 3;
			this->btnPrint->Text = L"&Print";
			this->btnPrint->Click += gcnew System::EventHandler(this, &frmTranscript::btnPrint_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(690, 430);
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
			// printDoc / printPreview (Toolbox > Printing; they sit in the component tray)
			//
			this->printDoc->BeginPrint += gcnew System::Drawing::Printing::PrintEventHandler(this, &frmTranscript::printDoc_BeginPrint);
			this->printDoc->PrintPage += gcnew System::Drawing::Printing::PrintPageEventHandler(this, &frmTranscript::printDoc_PrintPage);
			this->printPreview->Document = this->printDoc;
			this->printPreview->Name = L"printPreview";
			this->printPreview->Visible = false;
			//
			// frmTranscript
			//
			this->AcceptButton = this->btnFind;
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(810, 480);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnPrint);
			this->Controls->Add(this->lblCgpa);
			this->Controls->Add(this->dgvTranscript);
			this->Controls->Add(this->lblMeta);
			this->Controls->Add(this->lblStudent);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->lblFind);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmTranscript";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Academic History & Transcript";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTranscript))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void ShowTranscript(int personId)
		{
			transcript = Transcript::Load(personId, !isRegistry);
			lblStudent->Text = transcript->FullName + "  (" + transcript->StudentId + ")";
			lblMeta->Text = transcript->Programme + "  -  Class of " + transcript->YearGroup;

			// grid: one row per course + term GPA in its own column
			DataTable^ view = transcript->Courses->Copy();
			view->Columns->Add("Term GPA", double::typeid);
			for each (DataRow ^ r in view->Rows)
				r["Term GPA"] = transcript->CalculateGPA(Convert::ToInt32(r["term_id"]));
			dgvTranscript->DataSource = view;
			dgvTranscript->Columns["term_id"]->Visible = false;
			dgvTranscript->Columns["term"]->HeaderText = "Term";
			dgvTranscript->Columns["course_code"]->HeaderText = "Code";
			dgvTranscript->Columns["title"]->HeaderText = "Title";
			dgvTranscript->Columns["credits"]->HeaderText = "Credits";
			dgvTranscript->Columns["letter_grade"]->HeaderText = "Grade";
			dgvTranscript->Columns["grade_point"]->HeaderText = "Points";

			lblCgpa->Text = "CGPA: " + transcript->CalculateCGPA().ToString("0.00")
				+ "     Credits earned: " + transcript->GetCreditsEarned().ToString("0.0");
		}

		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// Exact student ID first, otherwise a name search that must match one student
		System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e)
		{
			String^ text = txtFind->Text->Trim();
			if (text == "") return;
			try {
				DataTable^ found = DatabaseManager::Query(
					"SELECT s.person_id FROM students s JOIN people p ON p.person_id = s.person_id "
					"WHERE s.student_id = @t OR CONCAT(p.first_name, ' ', p.last_name) LIKE @like LIMIT 2",
					"@t", text, "@like", "%" + text + "%");
				if (found->Rows->Count == 0)
					MessageBox::Show("No student matches '" + text + "'.", "Not found");
				else if (found->Rows->Count > 1)
					MessageBox::Show("More than one student matches. Type the full student ID.", "Be more specific");
				else {
					DataRow^ match = found->Rows[0];
					ShowTranscript(Convert::ToInt32(match[0]));
				}
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnPrint_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (transcript == nullptr) { MessageBox::Show("Find a student first.", "No transcript"); return; }
			printPreview->WindowState = FormWindowState::Maximized;
			printPreview->ShowDialog();
		}

		// printing

		// Turn the transcript into printable lines: {code, title, credits, grade, points}
		System::Void printDoc_BeginPrint(System::Object^ sender, System::Drawing::Printing::PrintEventArgs^ e)
		{
			printLines = gcnew List<cli::array<String^>^>();
			for each (int termId in transcript->GetTermIds()) {
				String^ termName = nullptr;
				for each (DataRow ^ r in transcript->Courses->Rows) {
					if (Convert::ToInt32(r["term_id"]) != termId) continue;
					if (termName == nullptr) {
						termName = r["term"]->ToString();
						printLines->Add(gcnew cli::array<String^>{ "#", termName });
					}
					printLines->Add(gcnew cli::array<String^>{ r["course_code"]->ToString(), r["title"]->ToString(),
						Convert::ToDouble(r["credits"]).ToString("0.0"), r["letter_grade"]->ToString(),
						Convert::ToDouble(r["grade_point"]).ToString("0.00") });
				}
				printLines->Add(gcnew cli::array<String^>{ "", "Term GPA: " + transcript->CalculateGPA(termId).ToString("0.00") });
				printLines->Add(gcnew cli::array<String^>{ "" });
			}
			nextLine = 0;
		}

		System::Void printDoc_PrintPage(System::Object^ sender, System::Drawing::Printing::PrintPageEventArgs^ e)
		{
			Graphics^ g = e->Graphics;
			System::Drawing::Font^ titleFont = gcnew System::Drawing::Font("Arial", 16, FontStyle::Bold);
			System::Drawing::Font^ boldFont = gcnew System::Drawing::Font("Arial", 10, FontStyle::Bold);
			System::Drawing::Font^ font = gcnew System::Drawing::Font("Arial", 10);
			float left = (float)e->MarginBounds.Left, y = (float)e->MarginBounds.Top;
			// keep room for the footer
			float bottom = (float)e->MarginBounds.Bottom - 90;
			float lineHeight = font->GetHeight(g) + 4;
			cli::array<float>^ x = { left, left + 80, left + 450, left + 520, left + 590 };

			// header on every page
			g->DrawString("UARMS - University Academic Record Management System", boldFont, Brushes::Gray, left, y);
			y += lineHeight;
			g->DrawString(transcript->Provisional ? "UNOFFICIAL TRANSCRIPT" : "OFFICIAL TRANSCRIPT", titleFont, Brushes::Black, left, y);
			y += titleFont->GetHeight(g) + 6;
			g->DrawString("Name: " + transcript->FullName + "     Student ID: " + transcript->StudentId, font, Brushes::Black, left, y);
			y += lineHeight;
			g->DrawString("Programme: " + transcript->Programme + "     Class of " + transcript->YearGroup, font, Brushes::Black, left, y);
			y += lineHeight * 1.5f;
			cli::array<String^>^ heads = { "Code", "Title", "Credits", "Grade", "Points" };
			for (int i = 0; i < heads->Length; i++) g->DrawString(heads[i], boldFont, Brushes::Black, x[i], y);
			y += lineHeight;
			g->DrawLine(Pens::Black, left, y, (float)e->MarginBounds.Right, y);
			y += 4;

			// as many lines as fit on this page
			while (nextLine < printLines->Count && y < bottom) {
				cli::array<String^>^ line = printLines[nextLine++];
				if (line[0] == "#") g->DrawString(line[1], boldFont, Brushes::Black, left, y);
				else
					for (int i = 0; i < line->Length; i++)
						g->DrawString(line[i], font, Brushes::Black, x[i], y);
				y += lineHeight;
			}

			e->HasMorePages = nextLine < printLines->Count;
			// footer on the last page
			if (!e->HasMorePages) {
				y += lineHeight;
				g->DrawString("CGPA: " + transcript->CalculateCGPA().ToString("0.00") + "     Credits earned: "
					+ transcript->GetCreditsEarned().ToString("0.0"), boldFont, Brushes::Black, left, y);
				y += lineHeight * 2;
				if (!transcript->Provisional) {
					g->DrawString("______________________________", font, Brushes::Black, left, y);
					g->DrawString("Registrar", font, Brushes::Black, left, y + lineHeight);
				}
				g->DrawString("Issued: " + DateTime::Today.ToString("dd MMMM yyyy"), font, Brushes::Black, left + 400, y + lineHeight);
			}

			// big grey diagonal watermark on the student's own copy
			if (transcript->Provisional) {
				g->TranslateTransform((float)e->PageBounds.Width / 2, (float)e->PageBounds.Height / 2);
				g->RotateTransform(-45);
				System::Drawing::Font^ mark = gcnew System::Drawing::Font("Arial", 60, FontStyle::Bold);
				SolidBrush^ grey = gcnew SolidBrush(Color::FromArgb(60, 128, 128, 128));
				SizeF size = g->MeasureString("PROVISIONAL", mark);
				g->DrawString("PROVISIONAL", mark, grey, -size.Width / 2, -size.Height / 2);
				g->ResetTransform();
			}
		}
	};
}
