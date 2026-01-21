#ifndef LEXANALISYS_H
#define LEXANALISYS_H

#include <iostream>
#include <QTreeWidget>
#include <QStringList>
#include "mainwindow.h"
#include <sstream>
#include <map>
#include <cctype>
#include <iomanip>
#include <string>
#include <map>
#include <QString>
#include <fstream>
#include <QDebug>


class ExpressionEvaluator {
public:
    ExpressionEvaluator() {
        error_res = "";
        result_of_prog[0] = "Ошибка: ожидался идентификатор\n";
        result_of_prog[1] = "Ошибка: ожидалось ':='\n";
        par_chek_var = 0;
    }

    ExpressionEvaluator(std::string expr) {
        error_res = "";
        result_of_prog[0] = "Ошибка: ожидался идентификатор\n";
        result_of_prog[1] = "Ошибка: ожидалось ':='\n";
        par_chek_var = 0;
        chek_result = evaluate(expr);
    }

    int evaluate(std::string expression) {
        expression = addSpacesAroundBrackets(expression);
        std::istringstream iss(expression);
        std::string token;

        // Обработка идентификаторов или оператора присваивания
        if (!(iss >> token) || !isIdentifier(token)) {
            return 0;
        }

        std::string identifier = token;

        if (!(iss >> token) || token != ":=") {
            return 1;
        }

        double value = evaluateExpression(iss);
        if(error_res == "") {
            saved_id = identifier;
            variables[identifier] = value;
            saved_value = value;
        }
        else {
            saved_id = identifier;
            variables[identifier] = 0;
            saved_value = 0;
        }

        result_of_prog[2] = saved_id + " = " + std::to_string(saved_value) + "\n";
        return 2;
    }

    void WorkingLexAnalys(std::string expr) {
        par_chek_var = 0;
        chek_result = evaluate(expr);
    }

    QString GetResultOfExpr() {
        par_chek_var = 0;
        qDebug() << syntax_std;
        syntax_std="\n";
        if (error_res == "")
            return QString::fromStdString(result_of_prog[chek_result]);
        else {
            std::string tdd_str = error_res;
            error_res = "";
            return QString::fromStdString(tdd_str);
        }
    }

    ~ExpressionEvaluator() {
        variables.clear();
    }

    QStringList getTokens(const std::string& expression) {
        QStringList tokens;
        std::string spacedExpr = addSpacesAroundBrackets(expression);  // Вставляем пробелы для более удобного разбиения
        std::istringstream iss(spacedExpr);
        std::string token;

        while (iss >> token) {
            tokens << QString::fromStdString(token);
        }

        return tokens;
    }

private:
    std::string error_res;
    std::map<std::string, double> variables;
    std::string saved_id;
    double saved_value;
    int chek_result;
    int par_chek_var;
    std::string result_of_prog[3];
    std::string syntax_std = "\n";
    QStringList output_table;

    bool isIdentifier(const std::string& token) {
        return isalpha(token[0]);
    }

    double evaluateExpression(std::istringstream& iss) {
        return parseTerm(iss);
    }

    double parseTerm(std::istringstream& iss) {
        double value = parseFactor(iss);  // Парсим первый операнд

        std::string op;
        while (iss >> op) {
            qDebug() << "Operation: " << op;
            if (op == "*" || op == "/") {
                double nextValue = parseFactor(iss);  // Получаем следующий операнд
                if (op == "*") {
                    value *= nextValue;
                } else {
                    if (nextValue == 0) {
                        if(error_res == "") {
                            error_res = "Sintacsys Error!\nDivision by zero -> " + std::to_string(value) + op + std::to_string(nextValue) + "\n";
                        }
                        return 0;
                    }
                    value /= nextValue;
                }
            }
            else if (op == "+" || op == "-") {
                // Если оператор сложения или вычитания, сохраняем значение,
                // но сначала нужно обработать остальную часть выражения
                double nextValue = parseTerm(iss); // Изменение на рекурсивный вызов для обработки
                value = (op == "+") ? value + nextValue : value - nextValue;
                break; // Выходим из цикла, так как обработали всю часть выражения
            }
            else if (is_number(op)) {
                if (error_res.empty()) {
                    error_res = "Sintacsys Error!\nMissing operation between numbers\n";
                }
                break;
            }
            else if (op == ")" && par_chek_var == 0) {
                if(error_res.empty()) {
                    error_res = "Sintacsys Error!\nExpected opening parenthesis\n";
                    return 0;
                }
            }
            else if (op == ")" && par_chek_var > 0) {
                iss.putback(op[0]);
                par_chek_var -= 1;
                break;
            }
            else {
                iss.putback(op[0]);  // Возврат символа обратно в поток
                break;
            }
        }
        return value;
    }

    bool is_number(const std::string& s)
    {
        std::string::const_iterator it = s.begin();
        while (it != s.end() && std::isdigit(*it)) ++it;
        return !s.empty() && it == s.end();
    }

    double parseFactor(std::istringstream& iss) {
        std::string token;
        iss >> token;

        qDebug() << token;

        // Обработка открывающей скобки
        if (token == "(") {
            par_chek_var += 1;
            // Рекурсивный вызов для вычисления выражения внутри скобок
            double value = evaluateExpression(iss);
            iss >> token;
            if (token != ")" ) {
                if(error_res == "")
                    error_res = "Sintacsys Error!\nExpected closing parenthesis\n";
            }
            if (value == 0 && iss.peek() == ')') {
                if (error_res.empty())
                    error_res = "Sintacsys Error!\nEmpty parentheses detected\n";
            }
            return value;
        }

        // Если это не скобка, проверяем на число или идентификатор
        if (token.find("0x") == 0) { // Проверка на шестнадцатеричное число
            return hexToDecimal(token);
        } else if (isIdentifier(token)) { // Проверка на идентификатор
            return variables[token]; // Возврат значения переменной
        }
        if (token[0] != '0' && token[1] == 'x')
            if (error_res.empty()) {
                error_res = "LexError!\nError: Hexadecimal number must start with '0x'. Found '" + token + "' instead.\n";
                return 0;
            }
        if (isalpha(token[0]))
            if (error_res.empty())
            {
                error_res = "LexError!\nError: Hexadecimal number must start with '0x' -> '" + token + "'\n";
                return 0;
            }
        // Преобразование строки в число
        try {
            double value = std::stod(token); // Преобразование строки в число

            // Проверяем на наличие недопустимых символов после числа
            if (iss.peek() == 'x' || iss.peek() == 'X') {
                iss.get(); // Пропустить символ 'x'
                std::string invalidToken;
                iss >> invalidToken;
                if (error_res.empty()) {
                    error_res = "LexError!\nInvalid identifier\n";
                }
                return 0;
            }

            // Проверяем следующий символ после числа, возможно, это закрывающая скобка
            if (iss.peek() == ')') {  // Функция peek() позволяет заглянуть в поток, не извлекая символ
                iss.get();  // Извлекаем закрывающую скобку из потока
                if (error_res.empty())
                    error_res = "Sintacsys Error!\nUnexpected closing parenthesis after number\n";
            }

            return value;
        } catch (const std::invalid_argument& e) {
            if (error_res.empty())
                error_res = "LexError!\nError: Invalid token '" + token + "'.\n";
        }
        return 0;
    }

    double parseNumber(std::istringstream& iss) {
        std::string token;
        iss >> token;

        if (token.find("0x") == 0) { // проверка на шестнадцатеричное число
            return hexToDecimal(token);
        }
        else if (isIdentifier(token)) { // Проверка на идентификатор
            return variables[token]; // Возврат значения переменной
        }

        return std::stod(token);
    }

    double hexToDecimal(const std::string& hex) {
        // Проверяем, начинается ли число с "0x"
        if (hex.length() < 3 || hex[0] != '0') {
            if (error_res == "")
                error_res = "LexError!\nError: Hexadecimal number must start with '0x'. Found '" + hex + "' instead.\n";
            return 0;
        }
        // Пропускаем 0x
        std::string hexDigits = hex.substr(2);

        // Проверка на наличие недопустимых символов
        for (char c : hexDigits) {
            if (!isxdigit(c)) { // isxdigit проверяет, является ли символ допустимым шестнадцатеричным символом
                if (error_res == "")
                    error_res = "LexError!\nError: Invalid hexadecimal character '" + std::string(1, c) + "' in '" + hex + "'.\n";
                return 0;
            }
        }

        // Преобразование шестнадцатеричного числа в десятичное
        return std::stoi(hexDigits, nullptr, 16);
    }
    std::string addSpacesAroundBrackets(const std::string expression) {
        std::string modifiedExpression;
        for (size_t i = 0; i < expression.length(); ++i) {
            // Добавляем пробел перед открывающей скобкой, если его нет
            if (expression[i] == '(') {
                if (i > 0 && expression[i - 1] != ' ') {
                    modifiedExpression += ' ';
                }
                modifiedExpression += '(';
                // Добавляем пробел после, но только если следующий символ не пробел или скобка
                if (i + 1 < expression.length() && expression[i + 1] != ' ' && expression[i + 1] != ')') {
                    modifiedExpression += ' ';
                }
            }
            // Добавляем пробел после закрывающей скобки, если его нет
            else if (expression[i] == ')') {
                // Добавляем пробел перед закрывающей скобкой, если его нет
                if (i > 0 && expression[i - 1] != ' ') {
                    modifiedExpression += ' ';
                }
                modifiedExpression += ')';
                // Добавляем пробел после, но только если следующий символ не пробел или скобка
                if (i + 1 < expression.length() && expression[i + 1] != ' ' && expression[i + 1] != '(') {
                    modifiedExpression += ' ';
                }
            }
            else {
                modifiedExpression += expression[i];
            }
        }
        return modifiedExpression;
    }
};

#endif // LEXANALISYS_H
