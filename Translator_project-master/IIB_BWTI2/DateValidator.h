#ifndef DATEVALIDATOR_H
#define DATEVALIDATOR_H

#include <QString>
#include <QRegularExpression>
#include <QDebug>

class DateValidator {
public:
    // Конструктор
    DateValidator() {}

    // Метод проверки даты
    bool isValidDate(const QString& date) const {
        // Регулярное выражение для формата даты "дд.мм.гггг"
        QRegularExpression regex("^\\d{2}\\.\\d{2}\\.\\d{4}$");
        if (!regex.match(date).hasMatch()) {
            return false;
        }

        // Разделение строки даты на день, месяц и год
        QStringList parts = date.split(".");
        if (parts.size() != 3) {
            return false;
        }

        int day = parts[0].toInt();
        int month = parts[1].toInt();
        int year = parts[2].toInt();

        // Проверка корректности месяца
        if (month < 1 || month > 12) {
            return false;
        }

        // Определение количества дней в месяце
        int daysInMonth = getDaysInMonth(month, year);

        // Проверка корректности дня
        return day >= 1 && day <= daysInMonth;
    }

private:
    // Метод для определения количества дней в месяце
    int getDaysInMonth(int month, int year) const {
        switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 0; // Некорректный месяц
        }
    }

    // Метод для проверки високосного года
    bool isLeapYear(int year) const {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }
};

#endif // DATEVALIDATOR_H
