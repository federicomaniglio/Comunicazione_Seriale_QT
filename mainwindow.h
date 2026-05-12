//
// Created by feder on 12/05/2026.
//

#ifndef UNTITLED9_MAINWINDOW_H
#define UNTITLED9_MAINWINDOW_H

#include <QMainWindow>
#include <QSerialPort>


QT_BEGIN_NAMESPACE

namespace Ui {
    class MainWindow;
}

QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow() override;
    private slots:
    void invioSeriale();

    void on_bottoneSeriale_clicked();

private:
    Ui::MainWindow *ui;

    QSerialPort *serialPort;
    bool status = false;
};


#endif //UNTITLED9_MAINWINDOW_H