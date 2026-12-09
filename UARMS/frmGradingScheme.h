#pragma once
// Grading Scheme: the flexible rubric for ONE offering
#include "Faculty.h"
#include "Grading.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	public ref class frmGradingScheme : public System::Windows::Forms::Form
	{
	public:
		frmGradingScheme(Lecturer^ lecturer)
		{
			InitializeComponent();
			try {
				DataTable^ offerings = lecturer->GetAssignedOfferings();
				offerings->Columns->Add("label", String::typeid, "course_code + ' ' + section + '  (' + term + ')'");
				cboOffering->DataSource = offerings;
				cboOffering->DisplayMember = "label";
				cboOffering->ValueMember = "offering_id";
				ready = true;
				LoadScheme();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

	protected:
		~frmGradingScheme()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		bool ready = false;
		// component rows deleted in the grid, to delete on Save
		List<int>^ removedIds = gcnew List<int>();

		System::Windows::Forms::Label^ lblOffering;
		System::Windows::Forms::ComboBox^ cboOffering;
		System::Windows::Forms::Label^ lblInfo;
		System::Windows::Forms::DataGridView^ dgvScheme;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colId;
		System::Windows::Forms::DataGridViewComboBoxColumn^ colType;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colName;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colWeight;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colItems;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colDropLowest;
		System::Windows::Forms::Button^ btnAddRow;
		System::Windows::Forms::Button^ btnRemoveRow;
		System::Windows::Forms::Label^ lblTotalWeight;
		System::Windows::Forms::Button^ btnSave;
		System::Windows::Forms::Button^ btnClose;
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dgvSchemeHeaderStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvSchemeCellStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dgvSchemeAltStyle = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->lblOffering = (gcnew System::Windows::Forms::Label());
			this->cboOffering = (gcnew System::Windows::Forms::ComboBox());
			this->lblInfo = (gcnew System::Windows::Forms::Label());
			this->dgvScheme = (gcnew System::Windows::Forms::DataGridView());
			this->colId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colType = (gcnew System::Windows::Forms::DataGridViewComboBoxColumn());
			this->colName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colWeight = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colItems = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colDropLowest = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->btnAddRow = (gcnew System::Windows::Forms::Button());
			this->btnRemoveRow = (gcnew System::Windows::Forms::Button());
			this->lblTotalWeight = (gcnew System::Windows::Forms::Label());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvScheme))->BeginInit();
			this->SuspendLayout();
			//
			// lblOffering / cboOffering / lblInfo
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
			this->cboOffering->SelectedIndexChanged += gcnew System::EventHandler(this, &frmGradingScheme::cboOffering_SelectedIndexChanged);
			this->lblInfo->AutoSize = true;
			this->lblInfo->ForeColor = System::Drawing::Color::DimGray;
			this->lblInfo->Location = System::Drawing::Point(25, 60);
			this->lblInfo->Name = L"lblInfo";
			this->lblInfo->Text = L"Define how this course is graded. Weights must total 100%.";
			//
			// dgvScheme (editable)
			//
			this->dgvScheme->AllowUserToAddRows = false;
			this->dgvScheme->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvScheme->Columns->AddRange(gcnew cli::array<System::Windows::Forms::DataGridViewColumn^>(6) {
				this->colId, this->colType, this->colName, this->colWeight, this->colItems, this->colDropLowest
			});
			this->dgvScheme->Location = System::Drawing::Point(25, 90);
			this->dgvScheme->MultiSelect = false;
			this->dgvScheme->Name = L"dgvScheme";
			this->dgvScheme->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvSchemeAltStyle->BackColor = System::Drawing::Color::FromArgb(252, 252, 252);
			this->dgvScheme->AlternatingRowsDefaultCellStyle = dgvSchemeAltStyle;
			this->dgvScheme->BackgroundColor = System::Drawing::Color::White;
			this->dgvScheme->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->dgvScheme->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			this->dgvScheme->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			dgvSchemeHeaderStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvSchemeHeaderStyle->BackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvSchemeHeaderStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			dgvSchemeHeaderStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvSchemeHeaderStyle->SelectionBackColor = System::Drawing::Color::FromArgb(245, 245, 245);
			dgvSchemeHeaderStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvSchemeHeaderStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvScheme->ColumnHeadersDefaultCellStyle = dgvSchemeHeaderStyle;
			this->dgvScheme->ColumnHeadersHeight = 36;
			this->dgvScheme->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			dgvSchemeCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dgvSchemeCellStyle->BackColor = System::Drawing::Color::White;
			dgvSchemeCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			dgvSchemeCellStyle->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvSchemeCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
			dgvSchemeCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			dgvSchemeCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			dgvSchemeCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dgvScheme->DefaultCellStyle = dgvSchemeCellStyle;
			this->dgvScheme->EnableHeadersVisualStyles = false;
			this->dgvScheme->GridColor = System::Drawing::Color::FromArgb(228, 228, 228);
			this->dgvScheme->RowTemplate->Height = 30;
			this->dgvScheme->RowHeadersVisible = false;
			this->dgvScheme->Size = System::Drawing::Size(720, 250);
			this->dgvScheme->TabIndex = 1;
			this->dgvScheme->CellValidating += gcnew System::Windows::Forms::DataGridViewCellValidatingEventHandler(this, &frmGradingScheme::dgvScheme_CellValidating);
			this->dgvScheme->CellValueChanged += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmGradingScheme::dgvScheme_CellValueChanged);
			this->colId->HeaderText = L"Id";
			this->colId->Name = L"colId";
			this->colId->Visible = false;
			this->colType->HeaderText = L"Type";
			this->colType->Items->AddRange(gcnew cli::array<System::Object^>(8) {
				L"QUIZ", L"ASSIGNMENT", L"PROJECT", L"MIDTERM", L"FINAL_EXAM", L"PARTICIPATION", L"ATTENDANCE", L"LAB"
			});
			this->colType->Name = L"colType";
			this->colName->HeaderText = L"Name";
			this->colName->Name = L"colName";
			this->colWeight->HeaderText = L"Weight %";
			this->colWeight->Name = L"colWeight";
			this->colItems->HeaderText = L"No. of items";
			this->colItems->Name = L"colItems";
			this->colDropLowest->HeaderText = L"Drop lowest";
			this->colDropLowest->Name = L"colDropLowest";
			//
			// bottom strip
			//
			this->btnAddRow->Location = System::Drawing::Point(25, 355);
			this->btnAddRow->Name = L"btnAddRow";
			this->btnAddRow->BackColor = System::Drawing::Color::White;
			this->btnAddRow->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnAddRow->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnAddRow->FlatAppearance->BorderSize = 1;
			this->btnAddRow->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnAddRow->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnAddRow->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnAddRow->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnAddRow->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnAddRow->UseVisualStyleBackColor = false;
			this->btnAddRow->Size = System::Drawing::Size(110, 32);
			this->btnAddRow->TabIndex = 2;
			this->btnAddRow->Text = L"&Add Row";
			this->btnAddRow->Click += gcnew System::EventHandler(this, &frmGradingScheme::btnAddRow_Click);
			this->btnRemoveRow->Location = System::Drawing::Point(140, 355);
			this->btnRemoveRow->Name = L"btnRemoveRow";
			this->btnRemoveRow->BackColor = System::Drawing::Color::White;
			this->btnRemoveRow->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnRemoveRow->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnRemoveRow->FlatAppearance->BorderSize = 1;
			this->btnRemoveRow->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(236, 210, 216);
			this->btnRemoveRow->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(246, 230, 234);
			this->btnRemoveRow->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnRemoveRow->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->btnRemoveRow->ForeColor = System::Drawing::Color::FromArgb(128, 0, 32);
			this->btnRemoveRow->UseVisualStyleBackColor = false;
			this->btnRemoveRow->Size = System::Drawing::Size(130, 32);
			this->btnRemoveRow->TabIndex = 3;
			this->btnRemoveRow->Text = L"&Remove Row";
			this->btnRemoveRow->Click += gcnew System::EventHandler(this, &frmGradingScheme::btnRemoveRow_Click);
			this->lblTotalWeight->AutoSize = true;
			this->lblTotalWeight->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
			this->lblTotalWeight->Location = System::Drawing::Point(300, 360);
			this->lblTotalWeight->Name = L"lblTotalWeight";
			this->lblTotalWeight->ForeColor = System::Drawing::Color::FromArgb(37, 37, 37);
			this->lblTotalWeight->Text = L"Total: 0%";
			this->btnSave->Location = System::Drawing::Point(520, 355);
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
			this->btnSave->Size = System::Drawing::Size(120, 32);
			this->btnSave->TabIndex = 4;
			this->btnSave->Text = L"&Save Scheme";
			this->btnSave->Click += gcnew System::EventHandler(this, &frmGradingScheme::btnSave_Click);
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = System::Drawing::Point(650, 355);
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
			this->btnClose->Size = System::Drawing::Size(95, 32);
			this->btnClose->TabIndex = 5;
			this->btnClose->Text = L"Close";
			//
			// frmGradingScheme
			//
			this->CancelButton = this->btnClose;
			this->ClientSize = System::Drawing::Size(770, 405);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->lblTotalWeight);
			this->Controls->Add(this->btnRemoveRow);
			this->Controls->Add(this->btnAddRow);
			this->Controls->Add(this->dgvScheme);
			this->Controls->Add(this->lblInfo);
			this->Controls->Add(this->cboOffering);
			this->Controls->Add(this->lblOffering);
			this->BackColor = System::Drawing::Color::White;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmGradingScheme";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Grading Scheme";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvScheme))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		int OfferingId() { return Convert::ToInt32(cboOffering->SelectedValue); }

		void LoadScheme()
		{
			if (!ready || cboOffering->SelectedIndex == -1) return;
			removedIds->Clear();
			dgvScheme->Rows->Clear();
			DataTable^ dt = DatabaseManager::Query(
				"SELECT * FROM grading_components WHERE offering_id = @o ORDER BY component_id", "@o", OfferingId());
			for each (DataRow ^ r in dt->Rows)
				dgvScheme->Rows->Add(r["component_id"], r["type"], r["name"],
					Convert::ToDouble(r["weight_percent"]).ToString("0.##"), r["num_items"], r["drop_lowest"]);

			// Published grades are locked: no more changes to the rubric
			bool locked = CourseOffering::Load(OfferingId())->GradesPublished;
			dgvScheme->ReadOnly = locked;
			btnAddRow->Enabled = !locked;
			btnRemoveRow->Enabled = !locked;
			lblInfo->Text = locked ? "Grades for this course are published; the scheme is locked."
				: "Define how this course is graded. Weights must total 100%.";
			UpdateTotal();
		}

		double TotalWeight()
		{
			double total = 0, w;
			for each (DataGridViewRow ^ row in dgvScheme->Rows)
				if (row->Cells["colWeight"]->Value != nullptr &&
					Double::TryParse(row->Cells["colWeight"]->Value->ToString(), w)) total += w;
			return total;
		}

		void UpdateTotal()
		{
			double total = TotalWeight();
			bool ok = Math::Abs(total - 100.0) < 0.001;
			lblTotalWeight->Text = "Total: " + total.ToString("0.##") + "%";
			lblTotalWeight->ForeColor = ok ? Color::DarkGreen : Color::Firebrick;
			btnSave->Enabled = ok && !dgvScheme->ReadOnly;
		}

		static String^ CellText(DataGridViewRow^ row, String^ col)
		{
			Object^ v = row->Cells[col]->Value;
			return v == nullptr ? "" : v->ToString()->Trim();
		}

		void ShowError(Exception^ ex)
		{
			if (DatabaseManager::IsForeignKeyError(ex))
				MessageBox::Show("A removed row already has assessments with scores, so it cannot be deleted.",
					"In use", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			else
				MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		// events

		System::Void cboOffering_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
		{
			try { LoadScheme(); }
			catch (Exception^ ex) { ShowError(ex); }
		}

		// Numbers only, in a sensible range
		System::Void dgvScheme_CellValidating(System::Object^ sender, System::Windows::Forms::DataGridViewCellValidatingEventArgs^ e)
		{
			String^ col = dgvScheme->Columns[e->ColumnIndex]->Name;
			String^ text = e->FormattedValue->ToString()->Trim();
			dgvScheme->Rows[e->RowIndex]->ErrorText = "";
			if (text == "") return;
			double d; int n;
			if (col == "colWeight" && (!Double::TryParse(text, d) || d <= 0 || d > 100))
				dgvScheme->Rows[e->RowIndex]->ErrorText = "Weight must be a number from 0.01 to 100.";
			else if (col == "colItems" && (!Int32::TryParse(text, n) || n < 1))
				dgvScheme->Rows[e->RowIndex]->ErrorText = "Number of items must be 1 or more.";
			else if (col == "colDropLowest" && (!Int32::TryParse(text, n) || n < 0))
				dgvScheme->Rows[e->RowIndex]->ErrorText = "Drop lowest must be 0 or more.";
			// stay in the cell
			if (dgvScheme->Rows[e->RowIndex]->ErrorText != "") e->Cancel = true;
		}

		System::Void dgvScheme_CellValueChanged(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
		{
			if (e->RowIndex >= 0) UpdateTotal();
		}

		System::Void btnAddRow_Click(System::Object^ sender, System::EventArgs^ e)
		{
			// id 0 = new row
			dgvScheme->Rows->Add("0", "QUIZ", "Quizzes", "", "1", "0");
			UpdateTotal();
		}

		System::Void btnRemoveRow_Click(System::Object^ sender, System::EventArgs^ e)
		{
			if (dgvScheme->CurrentRow == nullptr) return;
			int id = Convert::ToInt32(dgvScheme->CurrentRow->Cells["colId"]->Value);
			if (id > 0) removedIds->Add(id);
			dgvScheme->Rows->Remove(dgvScheme->CurrentRow);
			UpdateTotal();
		}

		// Insert new rows, update changed rows, delete removed rows - one transaction
		System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e)
		{
			dgvScheme->EndEdit();
			for each (DataGridViewRow ^ row in dgvScheme->Rows) {
				int items = 0, drop = 0;
				Int32::TryParse(CellText(row, "colItems"), items);
				Int32::TryParse(CellText(row, "colDropLowest"), drop);
				if (CellText(row, "colType") == "" || CellText(row, "colName") == "" || items < 1 || drop >= items) {
					MessageBox::Show("Every row needs a type, a name, at least 1 item, and 'drop lowest' smaller than the number of items.",
						"Check the rows", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
			}
			UpdateTotal();
			if (!btnSave->Enabled) return;

			MySqlConnection^ conn = nullptr;
			MySqlTransaction^ tx = nullptr;
			try {
				conn = DatabaseManager::Open();
				tx = conn->BeginTransaction();
				for each (int id in removedIds)
					DatabaseManager::Execute(tx, "DELETE FROM grading_components WHERE component_id = @id", "@id", id);

				for each (DataGridViewRow ^ row in dgvScheme->Rows) {
					int id = Convert::ToInt32(row->Cells["colId"]->Value);
					String^ sql = id == 0
						? "INSERT INTO grading_components (offering_id, type, name, weight_percent, num_items, drop_lowest) "
						  "VALUES (@o, @t, @n, @w, @i, @d)"
						: "UPDATE grading_components SET type = @t, name = @n, weight_percent = @w, num_items = @i, "
						  "drop_lowest = @d WHERE component_id = @id";
					DatabaseManager::Execute(tx, sql, "@o", OfferingId(), "@t", CellText(row, "colType"),
						"@n", CellText(row, "colName"), "@w", Convert::ToDouble(CellText(row, "colWeight")),
						"@i", Convert::ToInt32(CellText(row, "colItems")), "@d", Convert::ToInt32(CellText(row, "colDropLowest")),
						"@id", id);
				}
				tx->Commit();
				MessageBox::Show("Grading scheme saved.", "Saved");
				LoadScheme();
			}
			catch (Exception^ ex) {
				if (tx != nullptr) tx->Rollback();
				ShowError(ex);
			}
			finally { if (conn != nullptr) conn->Close(); }
		}
	};
}
