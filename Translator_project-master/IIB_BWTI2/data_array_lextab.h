#ifndef DATA_ARRAY_LEXTAB_H
#define DATA_ARRAY_LEXTAB_H
#include <QString>

class TabInfo {
private:
    QStringList analyzers;
    QStringList descriptions;
public:
    TabInfo()
    {
        analyzers << "<переменная>" << "+" << "-" << "/" << "*" << "(" << ")" << "x0" << ":=";

        descriptions << "Хранит значение"
                     << "Операция сложения"
                     << "Операция вычитания"
                     << "Операция деления"
                     << "Операция умножения"
                     << "Открывающая скобка (обязательна закрывающая)"
                     << "Закрывающая скобка (обязательна открывающая)"
                     << "Обозначение шеснадцетиричного числа"
                     << "Обозначение присваивания";
    }
    QStringList get_an()
    {
        return analyzers;
    }
    QStringList get_desc()
    {
        return descriptions;
    }
};
#endif // DATA_ARRAY_LEXTAB_H
