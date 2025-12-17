#pragma once
#include "Analyzer3.h"
#include <msclr/marshal_cppstd.h>

using namespace msclr::interop;


namespace lab2лекс {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Сводка для Form1
	/// </summary>
	public ref class Form1 : public System::Windows::Forms::Form
	{
	public:
		Form1(void)
		{
			InitializeComponent();
			SetupTokensGrid();
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~Form1()
		{
			if (lastRoot) {
				freeTree(lastRoot);
				lastRoot = nullptr;
			}
			
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::TabPage^ tabPageTokens;
	protected:
	private: System::Windows::Forms::DataGridView^ dataGridViewTokens;
	private: System::Windows::Forms::TabPage^ tabPageResult;
	private: System::Windows::Forms::TextBox^ textBoxResult;
	private: System::Windows::Forms::TextBox^ textBoxCode;
	private: System::Windows::Forms::Button^ buttonAnalyze;
	private: System::Windows::Forms::TabControl^ tabControlMain;
	private: System::Windows::Forms::TabPage^ tabPageTree;
	private: System::Windows::Forms::TreeView^ treeViewTree;
	private: System::Windows::Forms::TabPage^ tabPageTriads;
	private: System::Windows::Forms::DataGridView^ dataGridViewTriads;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colOrig;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colFold;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colOpt;
	private: Node* lastRoot = nullptr;





	protected:
















	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			this->tabPageTokens = (gcnew System::Windows::Forms::TabPage());
			this->dataGridViewTokens = (gcnew System::Windows::Forms::DataGridView());
			this->tabPageResult = (gcnew System::Windows::Forms::TabPage());
			this->textBoxResult = (gcnew System::Windows::Forms::TextBox());
			this->textBoxCode = (gcnew System::Windows::Forms::TextBox());
			this->buttonAnalyze = (gcnew System::Windows::Forms::Button());
			this->tabControlMain = (gcnew System::Windows::Forms::TabControl());
			this->tabPageTree = (gcnew System::Windows::Forms::TabPage());
			this->treeViewTree = (gcnew System::Windows::Forms::TreeView());
			this->tabPageTriads = (gcnew System::Windows::Forms::TabPage());
			this->dataGridViewTriads = (gcnew System::Windows::Forms::DataGridView());
			this->colOrig = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colFold = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colOpt = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->tabPageTokens->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewTokens))->BeginInit();
			this->tabPageResult->SuspendLayout();
			this->tabControlMain->SuspendLayout();
			this->tabPageTree->SuspendLayout();
			this->tabPageTriads->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewTriads))->BeginInit();
			this->SuspendLayout();
			// 
			// tabPageTokens
			// 
			this->tabPageTokens->Controls->Add(this->dataGridViewTokens);
			this->tabPageTokens->Location = System::Drawing::Point(4, 25);
			this->tabPageTokens->Name = L"tabPageTokens";
			this->tabPageTokens->Padding = System::Windows::Forms::Padding(3);
			this->tabPageTokens->Size = System::Drawing::Size(795, 515);
			this->tabPageTokens->TabIndex = 1;
			this->tabPageTokens->Text = L"Таблица лексем";
			this->tabPageTokens->UseVisualStyleBackColor = true;
			// 
			// dataGridViewTokens
			// 
			this->dataGridViewTokens->AllowUserToAddRows = false;
			this->dataGridViewTokens->AllowUserToDeleteRows = false;
			this->dataGridViewTokens->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridViewTokens->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridViewTokens->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dataGridViewTokens->Location = System::Drawing::Point(3, 3);
			this->dataGridViewTokens->Name = L"dataGridViewTokens";
			this->dataGridViewTokens->ReadOnly = true;
			this->dataGridViewTokens->RowHeadersWidth = 51;
			this->dataGridViewTokens->RowTemplate->Height = 24;
			this->dataGridViewTokens->Size = System::Drawing::Size(789, 509);
			this->dataGridViewTokens->TabIndex = 0;
			// 
			// tabPageResult
			// 
			this->tabPageResult->Controls->Add(this->textBoxResult);
			this->tabPageResult->Controls->Add(this->textBoxCode);
			this->tabPageResult->Controls->Add(this->buttonAnalyze);
			this->tabPageResult->Location = System::Drawing::Point(4, 25);
			this->tabPageResult->Name = L"tabPageResult";
			this->tabPageResult->Padding = System::Windows::Forms::Padding(3);
			this->tabPageResult->Size = System::Drawing::Size(795, 515);
			this->tabPageResult->TabIndex = 0;
			this->tabPageResult->Text = L"Результат";
			this->tabPageResult->UseVisualStyleBackColor = true;
			// 
			// textBoxResult
			// 
			this->textBoxResult->Location = System::Drawing::Point(6, 207);
			this->textBoxResult->Multiline = true;
			this->textBoxResult->Name = L"textBoxResult";
			this->textBoxResult->ReadOnly = true;
			this->textBoxResult->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->textBoxResult->Size = System::Drawing::Size(759, 277);
			this->textBoxResult->TabIndex = 2;
			// 
			// textBoxCode
			// 
			this->textBoxCode->Location = System::Drawing::Point(6, 6);
			this->textBoxCode->Multiline = true;
			this->textBoxCode->Name = L"textBoxCode";
			this->textBoxCode->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->textBoxCode->Size = System::Drawing::Size(759, 144);
			this->textBoxCode->TabIndex = 0;
			// 
			// buttonAnalyze
			// 
			this->buttonAnalyze->Location = System::Drawing::Point(6, 156);
			this->buttonAnalyze->Name = L"buttonAnalyze";
			this->buttonAnalyze->Size = System::Drawing::Size(137, 45);
			this->buttonAnalyze->TabIndex = 1;
			this->buttonAnalyze->Text = L"Проверить";
			this->buttonAnalyze->UseVisualStyleBackColor = true;
			this->buttonAnalyze->Click += gcnew System::EventHandler(this, &Form1::buttonAnalyze_Click);
			// 
			// tabControlMain
			// 
			this->tabControlMain->Controls->Add(this->tabPageResult);
			this->tabControlMain->Controls->Add(this->tabPageTokens);
			this->tabControlMain->Controls->Add(this->tabPageTree);
			this->tabControlMain->Controls->Add(this->tabPageTriads);
			this->tabControlMain->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tabControlMain->Location = System::Drawing::Point(0, 0);
			this->tabControlMain->Name = L"tabControlMain";
			this->tabControlMain->SelectedIndex = 0;
			this->tabControlMain->Size = System::Drawing::Size(803, 544);
			this->tabControlMain->TabIndex = 2;
			// 
			// tabPageTree
			// 
			this->tabPageTree->Controls->Add(this->treeViewTree);
			this->tabPageTree->Location = System::Drawing::Point(4, 25);
			this->tabPageTree->Name = L"tabPageTree";
			this->tabPageTree->Padding = System::Windows::Forms::Padding(3);
			this->tabPageTree->Size = System::Drawing::Size(795, 515);
			this->tabPageTree->TabIndex = 2;
			this->tabPageTree->Text = L"Дерево вывода";
			this->tabPageTree->UseVisualStyleBackColor = true;
			// 
			// treeViewTree
			// 
			this->treeViewTree->Dock = System::Windows::Forms::DockStyle::Fill;
			this->treeViewTree->Location = System::Drawing::Point(3, 3);
			this->treeViewTree->Name = L"treeViewTree";
			this->treeViewTree->Size = System::Drawing::Size(789, 509);
			this->treeViewTree->TabIndex = 0;
			// 
			// tabPageTriads
			// 
			this->tabPageTriads->Controls->Add(this->dataGridViewTriads);
			this->tabPageTriads->Location = System::Drawing::Point(4, 25);
			this->tabPageTriads->Name = L"tabPageTriads";
			this->tabPageTriads->Padding = System::Windows::Forms::Padding(3);
			this->tabPageTriads->Size = System::Drawing::Size(795, 515);
			this->tabPageTriads->TabIndex = 3;
			this->tabPageTriads->Text = L"Триады";
			this->tabPageTriads->UseVisualStyleBackColor = true;
			// 
			// dataGridViewTriads
			// 
			this->dataGridViewTriads->AllowUserToAddRows = false;
			this->dataGridViewTriads->AllowUserToDeleteRows = false;
			this->dataGridViewTriads->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridViewTriads->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridViewTriads->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
				this->colOrig,
					this->colFold, this->colOpt
			});
			this->dataGridViewTriads->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dataGridViewTriads->Location = System::Drawing::Point(3, 3);
			this->dataGridViewTriads->Name = L"dataGridViewTriads";
			this->dataGridViewTriads->ReadOnly = true;
			this->dataGridViewTriads->RowHeadersWidth = 51;
			this->dataGridViewTriads->RowTemplate->Height = 24;
			this->dataGridViewTriads->Size = System::Drawing::Size(789, 509);
			this->dataGridViewTriads->TabIndex = 0;
			// 
			// colOrig
			// 
			this->colOrig->HeaderText = L"Общий список";
			this->colOrig->MinimumWidth = 6;
			this->colOrig->Name = L"colOrig";
			this->colOrig->ReadOnly = true;
			// 
			// colFold
			// 
			this->colFold->HeaderText = L"После свёртки";
			this->colFold->MinimumWidth = 6;
			this->colFold->Name = L"colFold";
			this->colFold->ReadOnly = true;
			// 
			// colOpt
			// 
			this->colOpt->HeaderText = L"Без лишних операций";
			this->colOpt->MinimumWidth = 6;
			this->colOpt->Name = L"colOpt";
			this->colOpt->ReadOnly = true;
			// 
			// Form1
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(803, 544);
			this->Controls->Add(this->tabControlMain);
			this->Name = L"Form1";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Лексический и синтаксический анализатор";
			this->tabPageTokens->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewTokens))->EndInit();
			this->tabPageResult->ResumeLayout(false);
			this->tabPageResult->PerformLayout();
			this->tabControlMain->ResumeLayout(false);
			this->tabPageTree->ResumeLayout(false);
			this->tabPageTriads->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewTriads))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
private:
	void SetupTokensGrid()
	{
		dataGridViewTokens->Columns->Clear();
		dataGridViewTokens->Columns->Add("colIndex", "№ п/п");
		dataGridViewTokens->Columns->Add("colLex", "Лексема");
		dataGridViewTokens->Columns->Add("colVal", "Значение");
	}

	TreeNode^ BuildTree(Node* root) 
	{
		if (!root) return nullptr;

		TreeNode^ node = gcnew TreeNode(gcnew String(root->label.c_str()));

		for (auto* child : root->children) {
			node->Nodes->Add(BuildTree(child));
		}

		return node;
	}

private: System::Void buttonAnalyze_Click(System::Object^ sender, System::EventArgs^ e) {

	if (lastRoot) {
		freeTree(lastRoot);
		lastRoot = nullptr;
	}

	textBoxResult->Clear();
	dataGridViewTokens->Rows->Clear();
	treeViewTree->Nodes->Clear();
	dataGridViewTriads->Rows->Clear();

	System::String^ codeManaged = textBoxCode->Text;
	std::string code = marshal_as<std::string>(codeManaged);

	AnalyzeResult3 res = runAnalysis3(code);

	textBoxResult->Text = gcnew System::String(res.status.c_str());

	if (res.status != "OK" || res.root == nullptr) {
		tabControlMain->SelectedTab = tabPageResult;
		return;
	}

	lastRoot = res.root;

	int idx = 1;
	for (const auto& t : res.tokens) {
		if (t.type == Tok3::END) continue;

		System::String^ col0 = idx.ToString();
		System::String^ col1 = gcnew System::String(t.lexeme.c_str());
		System::String^ col2 = gcnew System::String(tokenClass3(t).c_str());

		dataGridViewTokens->Rows->Add(col0, col1, col2);
		idx++;
	}

	if (res.root != nullptr) {
		TreeNode^ rootNode = BuildTree(res.root);
		treeViewTree->Nodes->Add(rootNode);
		treeViewTree->ExpandAll();  
	}

	auto triOrig = buildTriads(res.root);
	auto triFold = foldTriads(triOrig);
	triFold = foldIncDecPairs(triFold);
	auto triTmp = propagateAssignments(triFold);
	auto triOpt = removeRedundant(triTmp);


	dataGridViewTriads->Rows->Clear();

	auto clean = formatTriadsNoGaps(triOpt);

	int n1 = (int)triOrig.size();
	int n2 = (int)triFold.size();
	int n3 = (int)clean.size();
	int n = Math::Max(n1, Math::Max(n2, n3));

	for (int i = 0; i < n; ++i) {
		String^ s1 = "";
		String^ s2 = "";
		String^ s3 = "";

		if (i < n1)
			s1 = gcnew String(triadToStr(i + 1, triOrig[i]).c_str());

		if (i < n2)
			s2 = gcnew String(triadToStr(i + 1, triFold[i]).c_str());

		if (i < n3)
			s3 = gcnew String(clean[i].c_str());

		dataGridViewTriads->Rows->Add(s1, s2, s3);
	}

	tabControlMain->SelectedTab = tabPageResult;
	
}

	};
}