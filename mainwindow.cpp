//
// Created by feder on 12/05/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_MainWindow.h" resolved

#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    this->serialPort = new QSerialPort(this);
    this->serialPort->setPortName("COM3");
    this->serialPort->setBaudRate(QSerialPort::Baud115200);
    this->serialPort->open(QIODevice::WriteOnly);
}

MainWindow::~MainWindow() {
    delete ui;
    this->serialPort->close();
}

void MainWindow::invioSeriale() {
    this->serialPort->write(this->status ? "1" : "0");
}

void MainWindow::on_bottoneSeriale_clicked() {
    this->status = !this->status;
    invioSeriale();
    ui->bottoneSeriale->setText(this->status ? "Spegni" : "Accendi");
    ui->bottoneSeriale->setStyleSheet(this->status ? "background-color: lightcoral;" : "background-color: lightgreen;");

}
