#include "Interface.h"	// Збірний вузол файлів
#include "Expression.h"	// Мій файл з математичними операціями
#include <conio.h>		// Для _getch() - відслідковування натискання клавіш
#include <windows.h>
#include <iostream>
#include <cctype>
using namespace std;

// Визначає чи ми отримали число/змінну/операцію
Expression* parseInput(const string& input, string* content, FormulaContext &formula) // розбирає/аналізує введене
{
	// Для числа
	try 
	{
		size_t pos;							// вказує, де зупинилось зчитування числа і функція не бачить більше чисел
		double value = stod(input, &pos);	// у змінну input запише число і pos відповідно
		if (pos == input.length())			// порівнює кількість зчитаних знаків з довжиною того, що у нього вийшло
			formula.builder.pushOperand(new Constant(value));
			return new Constant(value);
	}
	catch (...) { cout << "Error with Constant" << endl; }
	
	// Для операції
	for (int i = 0; i < content->size(); i++)
		if (input == content[i])
		{
			switch (i) {
			case 0: formula.builder.pushOperator(new Sum());		return new Sum();		break;
			case 1: formula.builder.pushOperator(new Product());	return new Product();	break;
			case 2: formula.builder.pushOperator(new Power());		return new Power();		break;
			default: cout << "Error with operations\n";
			}
		}
	
	// Якщо це ім’я змінної (тільки літери)
	for (char ch : input) {
		if (!isalpha(ch)) {
			throw runtime_error("Invalid input: " + input); // Якщо хоча б один символ — не літера
		}
	}
	formula.vars[input] = 2;// чому я зберігаю тільки число у мапу?
	formula.builder.pushOperand(new Variable(input));

	return new Variable(input);
}
// Інтерфейс вводу значень у вузол
FormulaContext& Expression_interface(int* choise, string* content, FormulaContext& formula)
{
	/*
	1. Якщо це число -> повертаємо new Constant
	2. Якщо це алфавітний рядок -> повертаємо new Variable
	3. TODO: У майбутньому — додати рекурсивний парсинг складних виразів
	*/

	// Добудувати, щоб вибір був між вводом нового виразу чи вибору з вище прописаних


	string leftStr, rightStr;
	cout << content[*choise] << endl;
	cout << "Enter the left: ";
	cin >> leftStr;
	cout << "Enter the right: ";
	cin >> rightStr;

	Expression* left = parseInput(leftStr, content, formula);
	Expression* right = parseInput(rightStr, content, formula);

	/*
	ВПИСАТИ ЩОСЬ ТИПУ: ?
	ExpressionBuilder* result = nullptr;
	Для операцій:	result->pushOperator(left);
	Для операндів:	result->pushOperand(left);
	*/
	Expression* result = nullptr;	// створили, та ще не визначили
	switch (*choise) {
	case 0: result = new Sum(left, right);		break;
	case 1: result = new Product(left, right);	break;
	case 2: result = new Power(left, right);	break;
	default: cout << "Error with operations" << endl;			
	}

	formula.builder.pushOperator(result);	// вставляємо у вектор заповнену операцію
	return formula;
	system("pause");
}

// Основний інтерфейс
void Start_Panel(FormulaContext& formula) // передаємо вектор виразів
{
	// Можна все запхати в один цикл for(int i = newX; ; )

	int current_X = 0;						// поточна позиція за x в сегменті
	int current_Y = 2;						// поточний сегмент
	int lastX, newX;						// для коректного переходу на інший сегмент

	int value_x_rows[3];								// кількість сегментів
	value_x_rows[0] = formula.builder.tree.size();		// кількість формул
	value_x_rows[1] = formula.vars.size();				// кількість змінних
	value_x_rows[2] = 3;								// numberOfExpression 

	string sides = "-----";					// Горизонтальні рамки
	string sides_select = "=====";			// Горизинтальні виділені рамки
	string content[3] =
	{
		"+",
		"*",
		"^"
	};

	auto displayOperators = [&](bool active)
		{
			string displayOperators;
			for (size_t y = 0; y < 3; y++)
			{
				for (size_t i = 0; i < value_x_rows[2]; i++)
				{
					/*
						При проходженні через середній ряд:
							+ написати | дію |
							- написати горизонтальні рамки
								+ якщо ми друкуємо виділене => виділяємо візуально	=====
								- якщо ми не на виділеному => звичайні рамки		-----
					*/
					displayOperators += (y == 1) ? ("| " + content[i] + " |") : ((i == current_X && active) ? sides_select : sides);
					displayOperators += "\t";
				}
			}
			return displayOperators;
		};
	auto displayFunction = [&](bool active)
		{
			for (int i = current_X; i < value_x_rows[0]; i++) // виділення
			{
				if(active && i == current_X)
				{
					formula.builder.tree[i];
					std::cout << " = ";
					formula.builder.result(formula.vars); // передає map у evaluate
				}
				cout << "%%%" << formula.builder.tree
			}
		};

	while (true)
	{
		int key = _getch();
		if (key == 224)				// Стрілки повертаються як 2 символи: перший — 224 // не обробляє Enter
		{
			int last_Y = current_Y; // вказують на свою кількість елементів у рядку, коли стоять в value_x_rows[]
			int arrow = _getch();	// чекає натискання клавіші | не показує її на екрані | Повертає int - код натиснутої клавіші
			switch (arrow)
			{
			case 75:	(current_X < 0) ? (current_X == value_x_rows[current_Y]) : current_X--;	break;		// ← Left arrow
			case 77:	(current_X > value_x_rows[current_Y]) ? (current_X = 0) : current_X++;		break;		// → Right arrow
			case 72: 	(current_Y < 0) ? (current_Y = 2) : current_Y--;				break;		// ↑ Up arrow
			case 80:	(current_Y > 2) ? (current_Y = 0) : current_Y++;				break;		// ↓ Down arrow
			}
			// А може current_X ?
			(value_x_rows[last_Y] > value_x_rows[current_Y]) ? (current_X = ceil(value_x_rows[last_Y] > value_x_rows[current_Y])) : (current_X = ceil(value_x_rows[current_Y] / value_x_rows[last_Y])); // переміщуємось на інший сегмент з прорахованою x-кординатою
			// єто last_Y сравнивается с current_Y для понимания куда ? переходить 

			switch (current_Y)
			{
			case 1:
			{	// Функції		




			}
			break;
			case 2:
			{	// Змінні
			}
			break;
			case 3:
			{	// Алгебраїчні дії

				//string displayOperators;
				//for (size_t y = 0; y < 3; y++)
				//{
				//	for (size_t i = 0; i < x[2]; i++)
				//	{
				//		/*
				//			При проходженні через середній ряд:
				//				+ написати | дію |
				//				- написати горизонтальні рамки
				//					+ якщо ми друкуємо виділене => виділяємо візуально	=====
				//					- якщо ми не на виділеному => звичайні рамки		-----
				//		*/
				//		displayOperators += (y == 1) ? ("| " + content[i] + " |") : ((i == current_X) ? sides_select : sides);
				//		displayOperators += "\t";
				//	}
				//}
				//cout << displayOperators;
			}
			break;
			}
		}
		else if (key == 13)											// Enter
				Expression_interface(&current_X, content, formula);
		else if (std::isalpha(key) || std::isdigit(key))
		{

		}
		else
			throw runtime_error("unknown symbol!");

	}
	
	while (true)
	{
		formula.builder.toString(); // відмальовує поточні збережені формули
		cout << endl << endl;
		formula.printVar(); // бляха, воно сортує по алфавіту
		cout << endl << endl;

		string panel;
		for (size_t y = 0; y < 3; y++) // висота іконки операції
		{
			for (size_t x = 0; x < numberOfExpression; x++)
			{
				/*
				При проходженні через середній ряд:
					+ написати | дію |
					- написати горизонтальні рамки
						+ якщо ми друкуємо виділене => виділяємо візуально	=====
						- якщо ми не на виділеному => звичайні рамки		-----
				*/
				panel += (y == 1) ? ("| " + content[x] + " |") : ((x == current_X) ? sides_select : sides);
				//panel += (y == 1) ? content[x] : sides;
				panel += "\t";
			}
			panel += "\n";
		}
		cout << panel;



		int key = _getch();		// чекає натискання клавіші | не показує її на екрані | Повертає int - код натиснутої клавіші
		if (key == 224)			// Стрілки повертаються як 2 символи: перший — 224 // не обробляє Enter
		{
			int arrow = _getch();
			switch (arrow)
			{
			case 75: (current_X == 0) ? current_X = numberOfExpression - 1 : current_X--; break;	// ← Left arrow
			case 77: (current_X == numberOfExpression - 1) ? current_X = 0 : current_X++; break;	// → Right arrow
				//	case 72: std::cout << "↑ Up arrow\n"; break;
				//	case 80: std::cout << "↓ Down arrow\n"; break;
			default: std::cout << "the wrong key: " << arrow << "\n"; system("pause");
			}
		}
		else
		{
			switch (key)
			{
			case 13: Expression_interface(&current_X, content, formula);	break;			// Enter
			case 61: return;											break;			// =
			default: std::cout << "the wrong key: " << key << "\n"; system("pause");
			}
		}
		system("cls");
	}
}

// Основний інтерфейс
void Start_Panel(FormulaContext& formula) // передаємо вектор виразів
{
	int numberOfExpression = 3;		// Скільки я маю готових функцій
	string sides = "-----";			// Горизонтальні рамки
	string sides_select = "=====";	// Горизинтальні виділені рамки
	string content[3] =
	{
		"+",
		"*",
		"^"
	};
	int choise = 0;
	while (true)
	{
			formula.builder.toString(); // відмальовує поточні збережені формули
			cout << endl << endl;
		formula.printVar(); // бляха, воно сортує по алфавіту
			cout << endl << endl;

		string panel;
		for (size_t y = 0; y < 3; y++) // висота іконки операції
		{
			for (size_t x = 0; x < numberOfExpression; x++)
			{
				/*
				При проходженні через середній ряд:
					+ написати | дію |
					- написати горизонтальні рамки
						+ якщо ми друкуємо виділене => виділяємо візуально	=====
						- якщо ми не на виділеному => звичайні рамки		-----
				*/
				panel += (y == 1) ? ("| " + content[x] + " |") : ((x == choise) ? sides_select : sides);
				//panel += (y == 1) ? content[x] : sides;
				panel += "\t";
			}
			panel += "\n";
		}
		cout << panel;



		int key = _getch();		// чекає натискання клавіші | не показує її на екрані | Повертає int - код натиснутої клавіші
		if (key == 224)			// Стрілки повертаються як 2 символи: перший — 224 // не обробляє Enter
		{
			int arrow = _getch();
			switch (arrow)
			{
			case 75: (choise == 0) ? choise = numberOfExpression - 1 : choise--; break;	// ← Left arrow
			case 77: (choise == numberOfExpression - 1) ? choise = 0 : choise++; break;	// → Right arrow
				//	case 72: std::cout << "↑ Up arrow\n"; break;
				//	case 80: std::cout << "↓ Down arrow\n"; break;
			default: std::cout << "the wrong key: " << arrow << "\n"; system("pause");
			}
		}
		else
		{
			switch (key)
			{
			case 13: Expression_interface(&choise, content, formula);	break;			// Enter
			case 61: return;											break;			// =
			default: std::cout << "the wrong key: " << key << "\n"; system("pause");
			}
		}
		system("cls");
	}
}


/*
- Переробити вибір: не потрібно втискати клавішу Enter
- стрілки вниз / вгору скачать по сегментах (зверху-вниз) : (формули-змінні-арифметичні дії)
	стіка з x та y
	стрілка вниз/вгору = змінити y та відповідньо попереднього x1 перескочити зі співвідношенням x2 = ⌈x2 / x1⌉

*/