#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstdlib>
#include <algorithm>

namespace zadanie1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	private:
		// ==================== ЭЛЕМЕНТЫ УПРАВЛЕНИЯ ====================
		System::Windows::Forms::TextBox^ textBox1;  // Массив
		System::Windows::Forms::TextBox^ textBox2;  // Размер
		System::Windows::Forms::TextBox^ textBox3;  // Min
		System::Windows::Forms::TextBox^ textBox4;  // Max
		System::Windows::Forms::TextBox^ textBox5;  // M
		System::Windows::Forms::TextBox^ textBox6;  // Результат

		System::Windows::Forms::Button^ button1;    // Сгенерировать
		System::Windows::Forms::Button^ button2;    // Загрузить из файла
		System::Windows::Forms::Button^ button3;    // Сохранить результат
		System::Windows::Forms::Button^ button4;    // Закрыть
		System::Windows::Forms::Button^ button5;    // Выполнить

		System::Windows::Forms::Label^ label1;
		System::Windows::Forms::Label^ label2;
		System::Windows::Forms::Label^ label3;
		System::Windows::Forms::Label^ label4;
		System::Windows::Forms::Label^ label5;
		System::Windows::Forms::Label^ label6;
		System::Windows::Forms::Label^ label7;

		System::ComponentModel::Container^ components;

		// Флаг для предотвращения рекурсии
		bool isUpdating;

		// ==================== ДИЗАЙН ФОРМЫ ====================
	private:
		void InitializeComponent(void)
		{
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->button2 = (gcnew System::Windows::Forms::Button());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->textBox2 = (gcnew System::Windows::Forms::TextBox());
			this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			this->textBox4 = (gcnew System::Windows::Forms::TextBox());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->textBox5 = (gcnew System::Windows::Forms::TextBox());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->textBox6 = (gcnew System::Windows::Forms::TextBox());
			this->button3 = (gcnew System::Windows::Forms::Button());
			this->button4 = (gcnew System::Windows::Forms::Button());
			this->button5 = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();

			// textBox1 - МАССИВ
			this->textBox1->Location = System::Drawing::Point(14, 288);
			this->textBox1->Margin = System::Windows::Forms::Padding(5, 4, 5, 4);
			this->textBox1->Multiline = true;
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(816, 80);
			this->textBox1->TabIndex = 0;
			this->textBox1->Text = L"";

			// label1
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, static_cast<System::Drawing::FontStyle>((System::Drawing::FontStyle::Bold | System::Drawing::FontStyle::Underline)),
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->label1->ForeColor = System::Drawing::SystemColors::HotTrack;
			this->label1->Location = System::Drawing::Point(14, 234);
			this->label1->Margin = System::Windows::Forms::Padding(5, 0, 5, 0);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(343, 40);
			this->label1->TabIndex = 1;
			this->label1->Text = L"Исходный массив:";

			// button1 - СГЕНЕРИРОВАТЬ
			this->button1->BackColor = System::Drawing::SystemColors::ActiveCaption;
			this->button1->Location = System::Drawing::Point(531, 33);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(299, 58);
			this->button1->TabIndex = 2;
			this->button1->Text = L"Сгенерировать массив";
			this->button1->UseVisualStyleBackColor = false;

			// button2 - ЗАГРУЗИТЬ
			this->button2->BackColor = System::Drawing::SystemColors::ControlLight;
			this->button2->Location = System::Drawing::Point(531, 103);
			this->button2->Name = L"button2";
			this->button2->Size = System::Drawing::Size(299, 56);
			this->button2->TabIndex = 3;
			this->button2->Text = L"Загрузить из файла";
			this->button2->UseVisualStyleBackColor = false;

			// label2
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, static_cast<System::Drawing::FontStyle>((System::Drawing::FontStyle::Bold | System::Drawing::FontStyle::Underline)),
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->label2->ForeColor = System::Drawing::SystemColors::HotTrack;
			this->label2->Location = System::Drawing::Point(14, 9);
			this->label2->Margin = System::Windows::Forms::Padding(5, 0, 5, 0);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(349, 40);
			this->label2->TabIndex = 4;
			this->label2->Text = L"Исходные данные:";

			// label3
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label3->Location = System::Drawing::Point(16, 62);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(233, 29);
			this->label3->TabIndex = 5;
			this->label3->Text = L"Кол-во элементов:";

			// label4
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label4->Location = System::Drawing::Point(16, 103);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(297, 29);
			this->label4->TabIndex = 6;
			this->label4->Text = L"Минимальный элемент:";

			// label5
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label5->Location = System::Drawing::Point(14, 145);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(304, 29);
			this->label5->TabIndex = 7;
			this->label5->Text = L"Максимальный элемент:";

			// textBox2 - РАЗМЕР (без начального значения)
			this->textBox2->Location = System::Drawing::Point(365, 62);
			this->textBox2->Name = L"textBox2";
			this->textBox2->Size = System::Drawing::Size(100, 35);
			this->textBox2->TabIndex = 8;
			this->textBox2->Text = L"";

			// textBox3 - MIN (без начального значения)
			this->textBox3->Location = System::Drawing::Point(365, 103);
			this->textBox3->Name = L"textBox3";
			this->textBox3->Size = System::Drawing::Size(100, 35);
			this->textBox3->TabIndex = 9;
			this->textBox3->Text = L"";

			// textBox4 - MAX (без начального значения)
			this->textBox4->Location = System::Drawing::Point(365, 145);
			this->textBox4->Name = L"textBox4";
			this->textBox4->Size = System::Drawing::Size(100, 35);
			this->textBox4->TabIndex = 10;
			this->textBox4->Text = L"";

			// label6
			this->label6->AutoSize = true;
			this->label6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label6->Location = System::Drawing::Point(16, 188);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(118, 29);
			this->label6->TabIndex = 11;
			this->label6->Text = L"Число M:";

			// textBox5 - M (без начального значения)
			this->textBox5->Location = System::Drawing::Point(365, 188);
			this->textBox5->Name = L"textBox5";
			this->textBox5->Size = System::Drawing::Size(100, 35);
			this->textBox5->TabIndex = 12;
			this->textBox5->Text = L"";

			// label7
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, static_cast<System::Drawing::FontStyle>((System::Drawing::FontStyle::Bold | System::Drawing::FontStyle::Underline)),
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->label7->ForeColor = System::Drawing::SystemColors::HotTrack;
			this->label7->Location = System::Drawing::Point(14, 393);
			this->label7->Margin = System::Windows::Forms::Padding(5, 0, 5, 0);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(209, 40);
			this->label7->TabIndex = 13;
			this->label7->Text = L"Результат:";

			// textBox6 - РЕЗУЛЬТАТ
			this->textBox6->Location = System::Drawing::Point(14, 437);
			this->textBox6->Margin = System::Windows::Forms::Padding(5, 4, 5, 4);
			this->textBox6->Multiline = true;
			this->textBox6->Name = L"textBox6";
			this->textBox6->ReadOnly = true;
			this->textBox6->Size = System::Drawing::Size(816, 80);
			this->textBox6->TabIndex = 14;
			this->textBox6->Text = L"";

			// button3 - СОХРАНИТЬ
			this->button3->BackColor = System::Drawing::SystemColors::ControlLight;
			this->button3->Location = System::Drawing::Point(531, 539);
			this->button3->Name = L"button3";
			this->button3->Size = System::Drawing::Size(299, 56);
			this->button3->TabIndex = 15;
			this->button3->Text = L"Сохранить результат";
			this->button3->UseVisualStyleBackColor = false;

			// button4 - ЗАКРЫТЬ
			this->button4->BackColor = System::Drawing::SystemColors::ControlLight;
			this->button4->Location = System::Drawing::Point(754, 653);
			this->button4->Name = L"button4";
			this->button4->Size = System::Drawing::Size(133, 43);
			this->button4->TabIndex = 16;
			this->button4->Text = L"Закрыть";
			this->button4->UseVisualStyleBackColor = false;

			// button5 - ВЫПОЛНИТЬ
			this->button5->BackColor = System::Drawing::Color::Green;
			this->button5->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->button5->Location = System::Drawing::Point(531, 218);
			this->button5->Name = L"button5";
			this->button5->Size = System::Drawing::Size(299, 56);
			this->button5->TabIndex = 17;
			this->button5->Text = L"Выполнить";
			this->button5->UseVisualStyleBackColor = false;

			// MyForm
			this->AutoScaleDimensions = System::Drawing::SizeF(14, 29);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(890, 708);
			this->Controls->Add(this->button5);
			this->Controls->Add(this->button4);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->textBox6);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->textBox5);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->textBox4);
			this->Controls->Add(this->textBox3);
			this->Controls->Add(this->textBox2);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->textBox1);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Margin = System::Windows::Forms::Padding(5, 4, 5, 4);
			this->MaximizeBox = false;
			this->Name = L"MyForm";
			this->Text = L"Одномерные массивы";
			this->BackColor = System::Drawing::Color::White;
			this->ResumeLayout(false);
			this->PerformLayout();
		}

	public:
		MyForm(void)
		{
			InitializeComponent();
			isUpdating = false;
			srand((unsigned int)time(nullptr));

			// Подписываем события
			this->button1->Click += gcnew System::EventHandler(this, &MyForm::OnGenerateClick);
			this->button2->Click += gcnew System::EventHandler(this, &MyForm::OnLoadClick);
			this->button3->Click += gcnew System::EventHandler(this, &MyForm::OnSaveClick);
			this->button4->Click += gcnew System::EventHandler(this, &MyForm::OnCloseClick);
			this->button5->Click += gcnew System::EventHandler(this, &MyForm::OnSolveClick);
			this->textBox1->TextChanged += gcnew System::EventHandler(this, &MyForm::OnArrayTextChanged);

			// НЕ генерируем массив автоматически
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}

		// ==================== ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ ====================
	private:

		// Парсинг строки в массив
		System::Collections::Generic::List<int>^ ParseArrayFromString(String^ text)
		{
			System::Collections::Generic::List<int>^ arr = gcnew System::Collections::Generic::List<int>();
			if (String::IsNullOrEmpty(text)) return arr;

			array<String^>^ parts = text->Split(gcnew array<wchar_t>{' ', '\t', '\n', '\r'}, StringSplitOptions::RemoveEmptyEntries);
			for each(String ^ part in parts)
			{
				int val;
				if (Int32::TryParse(part, val))
				{
					arr->Add(val);
				}
			}
			return arr;
		}

		// Обновление полей (размер, min, max) ИЗ массива (при ручном изменении)
		void UpdateFieldsFromArray()
		{
			if (isUpdating) return;
			isUpdating = true;

			System::Collections::Generic::List<int>^ arr = ParseArrayFromString(textBox1->Text);
			if (arr->Count > 0)
			{
				int minVal = arr[0];
				int maxVal = arr[0];
				for each(int val in arr)
				{
					if (val < minVal) minVal = val;
					if (val > maxVal) maxVal = val;
				}

				textBox2->Text = arr->Count.ToString();
				textBox3->Text = minVal.ToString();
				textBox4->Text = maxVal.ToString();
			}

			isUpdating = false;
		}

		// Генерация массива ПО ТЕКУЩИМ полям
		void GenerateArrayFromFields()
		{
			if (isUpdating) return;
			isUpdating = true;

			int size;
			int minVal;
			int maxVal;

			if (!Int32::TryParse(textBox2->Text, size) || size <= 0)
			{
				MessageBox::Show(L"Введите корректное количество элементов (больше 0)!", L"Ошибка",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				isUpdating = false;
				return;
			}

			if (!Int32::TryParse(textBox3->Text, minVal))
			{
				MessageBox::Show(L"Введите корректное минимальное значение!", L"Ошибка",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				isUpdating = false;
				return;
			}

			if (!Int32::TryParse(textBox4->Text, maxVal))
			{
				MessageBox::Show(L"Введите корректное максимальное значение!", L"Ошибка",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				isUpdating = false;
				return;
			}

			if (minVal > maxVal)
			{
				MessageBox::Show(L"Min не может быть больше Max!", L"Ошибка",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
				isUpdating = false;
				return;
			}

			// Генерируем массив
			System::Collections::Generic::List<int>^ arr = gcnew System::Collections::Generic::List<int>();
			for (int i = 0; i < size; i++)
			{
				arr->Add(minVal + rand() % (maxVal - minVal + 1));
			}

			// Выводим в textBox1
			System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
			for (int i = 0; i < arr->Count; i++)
			{
				sb->Append(arr[i])->Append(L" ");
			}
			textBox1->Text = sb->ToString();

			isUpdating = false;
		}

		// Поиск подотрезка с суммой M
		System::Collections::Generic::List<int>^ FindSubarraySum(System::Collections::Generic::List<int>^ arr, int M)
		{
			int n = arr->Count;
			for (int start = 0; start < n; start++)
			{
				int sum = 0;
				for (int end = start; end < n; end++)
				{
					sum += arr[end];
					if (sum == M)
					{
						System::Collections::Generic::List<int>^ result = gcnew System::Collections::Generic::List<int>();
						for (int i = start; i <= end; i++)
						{
							result->Add(arr[i]);
						}
						return result;
					}
				}
			}
			return nullptr;
		}

		// Решение и вывод результата
		void SolveAndShowResult()
		{
			System::Collections::Generic::List<int>^ arr = ParseArrayFromString(textBox1->Text);

			if (arr->Count == 0)
			{
				textBox6->Text = L"Ошибка: Массив пуст! Сгенерируйте или загрузите массив.";
				return;
			}

			int M;
			if (!Int32::TryParse(textBox5->Text, M))
			{
				textBox6->Text = L"Ошибка: Введите корректное число M!";
				return;
			}

			System::Collections::Generic::List<int>^ result = FindSubarraySum(arr, M);

			System::Text::StringBuilder^ output = gcnew System::Text::StringBuilder();

			output->Append(L"В массиве: ");
			for (int i = 0; i < arr->Count; i++)
			{
				output->Append(arr[i]);
				if (i < arr->Count - 1) output->Append(L" ");
			}
			output->Append(L" ;\n");

			output->Append(L"С целью (M) = ")->Append(M)->Append(L" :\n\n");

			if (result == nullptr || result->Count == 0)
			{
				output->Append(L"РЕЗУЛЬТАТ: Подмножество подряд идущих элементов с суммой ");
				output->Append(M)->Append(L" не найдено!");
			}
			else
			{
				output->Append(L"РЕЗУЛЬТАТ: Найдено подмножество подряд идущих элементов: ");
				for (int i = 0; i < result->Count; i++)
				{
					output->Append(result[i]);
					if (i < result->Count - 1) output->Append(L" + ");
				}
				output->Append(L" = ")->Append(M);
			}

			textBox6->Text = output->ToString();
		}

		// ==================== ОБРАБОТЧИКИ СОБЫТИЙ ====================
	private:

		// Сгенерировать массив по текущим полям
		void OnGenerateClick(System::Object^ sender, System::EventArgs^ e)
		{
			GenerateArrayFromFields();
		}

		// Загрузить из файла
		void OnLoadClick(System::Object^ sender, System::EventArgs^ e)
		{
			OpenFileDialog^ openDialog = gcnew OpenFileDialog();
			openDialog->Filter = L"Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*";
			openDialog->Title = L"Выберите файл с массивом (числа через пробел)";

			if (openDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				try
				{
					String^ content = File::ReadAllText(openDialog->FileName);
					textBox1->Text = content;
					// Поля обновятся автоматически через OnArrayTextChanged
					MessageBox::Show(L"Файл успешно загружен!", L"Успех",
						MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
				catch (Exception^ ex)
				{
					MessageBox::Show(L"Ошибка при загрузке: " + ex->Message, L"Ошибка",
						MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
			}
		}

		// Сохранить результат
		void OnSaveClick(System::Object^ sender, System::EventArgs^ e)
		{
			if (String::IsNullOrEmpty(textBox6->Text))
			{
				MessageBox::Show(L"Нет результата для сохранения! Сначала нажмите 'Выполнить'.", L"Внимание",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			SaveFileDialog^ saveDialog = gcnew SaveFileDialog();
			saveDialog->Filter = L"Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*";
			saveDialog->Title = L"Сохранить результат";
			saveDialog->DefaultExt = "txt";
			saveDialog->FileName = L"результат.txt";

			if (saveDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				try
				{
					System::Text::StringBuilder^ fullResult = gcnew System::Text::StringBuilder();
					fullResult->AppendLine(L"=== ИСХОДНЫЙ МАССИВ ===");
					fullResult->AppendLine(textBox1->Text);
					fullResult->AppendLine();
					fullResult->AppendLine(L"=== РЕЗУЛЬТАТ ===");
					fullResult->AppendLine(textBox6->Text);

					File::WriteAllText(saveDialog->FileName, fullResult->ToString());

					MessageBox::Show(L"Результат сохранён!", L"Успех",
						MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
				catch (Exception^ ex)
				{
					MessageBox::Show(L"Ошибка: " + ex->Message, L"Ошибка",
						MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
			}
		}

		// Закрыть
		void OnCloseClick(System::Object^ sender, System::EventArgs^ e)
		{
			this->Close();
		}

		// Выполнить (найти подотрезок)
		void OnSolveClick(System::Object^ sender, System::EventArgs^ e)
		{
			SolveAndShowResult();
		}

		// При ручном изменении массива - обновляем поля
		void OnArrayTextChanged(System::Object^ sender, System::EventArgs^ e)
		{
			UpdateFieldsFromArray();
		}
	};
}