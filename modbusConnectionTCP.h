#pragma once
#include <modbus.h>
#include <stdint.h>

// data structure for modbusTCP infos reading
struct ModbusTCP_data {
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
class modbusConnectionTCP {
    public:

    modbusConnectionTCP()=default;
    ~modbusConnectionTCP();
    modbusConnectionTCP(const modbusConnectionTCP&)=delete;
    modbusConnectionTCP& operator=(const modbusConnectionTCP&)=delete;

    // create modbustcp connection
    bool CreateModbusTCP();
    // close functios
    void CloseModbusTCP();
    //read infos
    bool ReadInfos_ModbusTCP(ModbusTCP_data* modbusTCP);

protected:
    modbus_t *modbusTCP= nullptr; //TCP modbus device;

};