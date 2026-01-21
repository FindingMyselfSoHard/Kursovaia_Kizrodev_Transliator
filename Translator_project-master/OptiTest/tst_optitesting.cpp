#include <QtTest>
#include "../IIB_BWTI2/OptimizationTriads.h"
#include <vector>
#include <string>
#include <algorithm>

class OptiTesting : public QObject {
    Q_OBJECT

public:
    OptiTesting();
    ~OptiTesting();

private slots:
    void parseExpressions();
};

OptiTesting::OptiTesting() {}
OptiTesting::~OptiTesting() {}

void OptiTesting::parseExpressions() {
    // Тест 1: Простое выражение
    {
        std::vector<Triad> triads;
        std::vector<Const_argument> constants;
        std::string expressions = "a := b + c;";

        auto result = ExpressionOptimizer::parseExpressions(expressions, triads, constants);

        QCOMPARE(result.size(), size_t(2));
        QCOMPARE(result[0].operation, "+");
        QCOMPARE(result[0].arg1, "b");
        QCOMPARE(result[0].arg2, "c");
        QVERIFY(result[0].result.find("^") != std::string::npos);
        QCOMPARE(result[1].operation, "=");
        QCOMPARE(result[1].arg1, result[0].result);
        QCOMPARE(result[1].arg2, "");
        QCOMPARE(result[1].result, "a");
    }

    // Тест 2: Выражение с вложенными скобками
    {
        std::vector<Triad> triads;
        std::vector<Const_argument> constants;
        std::string expressions = "a := ( b + c ) * d;";

        auto result = ExpressionOptimizer::parseExpressions(expressions, triads, constants);

        QCOMPARE(result.size(), size_t(3));
        QCOMPARE(result[0].operation, "+");
        QCOMPARE(result[0].arg1, "b");
        QCOMPARE(result[0].arg2, "c");

        QCOMPARE(result[1].operation, "*");
        QCOMPARE(result[1].arg1, "^1");
        QCOMPARE(result[1].arg2, "d");

        QCOMPARE(result[2].operation, "=");
        QCOMPARE(result[2].arg1, "^2");
        QCOMPARE(result[2].arg2, "");
        QCOMPARE(result[2].result, "a");
    }

    // Тест 3: Пустое выражение
    {
        std::vector<Triad> triads;
        std::vector<Const_argument> constants;
        std::string expressions = "";

        auto result = ExpressionOptimizer::parseExpressions(expressions, triads, constants);

        QCOMPARE(result.size(), size_t(0));
    }
}

QTEST_APPLESS_MAIN(OptiTesting)
#include "tst_optitesting.moc"
