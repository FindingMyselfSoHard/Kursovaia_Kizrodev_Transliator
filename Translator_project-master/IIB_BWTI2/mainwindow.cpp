#include "Libs.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    TabInfo tabInf;
    ui->setupUi(this);
    exprs = new ExpressionEvaluator();
    QRegularExpression regex("[-0-9\\s.]*");
    QRegularExpression regex_sec("^-?[0-9]+\\.[0-9]{3}$");
    // Создаем валидатор с регулярным выражением
    QRegularExpressionValidator *validator = new QRegularExpressionValidator(regex, ui->lineEdit_blackbox_vector);
    QRegularExpressionValidator *validator_sec = new QRegularExpressionValidator(regex_sec, ui->lineEdit_find_num);
    ui->lineEdit_blackbox_vector->setValidator(validator);
    ui->lineEdit_whitebox_vector->setValidator(validator);
    ui->lineEdit_find_num->setValidator(validator_sec);


    ui->centralwidget->setStyleSheet("background-color: #641c34;");
    ui->lineEdit_blackbox_vector->setStyleSheet("background-color: black;");
    ui->lineEdit_find_num->setStyleSheet("background-color: black;");
    ui->lineEdit_lex->setStyleSheet("background-color: black;");
    ui->lineEdit_whitebox_vector->setStyleSheet("background-color: black;");
    ui->lineEdit_Date->setStyleSheet("background-color: black;");


    ui->textEdit->setStyleSheet("background-color: black;");
    ui->textEdit_2->setStyleSheet("background-color: black;");
    ui->textEdit_3->setStyleSheet("background-color: black;");
    ui->textEdit_4->setStyleSheet("background-color: black;");
    ui->textEdit_5->setStyleSheet("background-color: black;");
    ui->textEdit_6->setStyleSheet("background-color: black;");

    ui->pushButton->setStyleSheet("background-color: black;");
    ui->pushButton_2->setStyleSheet("background-color: black;");
    ui->pushButton_3->setStyleSheet("background-color: black;");
    ui->pushButton_4->setStyleSheet("background-color: black;");
    ui->pushButton_searchfile->setStyleSheet("background-color: black;");


    ui->tableWidget_lex_symb->setStyleSheet("background-color: black;");
    ui->treeWidget->setStyleSheet("background-color: black;");


    move(screen()->geometry().center()-frameGeometry().center());

    ui->tableWidget_lex_symb->setRowCount(tabInf.get_an().size());
    ui->tableWidget_lex_symb->setColumnCount(2);
    ui->tableWidget_lex_symb->setHorizontalHeaderLabels({"Вид", "Принцип работы"});
    ui->tableWidget_lex_symb->resizeColumnsToContents();
    ui->tableWidget_lex_symb->resizeRowsToContents();


}

MainWindow::~MainWindow()
{
    exprs->~ExpressionEvaluator();
    delete ui;
}



void MainWindow::on_pushButton_clicked()
{
    QString black_box_line_edit_text = ui->lineEdit_blackbox_vector->text();
    if(black_box_line_edit_text != "")
    {
        QString find_num = ui->lineEdit_find_num->text();
        if(find_num != "")
        {
            float find_num_float = find_num.toFloat();
            size_t size;

            float* prep_array = convertQStringToFloatArray(black_box_line_edit_text, size);
            BlackBox blackbox_session(size, find_num_float, prep_array);
            QString numbers_vector_string = listToString(blackbox_session.getVectorElements());
            QString index_vector_string = listToString(blackbox_session.getVectorIndex());
            QString col_of_elem = QString::number(blackbox_session.getColOfElem());
            ui->textEdit->setText("Числа больше введенного: " + numbers_vector_string + "\n" +
                                  "Их индексы: "+ index_vector_string +
                                  "\nИх количество: "+ col_of_elem);
        }
        else
        {
            ui->textEdit->setText("Вы не ввели искомое число, постарайтесь это исправить!");
        }
    }
    else
    {
        ui->textEdit->setText("Вы не ввели массив, постарайтесь это исправить!");
    }
}


void MainWindow::on_pushButton_2_clicked()
{
    QString white_box_line_edit_text = ui->lineEdit_whitebox_vector->text();
    if(white_box_line_edit_text != "")
    {
        size_t size;
        float* prep_array = convertQStringToFloatArray(white_box_line_edit_text, size);
        WhiteBox whitebox_session(size, prep_array);
        QString numbers_vector_string = listToString(whitebox_session.getVectorElements());
        QString sum_of_neg = QString::number(whitebox_session.getSum());
        bool chekFindSize = whitebox_session.getChekFindSizeRes();
        if(chekFindSize)
            ui->textEdit_2->setText("Произошла ошибка.\nПри поиске наша программа вышла за пределы массива."
                                    "\nОбратитесь к Администратору.");
        else
            ui->textEdit_2->setText("Числа используемые при сложении: " + numbers_vector_string + "\n" +
                                    "Сумма: "+ sum_of_neg);
    }
    else
    {
        ui->textEdit_2->setText("Вы не ввели массив, постарайтесь это исправить!");
    }
}


void MainWindow::on_pushButton_3_clicked()
{

    ui->treeWidget->clear();  // Очищаем дерево перед добавлением новых элементов
    ui->tableWidget_lex_symb->clear();
    ui->textEdit_3->clear();
    ui->textEdit_5->clear();
    ui->textEdit_6->clear();
    FiniteAutomaton automaton;
    SyntaxAnalysisAutomaton synautomaton;
    ExpressionOptimizer optimizer;
    std::vector<Triad> triads;
    std::vector<Const_argument> constants;

    int past_value_size = 0;

    int expressionCounter = 1;  // Счётчик для выражений
    QString get_linelex = ui->lineEdit_lex->text();  // Получаем строку с пути к файлу

    if (!get_linelex.isEmpty())  // Проверка, если строка не пустая
    {
        // Открываем файл
        QFile file(get_linelex);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            ui->textEdit_3->setText(ui->textEdit_3->toPlainText() + "Ошибка при открытии файла!\n");
            return;
        }

        // Чтение файла построчно
        QTextStream in(&file);
        // Чтение строк из файла и обработка
        while (!in.atEnd()) {
            int line_num = 0;
            QString line = in.readLine();  // Читаем строку из файла
            if (!line.isEmpty()) {  // Проверяем, что строка не пустая
                if(line.back() == ';' || line.at(line.length() - 2) == ';') {
                    line = QString::fromStdString(addSpacesAroundBrackets(line.toStdString()));
                    automaton.processInput(line.toStdString());
                    synautomaton.defineTheSyntax(automaton.getVector());\
                    if(synautomaton.getResultOfAnalysis()) {
                        triads = optimizer.parseExpressions(line.toStdString(), triads, constants);
                        optimizer.printTriads(triads);
                        optimizer.optimizeTriads(triads, constants);

                    }

                    line.chop(1);

                    QStringList tokens = exprs->getTokens(transform(line).toStdString());
                    QStringList tokens_lex = tokenize(line);
                    QStringList SyntaxListTree = splitValidTokens(synautomaton.getString());

                    ui->tableWidget_lex_symb->setRowCount(tokens_lex.size() + ui->tableWidget_lex_symb->rowCount());
                    for (int i = 0; i < tokens_lex.size(); ++i) {
                        QStringList parts = tokens_lex[i].split(" | ");
                        if (parts.size() == 2) {
                            QTableWidgetItem *valueItem = new QTableWidgetItem(parts[0]);
                            QTableWidgetItem *definitionItem = new QTableWidgetItem(parts[1]);
                            ui->tableWidget_lex_symb->setItem(past_value_size + i, 0, valueItem);
                            ui->tableWidget_lex_symb->setItem(past_value_size + i, 1, definitionItem);
                        }
                    }
                    populateTreeWidgetWithLevels(ui->treeWidget, SyntaxListTree, expressionCounter, line);
                    SyntaxListTree.clear();
                    past_value_size += tokens_lex.size();


                    // Отображаем дерево на форме (если используете Qt Designer или создаёте интерфейс вручную)
                    exprs->WorkingLexAnalys(line.toStdString());  // Обработка строки
                    //ui->textEdit_3->append(exprs->GetResultOfExpr());  // Добавляем результат в TextEdit
                    ui->textEdit_3->append("Lexical analyser result:");
                    ui->textEdit_3->append(automaton.getString());
                    ui->textEdit_3->append("Syntaxsis analyser result:");
                    ui->textEdit_3->append(synautomaton.getResultString());


                }
                else
                    ui->textEdit_3->append("В конце строки - " + QString::number(line_num) + " должен быть символ ';'!\n");
            }
            line_num++;
        }
        file.close();  // Закрываем файл после обработки
        if (synautomaton.getResultOfAnalysis()) {
            ui->textEdit_5->append(optimizer.getSavedString());
            optimizer.printTriads(triads);
            ui->textEdit_6->append(optimizer.getSavedString());
        }
    }
    else
    {
        ui->textEdit_3->setText(ui->textEdit_3->toPlainText() + "Вы не выбрали файл!\n");
    }
}


void MainWindow::on_pushButton_searchfile_clicked()
{
    QString str = QFileDialog::getOpenFileName(this, "Выбрать файл .txt","C:\\QTTestFiles","Text files (*.txt);");
    ui->lineEdit_lex->setText(str);
}


void MainWindow::on_pushButton_4_clicked()
{
    ui->textEdit_4->clear();
    QString date = ui->lineEdit_Date->text();
    if(!date.isEmpty()) {
        DateValidator chekingDate;
        ui->textEdit_4->append(date);
        if(chekingDate.isValidDate(date))
            ui->textEdit_4->append("∧∧∧ ПРАВИЛЬНАЯ СТРОКА ∧∧∧");
        else
            ui->textEdit_4->append("∧∧∧ НЕПРАВИЛЬНАЯ СТРОКА ∧∧∧");
    }
}

