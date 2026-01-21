#include <QtTest>
#include "../IIB_BWTI2/SyntaxAnalysis.h"
#include "../IIB_BWTI2/SecondLex.h"

class SyntaxTestsClass : public QObject
{
    Q_OBJECT

public:
    SyntaxTestsClass();
    ~SyntaxTestsClass();

private slots:
    void testClassWork();
    void testStack();
    void testSyntaxAnalysisAutomaton();
};

SyntaxTestsClass::SyntaxTestsClass() {}

SyntaxTestsClass::~SyntaxTestsClass() {}

void SyntaxTestsClass::testClassWork() {
    FiniteAutomaton automaton;
    SyntaxAnalysisAutomaton syntautomaton;
    string expr;

    expr = "x := 2 + 3;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "End of processing.\n");

    // Тест выражения с переменной
    expr = "y := x * 4;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "End of processing.\n");

    /*
    // Тест выражения с шестнадцатеричным числом
    expr = "z := 0xA + 0x10;";
    automaton.processInput(expr);
    QCOMPARE(syntautomaton.getResultString(), "End of processing.\n");
    */

    //Ошибка: Ожидался идентификатор (пустое выражение)
    expr = ":= 3;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "Unexpected input. Current state: ERROR\n");

    // Ошибка: Ожидалось присваивание ':='
    expr = "x + 3;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "Unexpected input. Current state: ERROR\n");

    // Ошибка: Недопустимые символы после числа
    expr = "x := 2xA;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "Unexpected input. Current state: ERROR\n");

    // Ошибка: Лишняя закрывающая скобка
    expr = "x := 2 + 3);";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "End of processing.\n");

    // Шестнадцатеричное число с некорректным символом
    expr = "x := 0xG;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "Unexpected input. Current state: ERROR\n");

    //Ошибка: Деление на ноль
    expr = "x := 10 / 0;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "Unexpected input. Current state: ERROR\n");

    //Ошибка: Отсутствие оператора между числами
    expr = "x := 2 2;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "End of processing.\n");

    // Тест выражений с операциями разного приоритета
    expr = "x := 2 + 3 * 4;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "End of processing.\n");;

    // Тест выражений с изменением приоритета операций с помощью скобок
    expr = "x := ( 2 + 3 ) * 4;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "End of processing.\n");

    // Использование ранее объявленных переменных
    expr = "y := x + 5;";
    automaton.processInput(expr);
    syntautomaton.defineTheSyntax(automaton.getVector());
    QCOMPARE(syntautomaton.getResultString(), "End of processing.\n");
}

void SyntaxTestsClass::testStack() {

}

void SyntaxTestsClass::testSyntaxAnalysisAutomaton() {
    SyntaxAnalysisAutomaton automaton;
    QCOMPARE(automaton.getCurrentToken(), SyntaxAnalysisAutomaton::IDENTIFIER);

    QVector<FiniteAutomaton::State> states = {FiniteAutomaton::S0, FiniteAutomaton::S1, FiniteAutomaton::S2};
    automaton.defineTheSyntax(states);
    QCOMPARE(automaton.getString(), "IDENTIFIER ERROR");
    QCOMPARE(automaton.getResultString(), "Unexpected input. Current state: ERROR\n");

    states.clear();
    automaton.setCurrentToken(SyntaxAnalysisAutomaton::IDENTIFIER);
    FiniteAutomaton automat;
    automat.processInput("x := (22;");
    automaton.defineTheSyntax(automat.getVector());
    QCOMPARE(automaton.getString(), "IDENTIFIER START_ASSIGN ASSIGN LPAREN NUMBER NUMBER END");
    QCOMPARE(automaton.getResultString(), "Number of parentasis is not the same!\n");

    QCOMPARE(automaton.tokenToString(SyntaxAnalysisAutomaton::IDENTIFIER), "IDENTIFIER");
    QCOMPARE(automaton.tokenToString(SyntaxAnalysisAutomaton::ERROR), "ERROR");
}

QTEST_APPLESS_MAIN(SyntaxTestsClass)

#include "tst_syntaxtestsclass.moc"
