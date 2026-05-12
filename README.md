# Progetto Qt QSerialPort

Questo file README spiega come è stato configurato l'utilizzo di `QSerialPort` in questo progetto, sia lato CMake che nel codice C++.

## 1. Configurazione CMake

Per utilizzare il modulo seriale di Qt, sono state apportate le seguenti modifiche al file `CMakeLists.txt`:

### Ricerca del pacchetto

È stato aggiunto `SerialPort` ai componenti di Qt6 da ricercare:

```cmake
find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        SerialPort
        REQUIRED)
```

### Link alle librerie

La libreria `Qt::SerialPort` è stata collegata all'eseguibile del progetto:

```cmake
target_link_libraries(untitled9
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::SerialPort
)
```

### Copia delle DLL (Windows)

Per permettere l'esecuzione su Windows, è stata aggiunta una procedura di post-build che copia la DLL necessaria (`Qt6SerialPort.dll`) nella cartella dell'eseguibile:

```cmake
foreach (QT_LIB Core Gui Widgets SerialPort)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            "${QT_INSTALL_PATH}/bin/Qt6${QT_LIB}${DEBUG_SUFFIX}.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
endforeach (QT_LIB)
```

## 2. Implementazione nella Classe `MainWindow`

L'integrazione di `QSerialPort` all'interno della classe è strutturata come segue:

### Header (`mainwindow.h`)

-   **Inclusione**: `#include <QSerialPort>` e `#include <QSerialPortInfo>`
-   **Membro privato**: `QSerialPort *serialPort;` è dichiarato come puntatore privato per gestire la comunicazione. Viene inizializzato a `nullptr` nel costruttore.

### Sorgente (`mainwindow.cpp`)

-   **Caricamento Porte**: All'avvio, l'applicazione scansiona le porte disponibili e le aggiunge a un `QComboBox` (`serialPorts`):
    
    ```cpp
    void MainWindow::caricaSerialPort() {
        QList<QSerialPortInfo> serialPorts = QSerialPortInfo::availablePorts();
        for (const QSerialPortInfo &serialPortInfo: serialPorts) {
            ui->serialPorts->addItem(serialPortInfo.portName());
        }
    }
    ```
    
-   **Inizializzazione Dinamica**: Al cambio della porta selezionata nel menu a tendina, la porta precedente viene chiusa e ne viene aperta una nuova:
    
    ```cpp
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
        this->serialPort->open(QIODevice::WriteOnly);
    }
    ```
    
-   **Slot Corretto**: Viene utilizzato lo slot `on_serialPorts_currentIndexChanged()` per reagire alla selezione dell'utente.
    
-   **Pulizia (Distruttore)**: Nel distruttore la porta viene chiusa se l'oggetto esiste:
    
    ```cpp
    MainWindow::~MainWindow() {
        delete ui;
        if (this->serialPort) {
            this->serialPort->close();
        }
    }
    ```
    
-   **Utilizzo**: L'invio dei dati avviene tramite il metodo `write()`:
    
    ```cpp
    void MainWindow::invioSeriale() {
        this->serialPort->write(this->status ? "1" : "0");
    }
    ```
    

## 3. Funzionamento Generale

Il progetto utilizza un pulsante (`bottoneSeriale`) per invertire uno stato booleano e un menu a tendina (`serialPorts`) per selezionare la porta. Ad ogni click sul pulsante, viene inviato un carattere ("1" o "0") sulla porta seriale correntemente selezionata per comandare un dispositivo esterno.