#pragma once
#ifndef EXPRESSION_H
#define EXPRESSION_H
		
#include <iostream>
#include <iomanip>
#include <string>
#include <map>
#include <cmath>
#include <stdexcept>
#include <vector>
using namespace std;

// Базовий абстрактний класс
class Expression // "алгебраїчний вираз"										
{
public:
	/*
	Чисто-віртуальна, для звернення через неї до потомних класів, "0" ==> обов’язкова для реалізації в кожному похідному класі.
	Double - повертаємо значення у цьому форматі
	Посилання variables типу словника map: словник змінних string і їх значень double
		- map -> зберігає відсортовані пари ключ-значення зі швидким часом доступу
			🚀 Ключові методи std::map
			Метод				Що робить
			map.at(key)			доступ до елементу, кидає виняток, якщо нема
			map.find(name)		Шукає значення за ім’ям змінної
			map.first			Повертає саме назву змінної
			map.second			Повертає саме значення змінної

			map[key]			доступ до елементу, створює, якщо не існує
			count(key)			перевірка, чи є ключ
			insert({k, v})		вставка, якщо ще нема такого ключа
			erase(key)			видалити
			clear()				очистити все
			size()				кількість елементів
		- посилання дозволяє не копіювати всю map
	*/
	virtual double evaluate(const map<string, double>& variables) const = 0;// Обчислення значення виразу
	/*
	Повертає рядок, який зрозуміє людина
	Задаємо змінні, числа у функцію певної математичної операції
	Sum(new Constant(2), new Variable("x")) ==> "(2 + x)"
	Тестування: порівняння того, що отримано з тим, що обчислено
	*/
	virtual std::string toString() const = 0;// перетворення виразу на текстовий рядок для виводу
	/*
	Ключова деталь - клонування об'єктів, якими ми користуємось
		Expression* copy = new Expression(*expr); // ❌ НЕПРАЦЮЄ: Expression — абстрактний
		Sum* s1 = new Sum(a, b);
		Sum* s2 = new Sum(a, b); // ❌ обидва Sum використовують ті самі підвирази
		- Видалення s1 — вб'є a і b
		- s2 залишиться з битими посиланнями

	Ми не знаємо точний тип під час компіляції
	Не можна просто зробити *e2 = *e1; — бо тип може бути будь-яким
	Правильний спосіб копіювання: Expression* copy = original->clone();
	*/
	virtual Expression* clone() const = 0;// глибоке копіювання об’єкта, на який вказує вказівник Expression*, з урахуванням його реального (похідного) типу
	
	virtual void setLeft(Expression* l) {
		throw logic_error("Not a binary operator");
	}
	virtual void setRight(Expression* r) {
		throw logic_error("Not a binary operator");
	}
	virtual bool hasLeft() const { return false; }
	virtual bool hasRight() const { return false; }

	virtual ~Expression() {}
};
/*
Formula — це обгортка навколо виразу, а не саме "вираз". 
Вона не представляє новий тип алгебраїчного оператора, а лише власника або менеджера дерева.
Тому, хочу, методи і схожі, але вона не наслідує Expression
*/
// Так а нашо цей клас?
class Formula
{
private:
	Expression* expression;
public:
	Formula(Expression* e) : expression(e->clone()) {}
	~Formula() { delete expression; }

	double evaluate(const map<string, double>& vars) const { return expression->evaluate(vars); }
	string toString() const { return expression->toString(); }
	Formula(const Formula& other) : expression(other.expression->clone()) {};
	Formula& operator=(const Formula& other)	// для перезапису формули, при додаванні нового елемента
	{
		if (this != &other)
		{
			delete expression;
			expression = other.expression->clone();
		}
		return *this;
	} 

};

/*
1. Наслідує Expression, щоб бути частиною дерева виразів — BinaryOperation є виразом.
2. Призначає значенння для операцій
3. Видаляє призначені дані
4. Щоб не прописувати таку функцію у кожному класі операції, але всі вони це потребують
*/
// Базовий клас для всіх бінарних операторів (Sum, Product, Power тощо)
class BinaryOperation : public Expression {
protected:
	Expression* left = nullptr;   // лівий підвираз
	Expression* right = nullptr;  // правий підвираз
public:
	// Деструктор: очищає пам'ять (рекурсивно)
	~BinaryOperation() override {
		delete left;
		delete right;
	}
	// Призначає новий лівий підвираз. Якщо старий є — видаляє
	void setLeft(Expression* l) override {
		if (left) delete left; // Перевіряє, чи вказівник не nullptr
		left = l;
	}
	// Призначає новий правий підвираз. Якщо старий є — видаляє
	void setRight(Expression* r) override {
		if (right) delete right;
		right = r;
	}
	// Чи лівий підвираз уже заданий?
	bool hasLeft() const override {
		return left != nullptr;
	}
	// Чи правий підвираз уже заданий?
	bool hasRight() const override {
		return right != nullptr;
	}
};


// Змінна
class Variable : public Expression
{
private:
	string name;
public:
	Variable(const string& n) : name(n) {};
	double evaluate(const std::map<std::string, double>& v) const override { // return v.at(name); <- теж можна, але нема перевірки тоді
		auto it = v.find(name);
		if (it == v.end()) // Якщо не знайшли => кінець словника:
			throw std::runtime_error("Variable not found: " + name);
		return it->second; //
	}
	string toString() const { return name; };
	Expression* clone() const override { return new Variable(name); };
};
// Число
class Constant : public Expression
{
private:
	double value;
public:
	Constant(double v) : value(v) {};
	double evaluate(const map<string, double>& v) const override { return value; };
	// ЗРОБИТИ ТАК, ЩОБ БАГАТО НУЛЬІВ ПІСЛЯ КОМИ НЕ БУЛО ))
	string toString() const override { return to_string(value); }; // static_cast працює з простими, логічними типами
	Expression* clone() const override { return new Constant(value); };
};

// Сума +
class Sum : public BinaryOperation //Expression
{
private:
	Expression* left;
	Expression* right;
public:
	// Sum(Expression* l, Expression* r) : left(l->clone()), right(r->clone()) {};
	Sum(Expression* l = nullptr, Expression* r = nullptr) : left(l->clone()), right(r->clone()) {};
	~Sum() { delete left; delete right; }; // скористалися, і готуємо для нових
	string toString() const override
	{
		return "(" + left->toString() + " + " + right->toString() + ")";
	};
	Expression* clone() const override { return new Sum(left, right); };
	double evaluate(const map<string, double>& v) const override { return left->evaluate(v) + right->evaluate(v); }
};
// Множення *
class Product : public BinaryOperation //Expression
{
private:
	Expression* left;
	Expression* right;
public:
	Product(Expression* l = nullptr, Expression* r = nullptr) : left(l->clone()), right(r->clone()) {};
	~Product() { delete left; delete right; };
	string toString() const override { return "(" + left->toString() + " * " + right->toString() + ")"; };
	Expression* clone() const override { return new Product(left, right); };
	double evaluate(const map<string, double>& v) const override { return left->evaluate(v) * right->evaluate(v); };
};
// Степінь ^
class Power : public BinaryOperation //Expression
{
private :
	Expression* left;
	Expression* right;
public:
	Power(Expression* l = nullptr, Expression* r = nullptr) : left(l->clone()), right(r->clone()) {};
	~Power() { delete left; delete right; };
	string toString() const override { return "(" + left->toString() + " ^ " + right->toString() + ")"; };
	Expression* clone() const override { return new Power(left, right);};
	double evaluate(const map<string, double>& v)const override { double baze = left->evaluate(v); double exponent = right->evaluate(v); return pow(baze, exponent); };
};

// Керує створенням виразу
class ExpressionBuilder
{
public:
	vector<Expression*> tree;								// дерево виразів (LIFO: Last-In, First-Out)
	ExpressionBuilder() {};
	void pushOperand(Expression* op) 						// для змінної або числа
	{
		tree.push_back(op);
	}
	void pushOperator(Expression* op)						// для операції
	{
		if (tree.size() < 2)								// маємо заповнити цим значенням одну з комірок дії, яка потребує мінімум два значенння
			throw runtime_error("Not enough operands for binary operator");

		Expression* right = tree.back(); tree.pop_back();	// right = останній елемент;	видаляємо його: tree.pop_back()
		Expression* left = tree.back(); tree.pop_back();	// left = останній елемент;		видаляємо його: tree.pop_back()
		op->setLeft(left);									// передаємо значенння у лівий операнд
		op->setRight(right);								// передаємо значенння у правий операнд
		tree.push_back(op);									// Готовий вираз — назад у стек
	}
	Expression* getFinalExpression() const					// повертає готове дерево
	{
		if (tree.size() == 1) {
			throw std::runtime_error("Expression tree is not complete");
		}
		return tree.back();
	}
	void toString() const
	{
		if (tree.empty())
		{
			cout << "Tree is empty" << endl;
		}
		else if (tree.size() == 1)
		{
			cout << "Expression: " << tree.back()->toString() << endl;
		}
		else
		{
			cout << "[Incomplete expression, stack size = " << tree.size() << "]" << endl;
			for (size_t i = 0; i < tree.size(); ++i) {
				cout << "| " << "[" << i << "]: " << tree[i]->toString() << " |" << "\t"; // (!) такий setw красивий для невеликої кількості символів
				// cout << setw(20) << "| " << "[" << i << "]: " << tree[i]->toString() << " |"; // (!) такий setw красивий для невеликої кількості символів
			}
		}
	}
	double result(const map<string, double>& vars) const
	{
		if (tree.size() == 1) {
			throw runtime_error("Expression is incomplete — cannot evaluate");
		}
		return tree.back()->evaluate(vars);
	}

};

#endif // !EXPRESSION_H