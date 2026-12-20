#pragma once
#include <modbus.h>
#include <stdint.h>

// data structure for modbusrtu infos reading
struct ModbusRTU_Data {
    uint16_t rpm;
    int16_t temp;
    uint16_t pressure;
    uint16_t voltage;
    uint16_t current;
    uint16_t frequency;
    uint16_t power;
    uint16_t motorStatus;
    uint16_t alarmCode;
    uint16_t rpmSetpoint;
    uint32_t operatingHours;
};

//modbus rtu connection class
class modbusConnection {
public:
//constructors & detructrs
    modbusConnection()=default;
    ~modbusConnection();
    modbusConnection(const modbusConnection&)=delete;
    modbusConnection& operator=(const modbusConnection&)=delete;

// create modbusrtu connection
    bool CreateModbusRTU_1();
    bool CreateModbusRTU_2();
// close functios
    void CloseModbusRTU_1();
    void CloseModbusRTU_2();
//read infos
    bool ReadInfos_ModbusRTU_1(ModbusRTU_Data* modbusRTU_1_Data);
    bool ReadInfos_ModbusRTU_2(ModbusRTU_Data* modbusRTU_2_Data);

protected:
    modbus_t *modbusRTU_1 = nullptr;//modbus rtu device nr1
    modbus_t *modbusRTU_2 = nullptr;//modbus rtu device nr2
};
