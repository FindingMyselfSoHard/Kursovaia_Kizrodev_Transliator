#ifndef OPTIMIZATIONTRIADS_H
#define OPTIMIZATIONTRIADS_H

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <stack>
#include <QString>
#include <map>
#include <cctype>
#include <functional>
#include <algorithm>


struct Triad {
    std::string operation;
    std::string arg1;
    std::string arg2;
    std::string result;
};

struct Const_argument {
    std::string arg;
    std::string identifier;
};

// Оптимизатор выражений
class ExpressionOptimizer {
public:

    static bool isNumber(const std::string& s) {
        return !s.empty() && std::all_of(s.begin(), s.end(), [](char c) { return std::isdigit(c); });
    }


    // Разбор выражения в триады
    static std::vector<Triad> parseExpressions(const std::string& expressions, std::vector<Triad>& existingTriads,
                                               std::vector<Const_argument>& constants) {
        std::vector<Triad> triads = existingTriads;
        int tempCounter = existingTriads.empty() ? 1 : getNextTempCounter(existingTriads);

        // Получение нового временного регистра
        auto getTempResult = [&]() {
            return "^" + std::to_string(tempCounter++);
        };

        // Обработка одного выражения
        auto processExpression = [&](const std::string& expression) {
            std::stack<std::string> operands;
            std::stack<std::string> operators;
            std::stack<std::string> results;
            std::string targetVariable;
            bool isAssignment = false;

            std::istringstream iss(expression);
            std::string token;
            while (iss >> token) {
                if (token == ":=") {
                    isAssignment = true;
                    targetVariable = operands.top();
                    operands.pop();
                }
                else if (isNumber(token)) {
                    operands.push(token);
                }
                else if (token == "+" || token == "-" || token == "*" || token == "/") {
                    operators.push(token);
                }
                else if (token == "(") {
                    operators.push(token);
                }
                else if (token == ")") {
                    while (!operators.empty() && operators.top() != "(") {
                        applyOperation(operators, operands, triads, getTempResult);
                    }
                    if (!operators.empty() && operators.top() == "(") {
                        operators.pop();
                    }
                }
                else {
                    operands.push(token);
                }
            }

            while (!operators.empty()) {
                applyOperation(operators, operands, triads, getTempResult);
            }

            // Если это присваивание, добавляем финальную триаду
            if (isAssignment) {
                triads.push_back({ "=", operands.top(), "", targetVariable });
                constants.push_back({operands.top(), targetVariable});
            }
        };

        // Разделение на отдельные выражения по `;`
        std::istringstream iss(expressions);
        std::string singleExpression;
        while (std::getline(iss, singleExpression, ';')) {
            singleExpression = trim(singleExpression);
            if (!singleExpression.empty()) {
                processExpression(singleExpression);
            }
        }

        existingTriads = triads;
        return triads;
    }

    // Оптимизация триад
    static void optimizeTriads(std::vector<Triad>& triads, std::vector<Const_argument>& constants) {
        std::map<std::pair<std::string, std::string>, std::string> computedValues;
        std::map<std::string, std::string> variableMapping;
        std::vector<Triad> optimizedTriads;
        for (auto& triad : triads) {
            for (auto& constant : constants) {
                if (triad.arg1 == constant.identifier) {
                    triad.arg1 = constant.arg;
                }
                if (triad.arg2 == constant.identifier) {
                    triad.arg2 = constant.arg;
                }
            }
        }
        for (auto& triad : triads) {
            if (isNumber(triad.arg1) && isNumber(triad.arg2)) {
                int result = 0;
                int arg1 = std::stoi(triad.arg1);
                int arg2 = std::stoi(triad.arg2);

                if (triad.operation == "+") result = arg1 + arg2;
                else if (triad.operation == "-") result = arg1 - arg2;
                else if (triad.operation == "*") result = arg1 * arg2;
                else if (triad.operation == "/") result = arg1 / arg2;

                triad.arg1 = std::to_string(result);
                triad.arg2 = "";
                triad.operation = "";
            }
            // Проверка на повторные вычисления
            auto key = std::make_pair(triad.arg1, triad.arg2);
            if (computedValues.find(key) != computedValues.end()) {
                std::string existingResult = computedValues[key];

                replaceResultInTriads(triads, triad.result, existingResult, computedValues);
                if (triad.operation == "=")
                    optimizedTriads.push_back(triad);
            }
            else {
                computedValues[key] = triad.result;
                optimizedTriads.push_back(triad);
            }
        }

        // Обновление ссылок на временные переменные
        for (auto& triad : optimizedTriads) {
            if (variableMapping.find(triad.arg1) != variableMapping.end()) {
                triad.arg1 = variableMapping[triad.arg1];
            }
            if (variableMapping.find(triad.arg2) != variableMapping.end()) {
                triad.arg2 = variableMapping[triad.arg2];
            }
        }

        triads = std::move(optimizedTriads);
    }


    // Вывод триад в новом формате
    void printTriads(std::vector<Triad>& triads) {
        savedStrings.clear();
        for (auto& triad : triads) {
            if (!triad.operation.empty()) {
                savedStrings.append(triad.result + ": " + triad.operation + " " + triad.arg1 + " " + triad.arg2 + "\n");
            }
            else {
                savedStrings.append(triad.arg2 + ": (" + triad.result + " " + triad.arg1 + ");" + "\n");
            }
        }
    }
    QString getSavedString () {
        return savedStrings;
    }

private:
    QString savedStrings;
    static void applyOperation(std::stack<std::string>& operators, std::stack<std::string>& operands,
                               std::vector<Triad>& triads, std::function<std::string()> getTempResult) {
        std::string op = operators.top();
        operators.pop();
        std::string arg2 = operands.top();
        operands.pop();
        std::string arg1 = operands.top();
        operands.pop();

        std::string tempResult = getTempResult();
        triads.push_back({ op, arg1, arg2, tempResult });
        operands.push(tempResult);
    }

    static void replaceResultInTriads(std::vector<Triad>& triads, const std::string& oldResult, const std::string& newResult,
                                      std::map<std::pair<std::string, std::string>, std::string> computedValues) {
        for (auto& triad : triads) {
            if (triad.operation == "=") {
                bool chek_oper = true;
                for (auto& triad1 : triads) {
                    if (triad.arg1 == triad1.result) {
                        chek_oper = false;
                        break;
                    }
                }
                if (chek_oper) {
                    triad.arg1 = newResult;
                }
            }
            else if (triad.arg1 == oldResult) {
                triad.arg1 = newResult;
            }
            else if (triad.arg2 == oldResult) {
                triad.arg2 = newResult;
            }
            else if (triad.result == oldResult) {
                triad.result = newResult;
            }
            if (triad.operation == "/" || triad.operation == "*" || triad.operation == "-" || triad.operation == "+") {
                bool chek_oper = true;

                for (auto& triad1 : triads) {
                    if (triad.arg2 == triad1.result) {
                        chek_oper = false;
                        break;
                    }
                }

                if (chek_oper) {
                    if (!isNumber(triad.arg2))
                        triad.arg2 = newResult;
                    for (auto& triad1 : triads) {
                        auto key = std::make_pair(triad1.arg1, newResult);
                        if (computedValues.find(key) != computedValues.end()) {
                            triad.arg1 = triad1.arg1;
                            break;
                        }
                    }
                }

            }

        }
    }


    static std::string trim(const std::string& s) {
        auto start = s.begin();
        while (start != s.end() && std::isspace(*start)) {
            start++;
        }

        auto end = s.end();
        do {
            end--;
        } while (std::distance(start, end) > 0 && std::isspace(*end));

        return std::string(start, end + 1);
    }

    static int getNextTempCounter(const std::vector<Triad>& triads) {
        int maxCounter = 0;
        for (const auto& triad : triads) {
            if (!triad.result.empty() && triad.result[0] == '^') {
                maxCounter = std::max(maxCounter, std::stoi(triad.result.substr(1)));
            }
        }
        return maxCounter + 1;
    }

};

#endif // OPTIMIZATIONTRIADS_H
