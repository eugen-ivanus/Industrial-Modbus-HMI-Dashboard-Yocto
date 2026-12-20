#include "ModbusTCP_UI.h"
#include <QDebug>

ModbusTCP_UI::ModbusTCP_UI(QWidget *parent) : QWidget(parent) {
    setupUI();

    m_dataTimer = new QTimer(this);
    connect(m_dataTimer, &QTimer::timeout, this, &ModbusTCP_UI::updateModbusData);
}

void ModbusTCP_UI::GetTCP(modbusConnectionTCP **connTCP) {
    if (connTCP != nullptr) {
        *connTCP = &this->m_modbusConnectionTCP;
    }
}

void ModbusTCP_UI::EstablishConnection() {
    m_ModbusTCP_Connected = m_modbusConnectionTCP.CreateModbusTCP();
    if (!m_ModbusTCP_Connected) {
        qWarning() << "Connection Error: ModbusTCP Device";
        setPlcUnavailable(m_plcWidgets);
        return;
    }

    if (m_dataTimer != nullptr && !m_dataTimer->isActive()) {
        m_dataTimer->start(1000);
    }
}

void ModbusTCP_UI::CloseConnection() {
    if (m_dataTimer != nullptr) {
        m_dataTimer->stop();
    }

    m_modbusConnectionTCP.CloseModbusTCP();
    m_ModbusTCP_Connected = false;
    setPlcUnavailable(m_plcWidgets);
}

TcpPlcWidgets ModbusTCP_UI::createPlcBox(const QString &title) {
    TcpPlcWidgets w;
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

void ModbusTCP_UI::setupUI() {
    m_mainLayout = new QHBoxLayout(this);
    m_plcWidgets = createPlcBox("Modbus TCP Device");
    m_mainLayout->addWidget(m_plcWidgets.groupBox);
    setWindowTitle("Modbus TCP - PLC ");
    resize(820, 340);
}

void ModbusTCP_UI::updatePlcWidgets(TcpPlcWidgets &w, const ModbusTCP_data &data) {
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

void ModbusTCP_UI::setPlcUnavailable(TcpPlcWidgets &w) {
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

void ModbusTCP_UI::updateModbusData() {
    if (m_ModbusTCP_Connected) {
        ModbusTCP_data plcData{};
        if (m_modbusConnectionTCP.ReadInfos_ModbusTCP(&plcData)) {
            updatePlcWidgets(m_plcWidgets, plcData);
        } else {
            qWarning() << "Data Reading Error: ModbusTCP Device";
        }
    }
}