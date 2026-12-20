#include "modbusConnectionTCP.h"
#include <stdint.h>
#include <cstdint>
#include <QDebug>

modbusConnectionTCP::~modbusConnectionTCP() {
    CloseModbusTCP();
}
bool modbusConnectionTCP::CreateModbusTCP() {
    if (this->modbusTCP != nullptr) {
        CloseModbusTCP();
    }
    this->modbusTCP =modbus_new_tcp(
        "192.168.1.100", // plc (tcp device) ip adress
        502 //port
        );

    // check context creation
    if (this->modbusTCP == nullptr) {
        qWarning() << "Context Creation Error: ModbusTCP Device";
        return false;
    }
    //setting timeout response (200 ms)
    if (modbus_set_response_timeout(this->modbusTCP,0,200000)==-1) {
        qWarning() << "Timeout Response Error: ModbusTCP Device";
        CloseModbusTCP();
        return false;
    }
   // slave id
    if (modbus_set_slave(this->modbusTCP,1)==-1) {
        qWarning() << "SlaveID Error: ModbusTCP Device";
        CloseModbusTCP();
        return false;
    }
    // establish connection
    if (modbus_connect(this->modbusTCP)==-1) {
        qWarning() << "Establish Connection Error: ModbusTCP Device";
        CloseModbusTCP();
        return false;
    }

    return true;
}
void modbusConnectionTCP::CloseModbusTCP() {
    if (this->modbusTCP != nullptr) {
        modbus_close(this->modbusTCP);
        modbus_free(this->modbusTCP);
        this->modbusTCP = nullptr;
    }
}
bool modbusConnectionTCP::ReadInfos_ModbusTCP(ModbusTCP_data * modbusTCP) {
   if (this->modbusTCP == nullptr||modbusTCP == nullptr) {
       return false;
   }
    uint16_t registers[12]={};
    int result=modbus_read_registers(
        this->modbusTCP,
        100,//start address
        12,//number of registers
        registers
        );
    if (result!=12) {
        return false;
    }

    //assign values
    modbusTCP-> rpm = registers[0];
    modbusTCP -> temp = static_cast<int16_t>(registers[1]);
    modbusTCP -> pressure = registers[2];
    modbusTCP -> voltage = registers[3];
    modbusTCP -> current = registers[4];
    modbusTCP-> frequency = registers[5];
    modbusTCP -> power = registers[6];
    modbusTCP -> motorStatus = registers[7];
    modbusTCP -> alarmCode = registers[8];
    modbusTCP -> rpmSetpoint= registers[9];
    modbusTCP -> operatingHours =
        (static_cast<uint32_t>(registers[10])<<16)|
            static_cast<uint32_t>(registers[11]);


  return true;
}
