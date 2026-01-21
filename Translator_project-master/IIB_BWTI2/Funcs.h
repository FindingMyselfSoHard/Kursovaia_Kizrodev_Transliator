#ifndef FUNCS_H
#define FUNCS_H

#include "Libs.h"

QStringList splitValidTokens(const QString &input) {
    // Regular expression to match valid state names
    QRegularExpression validSymbols("\\b(?:IDENTIFIER|START_ASSIGN|ASSIGN|LPAREN|RPAREN|OPERATOR|NUMBER|SEMICOLON|ERROR|END|START_HEX|X_OF_HEX|HEX|COMM|UNKNOWN)\\b");

    // Split the input string by spaces and filter for valid symbols
    QStringList tokens = input.split(" ");
    tokens.removeAll("");
    QStringList validTokens;

    for (const QString &token : tokens) {
        QRegularExpressionMatch match = validSymbols.match(token);
        if (match.hasMatch()) {
            validTokens.append(token);
        }
    }

    return validTokens;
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
template <typename T>
QString listToString(const std::list<T> &floatList) {
    // Создаем QStringList для хранения строковых представлений чисел
    QStringList stringList;

    // Преобразуем каждый элемент QList<float> в QString и добавляем в QStringList
    for (T number : floatList) {
        stringList << QString::number(number);
    }

    // Объединяем все строки в одну с разделителем (например, запятой)
    return stringList.join(", ");
}

QStringList tokenize(const QString &input)
{
    QRegularExpression re("\\s*(:=|\\+|\\-|\\*|\\(|\\)|\\/|0x[0-9A-Fa-f]+|\\d+|[a-zA-Z]+)");
    QRegularExpressionMatchIterator i = re.globalMatch(input);

    QStringList tokens;
    while (i.hasNext()) {
        QRegularExpressionMatch match = i.next();
        if (match.hasMatch()) {
            QString token = match.captured(1);
            QString definition;

            // Определяем тип токена и добавляем определение
            if (token == ":=") {
                definition = "Определение";
            } else if (token == "+" || token == "-" || token == "*" || token == "/") {
                definition = "Оператор";
            } else if (token == "(" || token == ")") {
                definition = "Скобка";
            } else if (token.startsWith("0x")) {
                definition = "Шестнадцатеричное число";
            } else if (token.contains(QRegularExpression("\\d+"))) {
                definition = "Число";
            } else if (token.contains(QRegularExpression("[a-zA-Z]+"))) {
                definition = "Переменная";
            } else {
                definition = "Неизвестный токен";
            }

            tokens.append(token + " | " + definition);
        }
    }

    return tokens;
}

void populateTreeWidgetWithLevels(QTreeWidget* treeWidget, const QStringList& tokens, int& expressionCounter, QString str) {

    QTreeWidgetItem* currentParentItem = nullptr;  // Текущий родительский элемент
    QList<QTreeWidgetItem*> levelStack;  // Стек для отслеживания уровней вложенности
    int groupCounter = 1;  // Счётчик для групп

    QTreeWidgetItem* expressionItem = nullptr;  // Текущий элемент выражения
    int i = 0;
    for (const QString& token : tokens) {
        while(true)
            if (str[i] == ' ') {
                i++;
            } else {
                break;
            }
        if (token == "LPAREN") {
            // Если встречена открывающая скобка, создаём новую группу
            QTreeWidgetItem* newItem = new QTreeWidgetItem();
            newItem->setText(0, "Parentasis " + QString::number(groupCounter++));  // Присваиваем группе номер

            if (currentParentItem) {
                currentParentItem->addChild(newItem);  // Добавляем как дочерний элемент к текущему
            } else {
                expressionItem->addChild(newItem);  // Если это выражение, добавляем как дочерний элемент
            }

            // Переходим на новый уровень, сохраняем текущий элемент
            levelStack.push_back(currentParentItem);  // Сохраняем текущий элемент
            currentParentItem = newItem;  // Теперь текущий родитель — это новая группа
        } else if (token == "RPAREN") {
            i++;
            // Если встречена закрывающая скобка, возвращаемся на предыдущий уровень
            if (!levelStack.isEmpty()) {
                currentParentItem = levelStack.takeLast();  // Возвращаемся к предыдущему родительскому элементу
            }
        } else if (token == "ENDSYN") {
            // Если встречен символ ";", начинаем новое выражение
            currentParentItem = nullptr;
            expressionItem = nullptr;
        } else if(token == "ERROR" || token == "UKNOWN"){
            // Если это не скобка и не ";", проверяем, не начали ли мы новое выражение
            if (!expressionItem) {
                // Создаём новый элемент для выражения
                expressionItem = new QTreeWidgetItem();
                expressionItem->setText(0, "EX" + QString::number(expressionCounter));  // Присваиваем выражению номер
                expressionCounter++;
                qDebug() << "Info about exp count: " << QString::number(expressionCounter);
                treeWidget->addTopLevelItem(expressionItem);  // Добавляем как корневой элемент для выражения
            }
            QTreeWidgetItem* newItem = new QTreeWidgetItem();
            if (i < str.size() )
                newItem->setText(0, token + " - " + str[i]);
            else
                newItem->setText(0, token);

            if (currentParentItem) {
                currentParentItem->addChild(newItem);  // Добавляем как дочерний элемент
            } else {
                expressionItem->addChild(newItem);  // Добавляем в выражение, если это верхний уровень
            }
            break;
        } else {
            // Если это не скобка и не ";", проверяем, не начали ли мы новое выражение
            if (!expressionItem) {
                // Создаём новый элемент для выражения
                expressionItem = new QTreeWidgetItem();
                expressionItem->setText(0, "EX" + QString::number(expressionCounter));  // Присваиваем выражению номер
                expressionCounter++;
                qDebug() << "Info about exp count: " << QString::number(expressionCounter);
                treeWidget->addTopLevelItem(expressionItem);  // Добавляем как корневой элемент для выражения
            }

            // Добавляем элемент на текущем уровне
            QTreeWidgetItem* newItem = new QTreeWidgetItem();
            if (i < str.size())
                newItem->setText(0, token + " - " + str[i]);
            else
                newItem->setText(0, token);

            if (currentParentItem) {
                currentParentItem->addChild(newItem);  // Добавляем как дочерний элемент
            } else {
                expressionItem->addChild(newItem);  // Добавляем в выражение, если это верхний уровень
            }
        }
        i++;
    }

    // Спускаемся на самый нижний уровень после завершения обработки
    if (!levelStack.isEmpty()) {
        currentParentItem = levelStack.last();
    }
}


float* convertQStringToFloatArray(QString &str, size_t &size) {

    // Удаляем лишние пробелы и знаки "-" и "." без цифр рядом
    str = str.replace(QRegularExpression("\\s+"), " ");  // Замена нескольких пробелов на один
    // Убираем лишние минусы, оставляем только один перед числом
    str = str.replace(QRegularExpression("-{2,}(?=\\d)"), "-");  // Заменяем несколько "-" перед числом на один "-"
    str = str.replace(QRegularExpression("(?<=\\s|^)-(?=\\s|$)"), "");  // Удаляем одиночные знаки "-" без цифр
    str = str.replace(QRegularExpression("(?<!\\d)\\."), "");  // Удаляем одиночные точки без цифр

    QStringList stringList = str.split(" "); // Разделяем строку по пробелам

    // Удаляем пустые элементы из списка
    stringList.removeAll("");

    size = stringList.size();
    float* floatList = new float [size];
    int i = 0;

    // Проходим по каждому элементу
    for (QString& str : stringList) {
        // Заменяем запятые на точки
        str.replace(',', '.');
        // Конвертируем строку в float и добавляем в список
        bool ok;
        float value = str.toFloat(&ok);
        if (ok) {
            floatList[i] = value;
            i++;
        } else {
            qWarning() << "Не удалось преобразовать строку:" << str;
        }
    }

    size = i;  // Обновляем размер с учётом успешно преобразованных элементов
    return floatList;
}

QString transform(const QString &input) {
    QString output = input;


    // Замена идентификаторов (букв x, y и т.д.)
    QRegularExpression identifierRegex(R"(\b[a-zA-Z_][a-zA-Z0-9_]*\b)");
    output.replace(identifierRegex, "<identifier>");

    // Замена ":=" на "<assignment>"
    output.replace(":=", "<assignment>");

    // Замена 16-ричных чисел (например, 0xA)
    QRegularExpression hexNumberRegex(R"(0x[0-9A-Fa-f]+)");
    output.replace(hexNumberRegex, "<hex number>");

    // Замена чисел
    QRegularExpression numberRegex(R"(\b\d+\b)");
    output.replace(numberRegex, "<number>");

    // Замена знаков операций (+, -, *, /)
    QRegularExpression operationRegex(R"([\+\-\*/])");
    output.replace(operationRegex, "<operation>");

    return output;
}

#endif // FUNCS_H
