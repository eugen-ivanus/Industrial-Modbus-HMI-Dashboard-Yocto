#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QTimer>
#include "modbusConnectionTCP.h"

struct TcpPlcWidgets {
    QGroupBox *groupBox = nullptr;
    QLabel *rpm = nullptr;
    QLabel *temp = nullptr;
    QLabel *pressure = nullptr;
    QLabel *voltage = nullptr;
    QLabel *current = nullptr;
    QLabel *frequency = nullptr;
    QLabel *power = nullptr;
    QLabel *motorStatus = nullptr;
    QLabel *alarmCode = nullptr;
    QLabel *rpmSetpoint = nullptr;
    QLabel *operatingHours = nullptr;
};

class ModbusTCP_UI : public QWidget {
    Q_OBJECT
public:
    explicit ModbusTCP_UI(QWidget *parent = nullptr);
    ~ModbusTCP_UI() override = default;

    void GetTCP(modbusConnectionTCP **connTCP);
    void EstablishConnection();
    void CloseConnection();

private slots:
    void updateModbusData(); // Called periodically by QTimer

private:
    void setupUI();
    TcpPlcWidgets createPlcBox(const QString &title);
    void updatePlcWidgets(TcpPlcWidgets &widgets, const ModbusTCP_data &data);
    void setPlcUnavailable(TcpPlcWidgets &widgets);

    QHBoxLayout *m_mainLayout = nullptr;
    TcpPlcWidgets m_plcWidgets;

    modbusConnectionTCP m_modbusConnectionTCP;
    QTimer *m_dataTimer = nullptr;
    bool m_ModbusTCP_Connected = false;
};