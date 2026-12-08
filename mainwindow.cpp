#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFile>
#include <QTextStream>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //出荷テーブル
    ui->tableProduct->clearSelection();
    ui->tableProduct->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableProduct->setFocusPolicy(Qt::NoFocus);
    ui->tableProduct->setSelectionMode(QAbstractItemView::NoSelection);
    //ヘッダ設定
    ui->tableProduct->setColumnCount(4);
    ui->tableProduct->setHorizontalHeaderLabels(QStringList() << "製品" << "在庫数" << "出荷数" << "残数");
    ui->tableProduct->setColumnWidth(0, 100);
    ui->tableProduct->setColumnWidth(1, 50);
    ui->tableProduct->setColumnWidth(2, 50);
    ui->tableProduct->setColumnWidth(3, 50);
    //行番号削除
    ui->tableProduct->verticalHeader()->setVisible(false);
    //カーソル非表示
    ui->tableProduct->clearSelection();

    connect (ui->spinasr, SIGNAL(valueChanged(int)), this, SLOT(calculateProduct()));
    connect (ui->spinscu, SIGNAL(valueChanged(int)), this, SLOT(calculateProduct()));
    connect (ui->spinac, SIGNAL(valueChanged(int)), this, SLOT(calculateProduct()));
    connect (ui->spincable, SIGNAL(valueChanged(int)), this, SLOT(calculateProduct()));

    loadProductCsv();

    //部品テーブル
    ui->tableStock->clearSelection();
    ui->tableStock->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableStock->setFocusPolicy(Qt::NoFocus);
    ui->tableStock->setSelectionMode(QAbstractItemView::NoSelection);
    //ヘッダ設定
    ui->tableStock->setColumnCount(6);
    ui->tableStock->setHorizontalHeaderLabels(QStringList() << "部品No" << "在庫数" << "ASR" << "SCU" << "使用数" << "残数");
    ui->tableStock->setColumnWidth(0, 50);
    ui->tableStock->setColumnWidth(1, 50);
    ui->tableStock->setColumnWidth(2, 50);
    ui->tableStock->setColumnWidth(3, 50);
    ui->tableStock->setColumnWidth(4, 50);
    ui->tableStock->setColumnWidth(5, 50);
    //行番号削除
    ui->tableStock->verticalHeader()->setVisible(false);
    //カーソル非表示
    ui->tableStock->clearSelection();

    connect (ui->spinASR, SIGNAL(valueChanged(int)), this, SLOT(calculateStock()));
    connect (ui->spinSCU, SIGNAL(valueChanged(int)), this, SLOT(calculateStock()));

    loadStockCsv();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::calculateProduct(int qtyasr, int qtyscu, int qtyac, int qtycable)
{
    //ASR
    int stockasr = ui->tableProduct->item(0, 1)->text().toInt();
    int shipasr = ui->spinasr->value();
    int remainasr = stockasr - shipasr;
    ui->tableProduct->item(0, 2)->setText(QString::number(shipasr));
    ui->tableProduct->item(0, 3)->setText(QString::number(remainasr));
    //SCU
    int stockscu = ui->tableProduct->item(1, 1)->text().toInt();
    int shipscu = ui->spinscu->value();
    int remainscu = stockscu - shipscu;
    ui->tableProduct->item(1, 2)->setText(QString::number(shipscu));
    ui->tableProduct->item(1, 3)->setText(QString::number(remainscu));
    //電源
    int stockac = ui->tableProduct->item(2, 1)->text().toInt();
    int shipac = ui->spinac->value();
    int remainac = stockac - shipac;
    ui->tableProduct->item(2, 2)->setText(QString::number(shipac));
    ui->tableProduct->item(2, 3)->setText(QString::number(remainac));
    //フラットケーブル
    int stockcable = ui->tableProduct->item(3, 1)->text().toInt();
    int shipcable = ui->spincable->value();
    int remaincable = stockcable - shipcable;
    ui->tableProduct->item(3, 2)->setText(QString::number(shipcable));
    ui->tableProduct->item(3, 3)->setText(QString::number(remaincable));
}

void MainWindow::calculateProduct()
{
    calculateProduct(ui->spinasr->value(),
                     ui->spinscu->value(),
                     ui->spinac->value(),
                     ui->spincable->value());
}

void MainWindow::on_btnshipProduct_clicked()
{
    updateProduct();
    saveProductCsv();
}

void MainWindow::saveProductCsv()
{
    //出荷数＝０、残数＝在庫数
    for (int row =0; row < ui->tableProduct->rowCount(); row++)
    {
        QString stock = ui->tableProduct->item(row, 1)->text();
        ui->tableProduct->item(row, 2)->setText("0");
        ui->tableProduct->item(row, 3)->setText(stock);
    }
    QFile file("product.csv");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    out.setEncoding(QStringConverter::System);

    //ヘッダ保存
    for (int col = 0; col < ui->tableProduct->columnCount(); ++col)
    {
        out << ui->tableProduct->horizontalHeaderItem(col)->text();
        if (col < ui->tableProduct->columnCount() -1)
            out << ",";
    }
    out << "\n";

    //データ保存
    for (int row = 0; row < ui->tableProduct->rowCount(); ++row)
    {
        for (int col = 0; col < ui->tableProduct->columnCount(); ++col)
        {
            QTableWidgetItem *item = ui->tableProduct->item(row, col);
            out << (item ? item->text() : "");
            if (col < ui->tableProduct->columnCount() -1)
                out << ",";
        }
        out << "\n";
    }
    file.close();
}

void MainWindow::updateProduct()
{
    //ASR
    int stock = ui->tableProduct->item(0,1)->text().toInt();
    int ship = ui->spinasr->value();
    ui->tableProduct->item(0,1)->setText(QString::number(stock - ship));
    //SCU
    stock = ui->tableProduct->item(1,1)->text().toInt();
    ship = ui->spinscu->value();
    ui->tableProduct->item(1,1)->setText(QString::number(stock - ship));
    //AC
    stock = ui->tableProduct->item(2,1)->text().toInt();
    ship = ui->spinac->value();
    ui->tableProduct->item(2,1)->setText(QString::number(stock - ship));
    //Cable
    stock = ui->tableProduct->item(3,1)->text().toInt();
    ship = ui->spincable->value();
    ui->tableProduct->item(3,1)->setText(QString::number(stock - ship));

}

void MainWindow::openProductCsv()
{
    QString fileName = "product.csv";
    if (QFileInfo::exists(fileName))
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(fileName).absoluteFilePath()));
    }
}
void MainWindow::on_btnOpenProductCsv_clicked()
{
    openProductCsv();
}

void MainWindow::loadProductCsv()
{
    QFile file("product.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    in.setEncoding(QStringConverter::System);

    //ヘッダ行を飛ばして読む
    in.readLine();
    ui->tableProduct->setRowCount(0);
    int row = 0;
    while (!in.atEnd())
    {
        QString line = in.readLine();
        QStringList cols = line.split(",");
        ui->tableProduct->insertRow(row);

        for (int col = 0; col < cols.size(); ++col)
        {
            ui->tableProduct->setItem(row, col, new QTableWidgetItem(cols[col]));
        }
        row++;
    }
    file.close();
}

void MainWindow::calculateStock(int qtyASR, int qtySCU)
{
    for (int row = 0; row < ui->tableStock->rowCount(); row++)
    {
        int useASR = ui->tableStock->item(row, 2)->text().toInt();
        int useSCU = ui->tableStock->item(row, 3)->text().toInt();
        int total = useASR * qtyASR + useSCU * qtySCU;
        int stock = ui->tableStock->item(row, 1)->text().toInt();
        int remain = stock - total;
        ui->tableStock->setItem(row, 4, new QTableWidgetItem(QString::number(total)));
        ui->tableStock->setItem(row, 5, new QTableWidgetItem(QString::number(remain)));
        QTableWidgetItem *item = ui->tableStock->item(row, 5);
        if (remain < 0)
        {
            item->setBackground(Qt::gray);
        }
        else
        {
            item->setBackground(Qt::white);
        }
    }
}

void MainWindow::calculateStock()
{
    calculateStock(ui->spinASR->value(),
                   ui->spinSCU->value());
}

void MainWindow::on_btnshipStock_clicked()
{
    updateStock();
    saveStockCsv();
}

void MainWindow::saveStockCsv()
{
    for (int row = 0; row < ui->tableStock->rowCount(); row++)
    {
        ui->tableStock->item(row, 4)->setText("0");
        QString stock = ui->tableStock->item(row, 1)->text();
        ui->tableStock->item(row, 5)->setText(stock);
    }
    QFile file("stock.csv");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    out.setEncoding(QStringConverter::System);

    //ヘッダ保存
    for (int col = 0; col < ui->tableStock->columnCount(); ++col)
    {
        out << ui->tableStock->horizontalHeaderItem(col)->text();
        if (col < ui->tableStock->columnCount() -1)
            out << ",";
    }
    out << "\n";

    //データ保存
    for (int row = 0; row < ui->tableStock->rowCount(); ++row)
    {
        for (int col = 0; col < ui->tableStock->columnCount(); ++col)
        {
            QTableWidgetItem *item = ui->tableStock->item(row, col);
            out << (item ? item->text() : "");
            if (col < ui->tableStock->columnCount() -1)
                out << ",";
        }
        out << "\n";
    }
    file.close();
}

void MainWindow::updateStock()
{
    for (int row = 0; row < ui->tableStock->rowCount(); row++)
    {
        int remain = ui->tableStock->item(row, 5)->text().toInt();
        ui->tableStock->item(row, 1)->setText(QString::number(remain));
    }
}

void MainWindow::openStockCsv()
{
    QString fileName = "stock.csv";
    if (QFileInfo::exists(fileName))
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(fileName).absoluteFilePath()));
    }
}
void MainWindow::on_btnOpenStockCsv_clicked()
{
    openStockCsv();
}

void MainWindow::loadStockCsv()
{
    QFile file("stock.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    in.setEncoding(QStringConverter::System);

    //ヘッダ行を飛ばして読む
    in.readLine();
    ui->tableStock->setRowCount(0);
    int row = 0;
    while (!in.atEnd())
    {
        QString line = in.readLine();
        QStringList cols = line.split(",");
        ui->tableStock->insertRow(row);

        for (int col = 0; col < cols.size(); ++col)
        {
            ui->tableStock->setItem(row, col, new QTableWidgetItem(cols[col]));
        }
        row++;
    }
    file.close();
}

