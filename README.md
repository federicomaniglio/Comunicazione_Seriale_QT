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

-   **Inclusione**: `#include <QSerialPort>`
-   **Membro privato**: `QSerialPort *serialPort;` è dichiarato come puntatore privato per gestire la comunicazione. Sebbene sia un puntatore, viene gestito dal sistema **Parent-Child di Qt**: passandogli `this` nel costruttore, Qt si occupa della sua distruzione automatica quando la `MainWindow` viene eliminata.

### Sorgente (`mainwindow.cpp`)

-   **Inizializzazione**: Nel costruttore della classe, l'oggetto viene istanziato e configurato:
    
    ```cpp
    this->serialPort = new QSerialPort(this);
    this->serialPort->setPortName("COM3"); // Imposta la porta (es. COM3)
    this->serialPort->setBaudRate(QSerialPort::Baud115200); // Imposta il Baud Rate
    this->serialPort->open(QIODevice::WriteOnly); // Apre la porta in modalità sola scrittura
    ```
    
-   **Pulizia (Distruttore)**: Nel distruttore è stata aggiunta la chiusura esplicita della porta:
    
    ```cpp
    MainWindow::~MainWindow() {
        delete ui;
        this->serialPort->close(); // Chiude la comunicazione in modo pulito
    }
    ```
    
-   **Utilizzo**: L'invio dei dati avviene tramite il metodo `write()`:
    
    ```cpp
    void MainWindow::invioSeriale() {
        this->serialPort->write(this->status ? "1" : "0");
    }
    ```
    

## 3. Funzionamento Generale

Il progetto utilizza un pulsante (`bottoneSeriale`) per invertire uno stato booleano. Ad ogni click, viene inviato un carattere ("1" o "0") sulla porta seriale configurata per comandare un dispositivo esterno (come un Arduino).