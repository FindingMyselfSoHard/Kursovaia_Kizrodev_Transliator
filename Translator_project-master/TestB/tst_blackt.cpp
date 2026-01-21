#include <QtTest>
#include <QtGui>
#include <QPushButton>
#include <QTextEdit>
#include <QLineEdit>
#include <QString>
#include "../IIB_BWTI2/mainwindow.h"

class TestLineEdit : public QObject
{
    Q_OBJECT

private:
    MainWindow *mainWindow;  // Указатель на главное окно

private slots:
    void initTestCase();     // Выполняется перед всеми тестами
    void cleanupTestCase();  // Выполняется после всех тестов
    void testLineEdit();     // Сам тест

};

void TestLineEdit::initTestCase()
{
    mainWindow = new MainWindow(nullptr);  // Создаем экземпляр главного окна
    mainWindow->show();  // Открываем окно, если это необходимо
}

void TestLineEdit::cleanupTestCase()
{
    delete mainWindow;  // Удаляем окно после тестов
}

void TestLineEdit::testLineEdit()
{
    // Ищем виджет QLineEdit по имени
    QLineEdit *lineEdit = mainWindow->findChild<QLineEdit *>("lineEdit_blackbox_vector");

    // Убедимся, что виджет найден
    QVERIFY(lineEdit != nullptr);

    // Тестируем ввод текста
    QString testText = "10";
    QTest::keyClicks(lineEdit, testText);
    QCOMPARE(lineEdit->text(), testText);

    lineEdit->clear();
    testText = "20";
    QTest::keyClicks(lineEdit, testText);
    QCOMPARE(lineEdit->text(), testText);

    lineEdit->clear();
    testText = "20.1";
    QTest::keyClicks(lineEdit, testText);
    QCOMPARE(lineEdit->text(), testText);

    //Fail situation
    lineEdit->clear();
    testText = "20.1 50,1";
    QTest::keyClicks(lineEdit, testText);
    QCOMPARE(lineEdit->text(), testText);



    // Cheking the second lineEdit
    lineEdit->clear();
    testText = "20.1 50.1";
    QTest::keyClicks(lineEdit, testText);
    QLineEdit *lineEdit_2 = mainWindow->findChild<QLineEdit *>("lineEdit_find_num");
    QString testText2 = "1";
    QTest::keyClicks(lineEdit_2, testText2);
    QCOMPARE(lineEdit_2->text(), testText2);


    //Cheking output information

    lineEdit->clear();
    lineEdit_2->clear();
    testText = "20.1 50.1";
    QTest::keyClicks(lineEdit, testText);
    testText2 = "1";
    QTest::keyClicks(lineEdit_2, testText2);
    QTextEdit *testTextEdit = mainWindow->findChild<QTextEdit *>("textEdit");
    QString testText3 = "Числа больше введенного: 20.1, 50.1\nИх индексы: 0, 1\nИх количество: 2";

    QPushButton* button_test = mainWindow->findChild<QPushButton *>("pushButton");
    QTest::mouseClick(button_test, Qt::LeftButton);
    QCOMPARE(testTextEdit->toPlainText(), testText3);

    // Дополнительный тест: Очистка текстового поля
    lineEdit->clear();
    QCOMPARE(lineEdit->text(), QString());
    lineEdit_2->clear();
    QCOMPARE(lineEdit_2->text(), QString());    // Проверяем, что текстовое поле пустое
}

QTEST_MAIN(TestLineEdit)

#include "tst_blackt.moc"
