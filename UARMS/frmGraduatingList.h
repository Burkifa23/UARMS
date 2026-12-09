#pragma once
// Graduating List: who can graduate, with name, CGPA and class
#include "GraduatingList.h"
#include "CsvExport.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Drawing::Printing;

	public ref class frmGraduatingList : public System::Windows::Forms::Form
	{
	public:
		frmGraduatingList(void)
		{
			InitializeComponent();
			try {
				DataTable^ progs = DatabaseManager::Query(
					"SELECT programme_id, CONCAT(code, ' - ', name) AS label FROM programmes ORDER BY code");
				// first choice: every programme
				DataRow^ all = progs->NewRow();
				// 0 = no filter (see GraduatingList::Generate)
				int allProgrammes = 0;
				all["programme_id"] = allProgrammes;
				all["label"] = "(All programmes)";
				progs->Rows->InsertAt(all, 0);
				cboProgramme->DataSource = progs;
				cboProgramme->DisplayMember = "label";
				cboProgramme->ValueMember = "programme_id";
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmGraduatingList()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		GraduatingList^ list;
		DataTable^ printTable;
		int nextRow;

		System::Windows::Forms::Label^ lblYear;
		System::Windows::Forms::NumericUpDown^ nudYearGroup;
		System::Windows::Forms::Label^ lblProgramme;
		System::Windows::Forms::ComboBox^ cboProgramme;
		System::Windows::Forms::Button^ btnGenerate;
		System::Windows::Forms::Label^ lblCounts;
		System::Windows::Forms::TabControl^ tabResults;
		System::Windows::Forms::TabPage^ tabQualified;
		System::Windows::Forms::TabPage^ tabNotQualified;
		System::Windows::Forms::DataGridView^ dgvQualified;
		System::Windows::Forms::DataGridView^ dgvNotQualified;
		System::Windows::Forms::Button^ btnPrint;
		System::Windows::Forms::Button^ btnExportCsv;
		System::Windows::Forms::Button^ btnClose;
		System::Drawing::Printing::PrintDocument^ printDoc;
		System::Windows::Forms::PrintPreviewDialog^ printPreview;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvQualifiedHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvQualifiedCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvQualifiedAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvNotQualifiedHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvNotQualifiedCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvNotQualifiedAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblYear = (gcnew System::Windows::Forms::Label());
			this->nudYearGroup = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->btnGenerate = (gcnew System::Windows::Forms::Button());
			this->lblCounts = (gcnew System::Windows::Forms::Label());
			this->tabResults = (gcnew System::Windows::Forms::TabControl());
			this->tabQualified = (gcnew System::Windows::Forms::TabPage());
			this->tabNotQualified = (gcnew System::Windows::Forms::TabPage());
			this->dgvQualified = (gcnew System::Windows::Forms::DataGridView());
			this->dgvNotQualified = (gcnew System::Windows::Forms::DataGridView());
			this->btnPrint = (gcnew System::Windows::Forms::Button());
			this->btnExportCsv = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->printDoc = (gcnew System::Drawing::Printing::PrintDocument());
			this->printPreview = (gcnew System::Windows::Forms::PrintPreviewDialog());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudYearGroup))->BeginInit();
			this->tabResults->SuspendLayout();
			this->tabQualified->SuspendLayout();
			this->tabNotQualified->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvQualified))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvNotQualified))->BeginInit();
			this->SuspendLayout();
			//
			// filters
			//
			this->lblYear->AutoSize = true;
			this->lblYear->Location = System::Drawing::Point(25, 23);
			this->lblYear->Name = L"lblYear";
			this->lblYear->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblYear->Text = L"Class of:";
			this->nudYearGroup->Location = System::Drawing::Point(100, 20);
			this->nudYearGroup->Maximum = System::Decimal(2040);
			this->nudYearGroup->Minimum = System::Decimal(2020);
			this->nudYearGroup->Name = L"nudYearGroup";
			this->nudYearGroup->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			this->nudYearGroup->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->nudYearGroup->Size = System::Drawing::Size(80, 24);
			this->nudYearGroup->TabIndex = 0;
			this->nudYearGroup->Value = System::Decimal(2030);
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Location = System::Drawing::Point(205, 23);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblProgramme->Text = L"Programme:";
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Location = System::Drawing::Point(300, 20);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->cboProgramme->Size = System::Drawing::Size(320, 26);
			this->cboProgramme->TabIndex = 1;
			this->btnGenerate->Location = System::Drawing::Point(640, 16);
			this->btnGenerate->Name = L"btnGenerate";
			this->btnGenerate->BackColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnGenerate->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnGenerate->FlatAppearance->BorderSize = 0;
			this->btnGenerate->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(96, 0, 24);
			this->btnGenerate->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(153, 20, 52);
			this->btnGenerate->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnGenerate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnGenerate->ForeColor = System::Drawing::Color::White;
			this->btnGenerate->UseVisualStyleBackColor = false;
			this->btnGenerate->Size = System::Drawing::Size(150, 34);
			this->btnGenerate->TabIndex = 2;
			this->btnGenerate->Text = L"&Generate List";
			this->btnGenerate->Click += gcnew System::EventHandler(this, &frmGraduatingList::btnGenerate_Click);
			this->lblCounts->AutoSize = true;
			this->lblCounts->Location = System::Drawing::Point(25, 62);
			this->lblCounts->Name = L"lblCounts";
			this->lblCounts->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblCounts->Text = L"";
			//
			// tabResults
			//
			this->tabResults->Controls->Add(this->tabQualified);
			this->tabResults->Controls->Add(this->tabNotQualified);
			this->tabResults->Location = System::Drawing::Point(25, 95);
			this->tabResults->Name = L"tabResults";
			this->tabResults->SelectedIndex = 0;
			this->tabResults->Size = System::Drawing::Size(765, 330);
			this->tabResults->TabIndex = 3;
			this->tabQualified->Controls->Add(this->dgvQualified);
			this->tabQualified->Name = L"tabQualified";
			this->tabQualified->BackColor = System::Drawing::Color::White;
			this->tabQualified->Text = L"Qualified";
			this->tabNotQualified->Controls->Add(this->dgvNotQualified);
			this->tabNotQualified->Name = L"tabNotQualified";
			this->tabNotQualified->BackColor = System::Drawing::Color::White;
			this->tabNotQualified->Text = L"Not qualified";
			this->dgvQualified->AllowUserToAddRows = false;
			this->dgvQualified->AllowUserToDeleteRows = false;
			this->dgvQualified->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvQualified->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dgvQualified->Name = L"dgvQualified";
			this->dgvQualified->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvQualifiedAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvQualified->AlternatingRowsDefaultCellStyle = dgvQualifiedAltStyle;
			this->dgvQualified->BackgroundColor = System::Drawing::Color::White;
			this->dgvQualified->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvQualified->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvQualified->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvQualifiedHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvQualifiedHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvQualifiedHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvQualifiedHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvQualifiedHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvQualifiedHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvQualifiedHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvQualified->ColumnHeadersDefaultCellStyle = dgvQualifiedHeaderStyle;
			this->dgvQualified->ColumnHeadersHeight = 36;
			this->dgvQualified->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvQualifiedCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvQualifiedCellStyle->BackColor = System::Drawing::Color::White;
			dgvQualifiedCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvQualifiedCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvQualifiedCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvQualifiedCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvQualifiedCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvQualifiedCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvQualified->DefaultCellStyle = dgvQualifiedCellStyle;
			this->dgvQualified->EnableHeadersVisualStyles = false;
			this->dgvQualified->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvQualified->RowTemplate->Height = 30;
			this->dgvQualified->ReadOnly = true;
			this->dgvQualified->RowHeadersVisible = false;
			this->dgvQualified->TabIndex = 0;
			this->dgvNotQualified->AllowUserToAddRows = false;
			this->dgvNotQualified->AllowUserToDeleteRows = false;
			this->dgvNotQualified->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvNotQualified->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dgvNotQualified->Name = L"dgvNotQualified";
			this->dgvNotQualified->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvNotQualifiedAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvNotQualified->AlternatingRowsDefaultCellStyle = dgvNotQualifiedAltStyle;
			this->dgvNotQualified->BackgroundColor = System::Drawing::Color::White;
			this->dgvNotQualified->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvNotQualified->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvNotQualified->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvNotQualifiedHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvNotQualifiedHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvNotQualifiedHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvNotQualifiedHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvNotQualifiedHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvNotQualifiedHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvNotQualifiedHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvNotQualified->ColumnHeadersDefaultCellStyle = dgvNotQualifiedHeaderStyle;
			this->dgvNotQualified->ColumnHeadersHeight = 36;
			this->dgvNotQualified->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvNotQualifiedCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvNotQualifiedCellStyle->BackColor = System::Drawing::Color::White;
			dgvNotQualifiedCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvNotQualifiedCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvNotQualifiedCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvNotQualifiedCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvNotQualifiedCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvNotQualifiedCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvNotQualified->DefaultCellStyle = dgvNotQualifiedCellStyle;
			this->dgvNotQualified->EnableHeadersVisualStyles = false;
			this->dgvNotQualified->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvNotQualified->RowTemplate->Height = 30;
			this->dgvNotQualified->ReadOnly = true;
			this->dgvNotQualified->RowHeadersVisible = false;
			this->dgvNotQualified->TabIndex = 0;
			//
			// buttons
			//
			this->btnPrint->Location = System::Drawing::Point(25, 440);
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
			this->btnPrint->Size = System::Drawing::Size(120, 34);
			this->btnPrint->TabIndex = 4;
			this->btnPrint->Text = L"&Print";
			this->btnPrint->Click += gcnew System::EventHandler(this, &frmGraduatingList::btnPrint_Click);
			this->btnExportCsv->Location = System::Drawing::Point(155, 440);
			this->btnExportCsv->Name = L"btnExportCsv";
			this->btnExportCsv->BackColor = System::Drawing::Color::White;
			this->btnExportCsv->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnExportCsv->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnExportCsv->FlatAppearance->BorderSize = 1;
			this->btnExportCsv->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnExportCsv->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnExportCsv->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnExportCsv->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnExportCsv->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnExportCsv->UseVisualStyleBackColor = false;
			this->btnExportCsv->Size = System::Drawing::Size(130, 34);
			this->btnExportCsv->TabIndex = 5;
			this->btnExportCsv->Text = L"&Export CSV";
			this->btnExportCsv->Click += gcnew System::EventHandler(this, &frmGraduatingList::btnExportCsv_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(695, 440);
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
			// printing
			//
			this->printDoc->BeginPrint += gcnew System::Drawing::Printing::PrintEventHandler(this, &frmGraduatingList::printDoc_BeginPrint);
			this->printDoc->PrintPage += gcnew System::Drawing::Printing::PrintPageEventHandler(this, &frmGraduatingList::printDoc_PrintPage);
			this->printPreview->Document = this->printDoc;
			this->printPreview->Name = L"printPreview";
			this->printPreview->Visible = false;
			//
			// frmGraduatingList
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(815, 490);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnExportCsv);
			this->Controls->Add(this->btnPrint);
			this->Controls->Add(this->tabResults);
			this->Controls->Add(this->lblCounts);
			this->Controls->Add(this->btnGenerate);
			this->Controls->Add(this->cboProgramme);
			this->Controls->Add(this->lblProgramme);
			this->Controls->Add(this->nudYearGroup);
			this->Controls->Add(this->lblYear);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmGraduatingList";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Graduating List";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudYearGroup))->EndInit();
			this->tabResults->ResumeLayout(false);
			this->tabQualified->ResumeLayout(false);
			this->tabNotQualified->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvQualified))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvNotQualified))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		void ShowError(Exception^ ex)
		{
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		System::Void btnGenerate_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try {
				list = gcnew GraduatingList(Convert::ToInt32(nudYearGroup->Value),
					Convert::ToInt32(cboProgramme->SelectedValue));
				list->Generate();
				dgvQualified->DataSource = list->ToTable(true);
				dgvNotQualified->DataSource = list->ToTable(false);
				dgvQualified->Columns["CGPA"]->DefaultCellStyle->Format = "0.00";
				dgvNotQualified->Columns["CGPA"]->DefaultCellStyle->Format = "0.00";

				lblCounts->Text =
					"First: " + list->CountQualified(DegreeClass::FIRST_CLASS) +
					"   2nd Upper: " + list->CountQualified(DegreeClass::SECOND_CLASS_UPPER) +
					"   2nd Lower: " + list->CountQualified(DegreeClass::SECOND_CLASS_LOWER) +
					"   Third: " + list->CountQualified(DegreeClass::THIRD_CLASS) +
					"   Pass: " + list->CountQualified(DegreeClass::PASS) +
					"   Not qualified: " + list->CountNotQualified();
				tabQualified->Text = "Qualified (" + dgvQualified->Rows->Count + ")";
				tabNotQualified->Text = "Not qualified (" + list->CountNotQualified() + ")";
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		System::Void btnExportCsv_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (list == nullptr) { MessageBox::Show("Generate the list first.", "No list"); return; }
			if (CsvExport::SaveWithDialog(list->ToTable(true), "graduating_list_" + list->YearGroup + ".csv"))
				MessageBox::Show("Saved.", "Export");
		}

		System::Void btnPrint_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (list == nullptr) { MessageBox::Show("Generate the list first.", "No list"); return; }
			printPreview->WindowState = FormWindowState::Maximized;
			printPreview->ShowDialog();
		}

		System::Void printDoc_BeginPrint(System::Object^ sender, System::Drawing::Printing::PrintEventArgs^ e)
		{
			printTable = list->ToTable(true);
			nextRow = 0;
		}

		// Prints the qualified students, as many rows per page as fit
		System::Void printDoc_PrintPage(System::Object^ sender, System::Drawing::Printing::PrintPageEventArgs^ e)
		{
			Graphics^ g = e->Graphics;
			System::Drawing::Font^ titleFont = gcnew System::Drawing::Font("Arial", 15, FontStyle::Bold);
			System::Drawing::Font^ boldFont = gcnew System::Drawing::Font("Arial", 10, FontStyle::Bold);
			System::Drawing::Font^ font = gcnew System::Drawing::Font("Arial", 10);
			float left = (float)e->MarginBounds.Left, y = (float)e->MarginBounds.Top;
			float lineHeight = font->GetHeight(g) + 4;
			cli::array<float>^ x = { left, left + 35, left + 130, left + 330, left + 520, left + 575 };

			g->DrawString("Graduating List - Class of " + list->YearGroup, titleFont, Brushes::Black, left, y);
			y += titleFont->GetHeight(g) + 4;
			g->DrawString(cboProgramme->Text + "     Printed " + DateTime::Today.ToString("dd MMM yyyy"), font, Brushes::Gray, left, y);
			y += lineHeight * 1.5f;
			for (int c = 0; c < printTable->Columns->Count; c++)
				g->DrawString(printTable->Columns[c]->ColumnName, boldFont, Brushes::Black, x[c], y);
			y += lineHeight;
			g->DrawLine(Pens::Black, left, y, (float)e->MarginBounds.Right, y);
			y += 4;

			while (nextRow < printTable->Rows->Count && y < e->MarginBounds.Bottom - lineHeight) {
				DataRow^ r = printTable->Rows[nextRow++];
				for (int c = 0; c < printTable->Columns->Count; c++) {
					String^ text = c == 4 ? Convert::ToDouble(r[c]).ToString("0.00") : r[c]->ToString();
					g->DrawString(text, font, Brushes::Black, x[c], y);
				}
				y += lineHeight;
			}
			e->HasMorePages = nextRow < printTable->Rows->Count;
		}
	};
}
