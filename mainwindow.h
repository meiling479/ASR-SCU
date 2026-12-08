#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void calculateStock(int qtyASR, int qtySCU);
    void calculateProduct(int qtyasr, int qtyscu, int qtyac, int qtycable);

public slots:
    void on_btnOpenStockCsv_clicked();
    void on_btnOpenProductCsv_clicked();
    void on_btnshipProduct_clicked();
    void on_btnshipStock_clicked();
    void calculateStock();
    void calculateProduct();

private:
    Ui::MainWindow *ui;
    void openStockCsv();
    void saveStockCsv();
    void loadStockCsv();
    void saveProductCsv();
    void openProductCsv();
    void loadProductCsv();
    void updateProduct();
    void updateStock();
};
#endif // MAINWINDOW_H
