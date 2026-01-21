#include <QCoreApplication>
#include <QtTest>
#include <QtGui>
#include <QPushButton>
#include <QTextEdit>
#include <QLineEdit>
#include <QString>
#include "../IIB_BWTI2/mainwindow.h"
#include "../IIB_BWTI2/SecondLex.h"



class TestLex : public QObject
{
    Q_OBJECT

public:
    TestLex();
    ~TestLex();

private slots:
    void initTestCase();     // Выполняется перед всеми тестами
    void testClassWork();  // Выполняется после всех тестов
    void testInputInfo();
    void cleanupTestCase();
private:
    MainWindow* mainWindow;
};

TestLex::TestLex() {

}

void TestLex::initTestCase() {
    mainWindow = new MainWindow(nullptr);
    mainWindow->show();
}

TestLex::~TestLex() {}

void TestLex::testInputInfo() {
    // Ищем виджет QLineEdit по имени
    QLineEdit *lineEdit = mainWindow->findChild<QLineEdit *>("lineEdit_lex");
    QTextEdit *textEdit = mainWindow->findChild<QTextEdit *>("textEdit_3");
    QPushButton *pushButton = mainWindow->findChild<QPushButton *>("pushButton_3");


    // Убедимся, что виджеты найдены
    QVERIFY(lineEdit != nullptr);
    QVERIFY(textEdit != nullptr);
    QVERIFY(pushButton != nullptr);

    // Первая проверка при условии ввода без ошибок
    QString teststrInput = "C://QTTestFiles/test.txt";
    QString teststrOutput = "y := 2; \n"
                            "Lexical analyser result:\n"
                            "End of processing.\n\n"
                            "Syntaxsis analyser result:\n"
                            "End of processing.\n\n"
                            "z := 2 + y;\n"
                            "Lexical analyser result:\n"
                            "End of processing.\n\n"
                            "Syntaxsis analyser result:\n"
                            "End of processing.\n";
    QTest::keyClicks(lineEdit, teststrInput);
    QCOMPARE(lineEdit->text(), teststrInput);
    QTest::mouseClick(pushButton, Qt::LeftButton);
    QCOMPARE(textEdit->toPlainText(), teststrOutput);

    // Вторая проверка с делением на 0
    teststrInput = "C://QTTestFiles/test_2.txt";
    teststrOutput = "y := ( ( 2 + 3) * 3) + 2 / 0; \n"
                    "Lexical analyser result:\n"
                    "Unexpected input. Current state: S1\n\n"
                    "Syntaxsis analyser result:\n"
                    "Unexpected input. Current state: ERROR\n\n"
                    "z := 2 + y;\n"
                    "Lexical analyser result:\n"
                    "End of processing.\n\n"
                    "Syntaxsis analyser result:\n"
                    "End of processing.\n";
    lineEdit->clear();
    QTest::keyClicks(lineEdit, teststrInput);
    QCOMPARE(lineEdit->text(), teststrInput);
    QTest::mouseClick(pushButton, Qt::LeftButton);
    QCOMPARE(textEdit->toPlainText(), teststrOutput);

    // Третья проверка с открывающей скобкой без закрывающей.
    teststrInput = "C://QTTestFiles/test_3.txt";
    teststrOutput = "y := ( 2 + 3 * 3 + 2; \n"
                    "Lexical analyser result:\n"
                    "End of processing.\n\n"
                    "Syntaxsis analyser result:\n"
                    "Number of parentasis is not the same!\n\n"
                    "z := 2 + y;\n"
                    "Lexical analyser result:\n"
                    "End of processing.\n\n"
                    "Syntaxsis analyser result:\n"
                    "End of processing.\n";
    lineEdit->clear();
    QTest::keyClicks(lineEdit, teststrInput);
    QCOMPARE(lineEdit->text(), teststrInput);
    QTest::mouseClick(pushButton, Qt::LeftButton);
    QCOMPARE(textEdit->toPlainText(), teststrOutput);

    // Четвертая проверка только с закрывающей скобкой
    teststrInput = "C://QTTestFiles/test_4.txt";
    teststrOutput = "y := 2 + 3 * 3 ) + 2; \n"
                    "Lexical analyser result:\n"
                    "End of processing.\n\n"
                    "Syntaxsis analyser result:\n"
                    "Unexpected input. Current state: ERROR\n";
    lineEdit->clear();
    QTest::keyClicks(lineEdit, teststrInput);
    QCOMPARE(lineEdit->text(), teststrInput);
    QTest::mouseClick(pushButton, Qt::LeftButton);
    QCOMPARE(textEdit->toPlainText(), teststrOutput);


    // Проверка неправильного шестнадцатеричного числа
    teststrInput = "C://QTTestFiles/test_5.txt";
    teststrOutput = "x := (2 + 3 + 0xG);\n"
                    "Lexical analyser result:\n"
                    "Unexpected input. Current state: S1\n\n"
                    "Syntaxsis analyser result:\n"
                    "Unexpected input. Current state: ERROR\n";
    lineEdit->clear();
    QTest::keyClicks(lineEdit, teststrInput);
    QCOMPARE(lineEdit->text(), teststrInput);
    QTest::mouseClick(pushButton, Qt::LeftButton);
    QCOMPARE(textEdit->toPlainText(), teststrOutput);

    // Проверка отсутствия знака операции
    teststrInput = "C://QTTestFiles/test_6.txt";
    teststrOutput = "x := 2 3 * x0A;\n"
                    "Lexical analyser result:\n"
                    "Unexpected input. Current state: S1\n\n"
                    "Syntaxsis analyser result:\n"
                    "Unexpected input. Current state: ERROR\n";
    lineEdit->clear();
    QTest::keyClicks(lineEdit, teststrInput);
    QCOMPARE(lineEdit->text(), teststrInput);
    QTest::mouseClick(pushButton, Qt::LeftButton);
    QCOMPARE(textEdit->toPlainText(), teststrOutput);

    // Проверка неправильного идентификатора
    teststrInput = "C://QTTestFiles/test_7.txt";
    teststrOutput = "x := (2 + 3 * 2xA);\n"
                    "Lexical analyser result:\n"
                    "Unexpected input. Current state: S1\n\n"
                    "Syntaxsis analyser result:\n"
                    "Unexpected input. Current state: ERROR\n";
    lineEdit->clear();
    QTest::keyClicks(lineEdit, teststrInput);
    QCOMPARE(lineEdit->text(), teststrInput);
    QTest::mouseClick(pushButton, Qt::LeftButton);
    QCOMPARE(textEdit->toPlainText(), teststrOutput);

    // Проверка пустого выражения
    teststrInput = "C://QTTestFiles/test_8.txt";
    teststrOutput = "x := ();\n"
                    "Lexical analyser result:\n"
                    "End of processing.\n\n"
                    "Syntaxsis analyser result:\n"
                    "End of processing.\n";
    lineEdit->clear();
    QTest::keyClicks(lineEdit, teststrInput);
    QCOMPARE(lineEdit->text(), teststrInput);
    QTest::mouseClick(pushButton, Qt::LeftButton);
    QCOMPARE(textEdit->toPlainText(), teststrOutput);


}

void TestLex::cleanupTestCase(){
    delete mainWindow;
}

void TestLex::testClassWork() {
    //Тест простого выражения
    std::string expr = "x := 2 + 3;";
    FiniteAutomaton evaluator;
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "End of processing.\n");

    // Тест выражения с переменной
    expr = "y := x * 4;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "End of processing.\n");

    /*
    // Тест выражения с шестнадцатеричным числом
    expr = "z := 0xA + 0x10;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "End of processing.\n");
    */

    //Ошибка: Ожидался идентификатор (пустое выражение)
    expr = ":= 3;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "Unexpected input. Current state: S1\n");

    // Ошибка: Ожидалось присваивание ':='
    expr = "x + 3;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "Unexpected input. Current state: S1\n");

    // Ошибка: Недопустимые символы после числа
    expr = "x := 2xA;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "Unexpected input. Current state: S1\n");

    // Ошибка: Лишняя закрывающая скобка
    expr = "x := 2 + 3);";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "End of processing.\n");

    // Шестнадцатеричное число с некорректным символом
    expr = "x := 0xG;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "Unexpected input. Current state: S1\n");

    //Ошибка: Деление на ноль
    expr = "x := 10 / 0;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "Unexpected input. Current state: S1\n");

    //Ошибка: Отсутствие оператора между числами
    expr = "x := 2 2;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "End of processing.\n");

    // Тест выражений с операциями разного приоритета
    expr = "x := 2 + 3 * 4;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "End of processing.\n");;

    // Тест выражений с изменением приоритета операций с помощью скобок
    expr = "x := ( 2 + 3 ) * 4;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "End of processing.\n");

    // Использование ранее объявленных переменных
    expr = "y := x + 5;";
    evaluator.processInput(expr);
    QCOMPARE(evaluator.getString(), "End of processing.\n");

}

QTEST_MAIN(TestLex)

#include "tst_testlex.moc"
