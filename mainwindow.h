//
// Created by feder on 12/05/2026.
//

#ifndef UNTITLED9_MAINWINDOW_H
#define UNTITLED9_MAINWINDOW_H

#include <QMainWindow>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QMessageBox>


QT_BEGIN_NAMESPACE

namespace Ui {
    class MainWindow;
}

QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    void initialize_serial_port();

    void caricaSerialPort();

    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow() override;
    private slots:
    void invioSeriale();

    void on_bottoneSeriale_clicked();
    void on_serialPorts_currentIndexChanged();

private:
    Ui::MainWindow *ui;

    QSerialPort *serialPort;
    bool status = false;
};


#endif //UNTITLED9_MAINWINDOW_H