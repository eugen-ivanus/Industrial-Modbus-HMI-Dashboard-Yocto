#include "MainUI.h"
#include <QApplication>
#include <QPushButton>
#include <QMainWindow>
#include "ModbusRTU_UI.h"
#include "ModbusTCP_UI.h"
#include <QFrame>
#include <QLabel>
#include "PerformanceAnalytics.h"
void buttonStyle(QPushButton *Button) {
 if (!Button) {
  return;
 }
 Button->setStyleSheet(
"QPushButton {"
"    background-color: #00A300;"
"    color: white;"
"    font-size: 13px;"
"    font-weight: bold;"
"    border: 1px;"
"    border-radius: 5px;"
"}"
"QPushButton:hover {"
"    background-color: #6D8196;"
"}"
"QPushButton:pressed {"
"    background-color: #555555;"
"}"
);
}
static QString formatBusAnalyticsLine(const char *label,
                                      const SpeedPerformance &sp,
                                      const ElectricalPerformance &ep,
                                      const LoadPowerAnalytics &lp) {
    return QString(
        "[%1]\n"
        "  SpeedDeviation: %2 | SpeedAccuracy: %3% | SpeedRatio: %4%\n"
        "  ThreePhaseApparentPower: %5 VA | ThreePhasePowerFactor: %6 | "
        "SinglePhaseApparentPower: %7 VA | SinglePhasePowerFactor: %8\n"
        "  Torque: %9 Nm | PowerPerRpm: %10 | "
        "PressurePowerIndex: %11 | TorquePressureIndex: %12"
    )
        .arg(label)
        .arg(sp.SpeedDeviation)
        .arg(sp.SpeedAccuracy, 0, 'f', 2)
        .arg(sp.SpeedRatio, 0, 'f', 2)
        .arg(ep.ThreePhaseApparentPower, 0, 'f', 1)
        .arg(ep.ThreePhasePowerFactor, 0, 'f', 3)
        .arg(ep.SinglePhaseApparentPower, 0, 'f', 1)
        .arg(ep.SinglePhasePowerFactor, 0, 'f', 3)
        .arg(lp.Torque, 0, 'f', 2)
        .arg(lp.PowerPerRpm, 0, 'f', 4)
        .arg(lp.PressurePowerIndex, 0, 'f', 4)
        .arg(lp.TorquePressureIndex, 0, 'f', 3);
}

static void refreshAnalyticsLabel(QLabel *analyticsLabel,
                                  ModbusRTU_UI *uiRTU,
                                  ModbusTCP_UI *uiTCP) {
    if (analyticsLabel == nullptr) {
        return;
    }

    modbusConnection *rtuPtr = nullptr;
    modbusConnectionTCP *tcpPtr = nullptr;

    if (uiRTU != nullptr) {
        uiRTU->GetRTU(&rtuPtr);
    }
    if (uiTCP != nullptr) {
        uiTCP->GetTCP(&tcpPtr);
    }

    PerformanceAnalytics analytics(rtuPtr, tcpPtr);

    SpeedPerformance spRTU1{}, spRTU2{}, spTCP{};
    ElectricalPerformance epRTU1{}, epRTU2{}, epTCP{};
    LoadPowerAnalytics lpRTU1{}, lpRTU2{}, lpTCP{};

    analytics.ReadSpeedPerformance(&spRTU1, &spRTU2, &spTCP);
    analytics.ReadElectricalPerformance(&epRTU1, &epRTU2, &epTCP);
    analytics.ReadLoadPowerAnalytics(&lpRTU1, &lpRTU2, &lpTCP);

    const QString text =
        formatBusAnalyticsLine("RTU1", spRTU1, epRTU1, lpRTU1) + "\n\n" +
        formatBusAnalyticsLine("RTU2", spRTU2, epRTU2, lpRTU2) + "\n\n" +
        formatBusAnalyticsLine("TCP ", spTCP,  epTCP,  lpTCP);

    analyticsLabel->setText(text);
}
int Main_UI(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QMainWindow window;

    //main backgroundwindow
    QWidget *centralWidget = new QWidget;
    centralWidget->setStyleSheet("background-color: #000000");
    window.setCentralWidget(centralWidget);

 ModbusRTU_UI *uiRTU = new ModbusRTU_UI();
 uiRTU->setWindowTitle("Modbus RTU Connections");
 ModbusTCP_UI *uiTCP = new ModbusTCP_UI();
 uiTCP->setWindowTitle("Modbus TCP Connection");
 // buttons
     //modbus RTU
    QPushButton *ButtonRTU = new QPushButton(" RTU ", centralWidget);
    ButtonRTU->setGeometry(QRect(30, 180, 90, 38));
    buttonStyle(ButtonRTU);
    QObject::connect(ButtonRTU, &QPushButton::clicked, [uiRTU]() {
     uiRTU->show();
     uiRTU->raise();
     uiRTU->activateWindow();
    });
     //modbus TCP
     QPushButton *ButtonTCP = new QPushButton(" TCP ", centralWidget);
     ButtonTCP->setGeometry(QRect(30, 230, 90, 38));
     buttonStyle(ButtonTCP);
     QObject::connect(ButtonTCP, &QPushButton::clicked, [uiTCP]() {
     uiTCP->show();
     uiTCP->raise();
     uiTCP->activateWindow();
      });

 // Establish Connection Buttons
       //RTU
       QPushButton *RTUConnectionButton= new QPushButton("Establish RTU Connection ", centralWidget);
       RTUConnectionButton->setGeometry(QRect(30, 300, 200, 38));
       buttonStyle(RTUConnectionButton);
       bool RTUCondition =true;
      QObject::connect(RTUConnectionButton, &QPushButton::clicked, [uiRTU, RTUConnectionButton, &RTUCondition]() {
          if (RTUCondition==true) {
           uiRTU->EstablishConnection();
           RTUConnectionButton->setText("Close RTU Connection");
             RTUCondition = false;
          }else {
           uiRTU->CloseConnection();
           RTUConnectionButton->setText("Establish RTU Connection");
           RTUCondition = true;
          }
      });
     //TCP
      QPushButton *TCPConnectionButton= new QPushButton("Establish TCP Connection ", centralWidget);
      TCPConnectionButton->setGeometry(QRect(30, 350, 200, 38));
      buttonStyle(TCPConnectionButton);
      bool TCPCondition =true;
      QObject::connect(TCPConnectionButton, &QPushButton::clicked, [uiTCP, TCPConnectionButton, &TCPCondition]() {
        if (TCPCondition==true) {
           uiTCP->EstablishConnection();
           TCPConnectionButton->setText("Close TCP Connection");
           TCPCondition = false;
     }else {
           uiTCP->CloseConnection();
           TCPConnectionButton->setText("Establish TCP Connection");
           TCPCondition = true;
     }
 });
 //PerformanceAnalytics button
 QLabel *analyticsLabel = new QLabel("Analytics: --", centralWidget);
 analyticsLabel->setGeometry(QRect(300, 50, 680, 390));
 analyticsLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
 analyticsLabel->setWordWrap(true);
 analyticsLabel->setStyleSheet(
     "QLabel {"
     "    background-color: #121212;"
     "    color: #E6EDF3;"
     "    border: 1px solid #2A2F36;"
     "    border-radius: 6px;"
     "    padding: 10px;"
     "    font-family: monospace;"
     "    font-size: 12px;"
     "}"
 );

 QPushButton *PermAnalytics = new QPushButton(" Refresh and Update ", centralWidget);
 PermAnalytics->setGeometry(QRect(300, 440, 200, 38));
 buttonStyle(PermAnalytics);

 QObject::connect(PermAnalytics, &QPushButton::clicked, [uiRTU, uiTCP, analyticsLabel]() {
     refreshAnalyticsLabel(analyticsLabel, uiRTU, uiTCP);
 });
    window.setFixedSize(1024, 600);
    window.show();
   // return QApplication::exec();
    return a.exec();
}
