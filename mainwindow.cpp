//
// Created by feder on 12/05/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_MainWindow.h" resolved

#include "mainwindow.h"

#include <iostream>

#include "ui_mainwindow.h"


void MainWindow::initialize_serial_port() {
    if (this->serialPort) {
        if (this->serialPort->isOpen()) {
            this->serialPort->close();
        }
    } else {
        this->serialPort = new QSerialPort(this);
    }

    this->serialPort->setPortName(ui->serialPorts->currentText());
    this->serialPort->setBaudRate(QSerialPort::Baud115200);
    if (!this->serialPort->open(QIODevice::WriteOnly)) {
        QMessageBox::critical(
            this,
            "Errore porta seriale",
            "Impossibile aprire la porta seriale:\n" + this->serialPort->errorString()
        );
    }
}

void MainWindow::caricaSerialPort() {
    QList<QSerialPortInfo> serialPorts = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &serialPortInfo: serialPorts) {
        ui->serialPorts->addItem(serialPortInfo.portName());
    }
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow), serialPort(nullptr) {
    ui->setupUi(this);

    caricaSerialPort();
}

MainWindow::~MainWindow() {
    delete ui;
    if (this->serialPort) {
        this->serialPort->close();
    }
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

void MainWindow::on_serialPorts_currentIndexChanged() {
    initialize_serial_port();
}
