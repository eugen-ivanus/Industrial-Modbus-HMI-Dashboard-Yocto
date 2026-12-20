#include "ModbusRTU_UI.h"
#include <QDebug>


ModbusRTU_UI::ModbusRTU_UI(QWidget *parent) : QWidget(parent) {
    setupUI();
}
void ModbusRTU_UI::GetRTU(modbusConnection **connRTU) {
    if (connRTU != nullptr) {
        *connRTU = &this->m_modbusConnection;
    }
}

void ModbusRTU_UI::EstablishConnection() {

    m_plc1Connected = m_modbusConnection.CreateModbusRTU_1();
    if (!m_plc1Connected) {
        qWarning() << "Connection Error: ModbusRTU Device NR1";
        setPlcUnavailable(m_plc1Widgets);
    }

    m_plc2Connected = m_modbusConnection.CreateModbusRTU_2();
    if (!m_plc2Connected) {
        qWarning() << "Connection Error: ModbusRTU Device NR2";
        setPlcUnavailable(m_plc2Widgets);
    }

    m_dataTimer = new QTimer(this);
    connect(m_dataTimer, &QTimer::timeout, this, &ModbusRTU_UI::updateModbusData);
    m_dataTimer->start(1000);
}
void ModbusRTU_UI::CloseConnection() {
    if (m_dataTimer != nullptr) {
        m_dataTimer->stop();
    }
    
    m_modbusConnection.CloseModbusRTU_1();
    m_modbusConnection.CloseModbusRTU_2();

    m_plc1Connected = false;
    m_plc2Connected = false;

    setPlcUnavailable(m_plc1Widgets);
    setPlcUnavailable(m_plc2Widgets);
}

PlcWidgets ModbusRTU_UI::createPlcBox(const QString &title) {
    PlcWidgets w;
    w.groupBox = new QGroupBox(title, this);
    auto *grid = new QGridLayout(w.groupBox);

    w.rpm = new QLabel("RPM: --", w.groupBox);
    w.rpmSetpoint = new QLabel("Setpoint: -- RPM", w.groupBox);
    w.temp = new QLabel("Temp: -- °C", w.groupBox);
    w.pressure = new QLabel("Pressure: -- Bar", w.groupBox);
    w.voltage = new QLabel("Voltage: -- V", w.groupBox);
    w.current = new QLabel("Current: -- A", w.groupBox);
    w.frequency = new QLabel("Frequency: -- Hz", w.groupBox);
    w.power = new QLabel("Power: -- kW", w.groupBox);
    w.motorStatus = new QLabel("Status: --", w.groupBox);
    w.alarmCode = new QLabel("Alarm: --", w.groupBox);
    w.operatingHours = new QLabel("Op. Hours: -- h", w.groupBox);

    grid->addWidget(w.rpm, 0, 0);
    grid->addWidget(w.rpmSetpoint, 0, 1);
    grid->addWidget(w.temp, 1, 0);
    grid->addWidget(w.pressure, 1, 1);
    grid->addWidget(w.voltage, 2, 0);
    grid->addWidget(w.current, 2, 1);
    grid->addWidget(w.frequency, 3, 0);
    grid->addWidget(w.power, 3, 1);
    grid->addWidget(w.motorStatus, 4, 0);
    grid->addWidget(w.alarmCode, 4, 1);
    grid->addWidget(w.operatingHours, 5, 0, 1, 2);

    return w;
}

void ModbusRTU_UI::setupUI() {
    m_mainLayout = new QHBoxLayout(this);


    m_plc1Widgets = createPlcBox("Modbus RTU Device 1");
    m_plc2Widgets = createPlcBox("Modbus RTU Device 2");

    m_mainLayout->addWidget(m_plc1Widgets.groupBox);
    m_mainLayout->addWidget(m_plc2Widgets.groupBox);

    setWindowTitle("Modbus RTU - PLC 1 & PLC 2");
    resize(820, 340);
}

void ModbusRTU_UI::updatePlcWidgets(PlcWidgets &w, const ModbusRTU_Data &data) {
    w.rpm->setText(QString("RPM: %1").arg(data.rpm));
    w.rpmSetpoint->setText(QString("Setpoint: %1 RPM").arg(data.rpmSetpoint));
    w.temp->setText(QString("Temp: %1 °C").arg(data.temp));
    w.pressure->setText(QString("Pressure: %1 Bar").arg(data.pressure));
    w.voltage->setText(QString("Voltage: %1 V").arg(data.voltage));
    w.current->setText(QString("Current: %1 A").arg(data.current));
    w.frequency->setText(QString("Frequency: %1 Hz").arg(data.frequency));
    w.power->setText(QString("Power: %1 kW").arg(data.power));
    w.motorStatus->setText(QString("Status: 0x%1").arg(data.motorStatus, 4, 16, QChar('0')));
    w.alarmCode->setText(QString("Alarm: %1").arg(data.alarmCode));
    w.operatingHours->setText(QString("Op. Hours: %1 h").arg(data.operatingHours));

    if (data.alarmCode != 0) {
        w.alarmCode->setStyleSheet("color: #d9534f; font-weight: bold;");
    } else {
        w.alarmCode->setStyleSheet("");
    }
}

void ModbusRTU_UI::setPlcUnavailable(PlcWidgets &w) {
    w.rpm->setText("RPM: N/A");
    w.rpmSetpoint->setText("Setpoint: N/A");
    w.temp->setText("Temp: N/A");
    w.pressure->setText("Pressure: N/A");
    w.voltage->setText("Voltage: N/A");
    w.current->setText("Current: N/A");
    w.frequency->setText("Frequency: N/A");
    w.power->setText("Power: N/A");
    w.motorStatus->setText("Status: OFFLINE");
    w.alarmCode->setText("Alarm: --");
    w.operatingHours->setText("Op. Hours: --");
}

void ModbusRTU_UI::updateModbusData() {
    if (m_plc1Connected) {
        ModbusRTU_Data plc1Data{};
        if (m_modbusConnection.ReadInfos_ModbusRTU_1(&plc1Data)) {
            updatePlcWidgets(m_plc1Widgets, plc1Data);
        } else {
            qWarning() << "Data Reading Error: ModbusRTU Device NR1";
        }
    }

    if (m_plc2Connected) {
        ModbusRTU_Data plc2Data{};
        if (m_modbusConnection.ReadInfos_ModbusRTU_2(&plc2Data)) {
            updatePlcWidgets(m_plc2Widgets, plc2Data);
        } else {
            qWarning() << "Data Reading Error: ModbusRTU Device NR1";
        }
    }
}