/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tabWidget;
    QWidget *tab;
    QWidget *gridLayoutWidget;
    QGridLayout *gridLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QSpacerItem *horizontalSpacer;
    QGridLayout *gridLayout;
    QLabel *label;
    QVBoxLayout *verticalLayout;
    QLineEdit *lineEdit_blackbox_vector;
    QLineEdit *lineEdit_find_num;
    QTextEdit *textEdit;
    QPushButton *pushButton;
    QSpacerItem *verticalSpacer_3;
    QSpacerItem *verticalSpacer_2;
    QWidget *tab_2;
    QWidget *gridLayoutWidget_2;
    QGridLayout *gridLayout_3;
    QSpacerItem *verticalSpacer_4;
    QGridLayout *gridLayout_4;
    QVBoxLayout *verticalLayout_2;
    QLineEdit *lineEdit_whitebox_vector;
    QTextEdit *textEdit_2;
    QPushButton *pushButton_2;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer_4;
    QSpacerItem *horizontalSpacer_3;
    QSpacerItem *verticalSpacer_5;
    QWidget *tab_3;
    QTabWidget *tabWidget_2;
    QWidget *tab_4;
    QWidget *layoutWidget;
    QFormLayout *formLayout;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_3;
    QHBoxLayout *horizontalLayout;
    QLineEdit *lineEdit_lex;
    QPushButton *pushButton_searchfile;
    QTextEdit *textEdit_3;
    QPushButton *pushButton_3;
    QVBoxLayout *verticalLayout_4;
    QLabel *label_4;
    QTableWidget *tableWidget_lex_symb;
    QWidget *tab_5;
    QTreeWidget *treeWidget;
    QWidget *tab_7;
    QWidget *widget;
    QGridLayout *gridLayout_7;
    QLabel *label_6;
    QLabel *label_7;
    QTextEdit *textEdit_5;
    QTextEdit *textEdit_6;
    QWidget *tab_6;
    QWidget *gridLayoutWidget_3;
    QGridLayout *gridLayout_5;
    QSpacerItem *verticalSpacer_6;
    QGridLayout *gridLayout_6;
    QVBoxLayout *verticalLayout_5;
    QLineEdit *lineEdit_Date;
    QTextEdit *textEdit_4;
    QPushButton *pushButton_4;
    QLabel *label_5;
    QSpacerItem *horizontalSpacer_5;
    QSpacerItem *horizontalSpacer_6;
    QSpacerItem *verticalSpacer_7;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(900, 800);
        MainWindow->setMinimumSize(QSize(900, 800));
        MainWindow->setMaximumSize(QSize(900, 800));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setGeometry(QRect(0, 0, 900, 800));
        tabWidget->setMinimumSize(QSize(900, 800));
        tabWidget->setMaximumSize(QSize(900, 800));
        tab = new QWidget();
        tab->setObjectName("tab");
        gridLayoutWidget = new QWidget(tab);
        gridLayoutWidget->setObjectName("gridLayoutWidget");
        gridLayoutWidget->setGeometry(QRect(0, 0, 891, 711));
        gridLayout_2 = new QGridLayout(gridLayoutWidget);
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_2, 2, 2, 1, 1);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_2->addItem(horizontalSpacer, 2, 0, 1, 1);

        gridLayout = new QGridLayout();
        gridLayout->setSpacing(7);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(gridLayoutWidget);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        lineEdit_blackbox_vector = new QLineEdit(gridLayoutWidget);
        lineEdit_blackbox_vector->setObjectName("lineEdit_blackbox_vector");
        lineEdit_blackbox_vector->setMaxLength(50);

        verticalLayout->addWidget(lineEdit_blackbox_vector);

        lineEdit_find_num = new QLineEdit(gridLayoutWidget);
        lineEdit_find_num->setObjectName("lineEdit_find_num");
        lineEdit_find_num->setMaxLength(50);

        verticalLayout->addWidget(lineEdit_find_num);

        textEdit = new QTextEdit(gridLayoutWidget);
        textEdit->setObjectName("textEdit");
        textEdit->setReadOnly(true);

        verticalLayout->addWidget(textEdit);

        pushButton = new QPushButton(gridLayoutWidget);
        pushButton->setObjectName("pushButton");

        verticalLayout->addWidget(pushButton);


        gridLayout->addLayout(verticalLayout, 1, 0, 1, 1);


        gridLayout_2->addLayout(gridLayout, 2, 1, 1, 1);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_2->addItem(verticalSpacer_3, 3, 1, 1, 1);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_2->addItem(verticalSpacer_2, 0, 1, 1, 1);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        gridLayoutWidget_2 = new QWidget(tab_2);
        gridLayoutWidget_2->setObjectName("gridLayoutWidget_2");
        gridLayoutWidget_2->setGeometry(QRect(0, 0, 891, 711));
        gridLayout_3 = new QGridLayout(gridLayoutWidget_2);
        gridLayout_3->setObjectName("gridLayout_3");
        gridLayout_3->setContentsMargins(0, 0, 0, 0);
        verticalSpacer_4 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_3->addItem(verticalSpacer_4, 3, 1, 1, 1);

        gridLayout_4 = new QGridLayout();
        gridLayout_4->setObjectName("gridLayout_4");
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        lineEdit_whitebox_vector = new QLineEdit(gridLayoutWidget_2);
        lineEdit_whitebox_vector->setObjectName("lineEdit_whitebox_vector");
        lineEdit_whitebox_vector->setMaxLength(50);

        verticalLayout_2->addWidget(lineEdit_whitebox_vector);

        textEdit_2 = new QTextEdit(gridLayoutWidget_2);
        textEdit_2->setObjectName("textEdit_2");
        textEdit_2->setReadOnly(true);

        verticalLayout_2->addWidget(textEdit_2);

        pushButton_2 = new QPushButton(gridLayoutWidget_2);
        pushButton_2->setObjectName("pushButton_2");

        verticalLayout_2->addWidget(pushButton_2);


        gridLayout_4->addLayout(verticalLayout_2, 1, 0, 1, 1);

        label_2 = new QLabel(gridLayoutWidget_2);
        label_2->setObjectName("label_2");

        gridLayout_4->addWidget(label_2, 0, 0, 1, 1);


        gridLayout_3->addLayout(gridLayout_4, 2, 1, 1, 1);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_3->addItem(horizontalSpacer_4, 2, 0, 1, 1);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_3->addItem(horizontalSpacer_3, 2, 2, 1, 1);

        verticalSpacer_5 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_3->addItem(verticalSpacer_5, 0, 1, 1, 1);

        tabWidget->addTab(tab_2, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName("tab_3");
        tabWidget_2 = new QTabWidget(tab_3);
        tabWidget_2->setObjectName("tabWidget_2");
        tabWidget_2->setGeometry(QRect(-6, -1, 901, 711));
        tab_4 = new QWidget();
        tab_4->setObjectName("tab_4");
        layoutWidget = new QWidget(tab_4);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(40, 160, 813, 331));
        formLayout = new QFormLayout(layoutWidget);
        formLayout->setObjectName("formLayout");
        formLayout->setContentsMargins(0, 0, 0, 0);
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName("label_3");

        verticalLayout_3->addWidget(label_3);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        lineEdit_lex = new QLineEdit(layoutWidget);
        lineEdit_lex->setObjectName("lineEdit_lex");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(lineEdit_lex->sizePolicy().hasHeightForWidth());
        lineEdit_lex->setSizePolicy(sizePolicy);
        lineEdit_lex->setMinimumSize(QSize(300, 30));
        lineEdit_lex->setMaximumSize(QSize(200, 30));
        lineEdit_lex->setMaxLength(50);

        horizontalLayout->addWidget(lineEdit_lex);

        pushButton_searchfile = new QPushButton(layoutWidget);
        pushButton_searchfile->setObjectName("pushButton_searchfile");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(pushButton_searchfile->sizePolicy().hasHeightForWidth());
        pushButton_searchfile->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(pushButton_searchfile);


        verticalLayout_3->addLayout(horizontalLayout);

        textEdit_3 = new QTextEdit(layoutWidget);
        textEdit_3->setObjectName("textEdit_3");
        textEdit_3->setMinimumSize(QSize(400, 0));
        textEdit_3->setMaximumSize(QSize(300, 16777215));
        textEdit_3->setReadOnly(true);

        verticalLayout_3->addWidget(textEdit_3, 0, Qt::AlignmentFlag::AlignHCenter);

        pushButton_3 = new QPushButton(layoutWidget);
        pushButton_3->setObjectName("pushButton_3");

        verticalLayout_3->addWidget(pushButton_3);


        formLayout->setLayout(0, QFormLayout::LabelRole, verticalLayout_3);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName("verticalLayout_4");
        label_4 = new QLabel(layoutWidget);
        label_4->setObjectName("label_4");
        label_4->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_4->addWidget(label_4);

        tableWidget_lex_symb = new QTableWidget(layoutWidget);
        tableWidget_lex_symb->setObjectName("tableWidget_lex_symb");
        tableWidget_lex_symb->setMinimumSize(QSize(400, 300));
        tableWidget_lex_symb->setMaximumSize(QSize(400, 300));
        tableWidget_lex_symb->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);

        verticalLayout_4->addWidget(tableWidget_lex_symb);


        formLayout->setLayout(0, QFormLayout::FieldRole, verticalLayout_4);

        tabWidget_2->addTab(tab_4, QString());
        tab_5 = new QWidget();
        tab_5->setObjectName("tab_5");
        treeWidget = new QTreeWidget(tab_5);
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setText(0, QString::fromUtf8("1"));
        treeWidget->setHeaderItem(__qtreewidgetitem);
        treeWidget->setObjectName("treeWidget");
        treeWidget->setGeometry(QRect(120, 60, 661, 531));
        tabWidget_2->addTab(tab_5, QString());
        tab_7 = new QWidget();
        tab_7->setObjectName("tab_7");
        widget = new QWidget(tab_7);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(80, 110, 711, 431));
        gridLayout_7 = new QGridLayout(widget);
        gridLayout_7->setObjectName("gridLayout_7");
        gridLayout_7->setContentsMargins(0, 0, 0, 0);
        label_6 = new QLabel(widget);
        label_6->setObjectName("label_6");

        gridLayout_7->addWidget(label_6, 0, 0, 1, 1);

        label_7 = new QLabel(widget);
        label_7->setObjectName("label_7");

        gridLayout_7->addWidget(label_7, 0, 1, 1, 1);

        textEdit_5 = new QTextEdit(widget);
        textEdit_5->setObjectName("textEdit_5");

        gridLayout_7->addWidget(textEdit_5, 1, 0, 1, 1);

        textEdit_6 = new QTextEdit(widget);
        textEdit_6->setObjectName("textEdit_6");

        gridLayout_7->addWidget(textEdit_6, 1, 1, 1, 1);

        tabWidget_2->addTab(tab_7, QString());
        tabWidget->addTab(tab_3, QString());
        tab_6 = new QWidget();
        tab_6->setObjectName("tab_6");
        gridLayoutWidget_3 = new QWidget(tab_6);
        gridLayoutWidget_3->setObjectName("gridLayoutWidget_3");
        gridLayoutWidget_3->setGeometry(QRect(0, 0, 891, 711));
        gridLayout_5 = new QGridLayout(gridLayoutWidget_3);
        gridLayout_5->setObjectName("gridLayout_5");
        gridLayout_5->setContentsMargins(0, 0, 0, 0);
        verticalSpacer_6 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_5->addItem(verticalSpacer_6, 3, 1, 1, 1);

        gridLayout_6 = new QGridLayout();
        gridLayout_6->setObjectName("gridLayout_6");
        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        lineEdit_Date = new QLineEdit(gridLayoutWidget_3);
        lineEdit_Date->setObjectName("lineEdit_Date");
        lineEdit_Date->setMaxLength(50);

        verticalLayout_5->addWidget(lineEdit_Date);

        textEdit_4 = new QTextEdit(gridLayoutWidget_3);
        textEdit_4->setObjectName("textEdit_4");
        textEdit_4->setReadOnly(true);

        verticalLayout_5->addWidget(textEdit_4);

        pushButton_4 = new QPushButton(gridLayoutWidget_3);
        pushButton_4->setObjectName("pushButton_4");

        verticalLayout_5->addWidget(pushButton_4);


        gridLayout_6->addLayout(verticalLayout_5, 1, 0, 1, 1);

        label_5 = new QLabel(gridLayoutWidget_3);
        label_5->setObjectName("label_5");

        gridLayout_6->addWidget(label_5, 0, 0, 1, 1);


        gridLayout_5->addLayout(gridLayout_6, 2, 1, 1, 1);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_5, 2, 0, 1, 1);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_6, 2, 2, 1, 1);

        verticalSpacer_7 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_5->addItem(verticalSpacer_7, 0, 1, 1, 1);

        tabWidget->addTab(tab_6, QString());
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 900, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(2);
        tabWidget_2->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\262\320\265\320\272\321\202\320\276\321\200 \320\270 \320\270\321\201\320\272\320\276\320\274\320\276\320\265 \321\207\320\270\321\201\320\273\320\276", nullptr));
        lineEdit_blackbox_vector->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\265\320\272\321\202\320\276\321\200", nullptr));
        lineEdit_find_num->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\230\321\201\320\272\320\276\320\274\320\276\320\265 \321\207\320\270\321\201\320\273\320\276", nullptr));
        textEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\230\321\202\320\276\320\263\320\276\320\262\320\260\321\217 \320\270\320\275\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\273\321\203\321\207\320\270\321\202\321\214 \320\276\321\202\320\262\320\265\321\202", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("MainWindow", "BlackBox (\320\237\320\276\320\270\321\201\320\272 \320\261\320\276\320\273\321\214\321\210\320\265\320\263\320\276 \321\207\320\270\321\201\320\273\320\260)", nullptr));
        lineEdit_whitebox_vector->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\265\320\272\321\202\320\276\321\200", nullptr));
        textEdit_2->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\230\321\202\320\276\320\263\320\276\320\262\320\260\321\217 \320\270\320\275\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\273\321\203\321\207\320\270\321\202\321\214 \320\276\321\202\320\262\320\265\321\202", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\262\320\265\320\272\321\202\320\276\321\200", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("MainWindow", "WhiteBox (\320\241\320\273\320\276\320\266\320\265\320\275\320\270\320\265 \320\276\321\202\321\200\320\270\321\206\320\260\321\202\320\265\320\273\321\214\320\275\321\213\321\205 \321\215\320\273\320\265\320\274\320\265\320\275\321\202\320\276\320\262)", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\260\321\200\320\270\321\204\320\274\320\265\321\202\320\270\321\207\320\265\321\201\320\272\320\276\320\265 \320\262\321\213\321\200\320\260\320\266\320\265\320\275\320\270\320\265\n"
" (\320\275\320\260\320\277\321\200\320\270\320\274\320\265\321\200: x := 0x1A + 0x2B;):    ", nullptr));
        lineEdit_lex->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\241\321\201\321\213\320\273\320\272\320\260", nullptr));
        pushButton_searchfile->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\261\321\200\320\260\321\202\321\214...", nullptr));
        textEdit_3->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\230\321\202\320\276\320\263\320\276\320\262\320\260\321\217 \320\270\320\275\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        pushButton_3->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\273\321\203\321\207\320\270\321\202\321\214 \320\276\321\202\320\262\320\265\321\202", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "\320\222\320\270\320\264\321\213 \320\273\320\265\320\272\321\201\320\265\320\274", nullptr));
        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_4), QCoreApplication::translate("MainWindow", "\320\233\320\265\320\272\321\201\320\270\321\207\320\265\321\201\320\272\320\270\320\271", nullptr));
        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_5), QCoreApplication::translate("MainWindow", "\320\241\320\270\320\275\321\202\320\260\320\272\321\201\320\270\321\207\320\265\321\201\320\272\320\270\320\271", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "\320\242\321\200\320\270\320\260\320\264\321\213", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "\320\236\320\277\321\202\320\270\320\274\320\270\320\267\320\270\321\200\320\276\320\262\320\260\320\275\320\275\321\213\320\265 \321\202\321\200\320\270\320\260\320\264\321\213", nullptr));
        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_7), QCoreApplication::translate("MainWindow", "\320\236\320\277\321\202\320\270\320\274\320\270\320\267\320\260\321\202\320\276\321\200", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_3), QCoreApplication::translate("MainWindow", "\320\220\320\275\320\260\320\273\320\270\320\267\320\260\321\202\320\276\321\200", nullptr));
        lineEdit_Date->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260", nullptr));
        textEdit_4->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\230\321\202\320\276\320\263\320\276\320\262\320\260\321\217 \320\270\320\275\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\273\321\203\321\207\320\270\321\202\321\214 \320\276\321\202\320\262\320\265\321\202", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\264\320\260\321\202\321\203", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_6), QCoreApplication::translate("MainWindow", "\320\232\320\276\320\275\320\265\321\207\320\275\321\213\320\271 \321\200\320\260\321\201\320\277\320\276\320\267\320\275\320\260\320\262\320\260\321\202\320\265\320\273\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
