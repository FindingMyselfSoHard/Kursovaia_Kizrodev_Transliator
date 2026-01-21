#include <QtTest>
#include "../IIB_BWTI2/WhiteBox.h"
#include "../IIB_BWTI2/mainwindow.h"

// add necessary includes here

class WhiteTest : public QObject
{
    Q_OBJECT

public:
    WhiteTest();
    ~WhiteTest();

private slots:
    void initTestCase();
    void testFunctionsOfWhiteClass();
    void cleanupTestCase();
private:
    float* test_array;
    int test_size;
};

WhiteTest::WhiteTest() {}

WhiteTest::~WhiteTest() {
}

void WhiteTest::initTestCase(){
    test_size = 5;
    test_array = new float[test_size];
    for(int i=0;i<test_size;++i)
        test_array[i] = (float)((i+1));

}
void WhiteTest::testFunctionsOfWhiteClass() {

    //Test on result of sum, whithout positive
    WhiteBox white_box_test(test_size, test_array);
    QCOMPARE(white_box_test.getArrayBlackbox(),test_array);
    QCOMPARE(white_box_test.getSum(),15);




    for(int i=0;i<test_size;++i){
        if ((-i+1)%2 == 0)
            test_array[i] = (float)((i+1));
        else
            test_array[i] = (float)(-(i+1));
    }
    white_box_test.setNewParam(test_size,test_array);
    QCOMPARE(white_box_test.getArrayBlackbox(),test_array);
    QCOMPARE(white_box_test.getSum(),2);
}
void WhiteTest::cleanupTestCase(){
}

QTEST_APPLESS_MAIN(WhiteTest)

#include "tst_whitetest.moc"
