#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QTimer>
#include "modbusConnection.h"

struct PlcWidgets {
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
class ModbusRTU_UI : public QWidget {
    Q_OBJECT
    public:
    explicit ModbusRTU_UI(QWidget *parent = nullptr);
    ~ModbusRTU_UI() override =default;
    void GetRTU(modbusConnection **connRTU);
    void EstablishConnection();
    void CloseConnection();
    private slots:
    void updateModbusData();// Called periodically by QTimer
private:
    void setupUI();
    PlcWidgets createPlcBox(const QString &title);
    void updatePlcWidgets(PlcWidgets &widgets, const ModbusRTU_Data &data);
    void setPlcUnavailable(PlcWidgets &widgets);

    QHBoxLayout *m_mainLayout = nullptr;
    PlcWidgets m_plc1Widgets;
    PlcWidgets m_plc2Widgets;

    modbusConnection m_modbusConnection;
    QTimer *m_dataTimer = nullptr;

    bool m_plc1Connected = false;
    bool m_plc2Connected = false;
};
