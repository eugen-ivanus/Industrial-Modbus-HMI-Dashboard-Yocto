#include <modbus.h>
#include "modbusConnection.h"
#include <stdint.h>
#include <cstdint>
#include <QDebug>

modbusConnection::~modbusConnection() {
    CloseModbusRTU_1();
    CloseModbusRTU_2();
}
bool modbusConnection::CreateModbusRTU_1() {
    if (this->modbusRTU_1 != nullptr) {
        CloseModbusRTU_1();
    }
    this->modbusRTU_1 = modbus_new_rtu(
    "/dev/ttyUSB0", // name of serial port handle
    9600,// baud rate of the comunication
    'N',// parity
    8,//data bits
    1//stop bits
    );
    // check context creation
    if (this->modbusRTU_1 ==nullptr) {
        qWarning() << "Context Creation Error: ModbusRTU Device NR1";
        return false;
    }
    //setting timeout response (200 ms)
    if (modbus_set_response_timeout(this->modbusRTU_1,0,200000)==-1) {
        qWarning() << "Timeout Response Error: ModbusRTU Device NR1";
        CloseModbusRTU_1();
        return false;
    }

    //slave id
    if (modbus_set_slave(this->modbusRTU_1,1)==-1) {
        qWarning() << "SlaveID Error: ModbusRTU Device NR1";
        CloseModbusRTU_1();
        return false;
    }
    // establish connection
    if (modbus_connect(this->modbusRTU_1 ) == -1) {
        qWarning() << "Establish connection: ModbusRTU Device NR1";
       CloseModbusRTU_1();
        return false;
    }
    return true;
}
bool modbusConnection::CreateModbusRTU_2() {
    if (this->modbusRTU_2 != nullptr) {
        CloseModbusRTU_2();
    }
    this->modbusRTU_2 = modbus_new_rtu(
    "/dev/ttyUSB1", // name of serial port handle
    115200,// baud rate of the comunication
    'E',// parity
     8,//data bits
     1//stop bits
    );
    // check context creation
    if (this->modbusRTU_2 ==nullptr) {
        qWarning() << "Context Creation Error: ModbusRTU Device NR2";
        return false;
    }

    //setting timeout response (200 ms)
    if (modbus_set_response_timeout(this->modbusRTU_2,0,200000)==-1) {
        qWarning() << "Timeout Response Error: ModbusRTU Device NR2";
        CloseModbusRTU_2();
        return false;
    }

    //slave id
    if (modbus_set_slave(this->modbusRTU_2,3)==-1) {
        qWarning() << "SlaveID Error: ModbusRTU Device NR2";
        CloseModbusRTU_2();
        return false;
    }
    // establish connection
    if (modbus_connect(this->modbusRTU_2 ) == -1) {
        qWarning() << "Establish connection Error: ModbusRTU Device NR2";
        CloseModbusRTU_2();
        return false;
    }
    return true;
}

bool modbusConnection::ReadInfos_ModbusRTU_1(ModbusRTU_Data *modbusRTU_1_Data) {
    if (this->modbusRTU_1 ==nullptr|| modbusRTU_1_Data ==nullptr) {
        return false;
    }

    uint16_t registers[12]={};
    int result=modbus_read_registers(
        this->modbusRTU_1,
        100,// start address
        12,//number of registers
        registers
        );

    if (result!=12) {
        return false;
    }

    //assign values
    modbusRTU_1_Data-> rpm = registers[0];
    modbusRTU_1_Data -> temp=static_cast<int16_t>(registers[1]);
    modbusRTU_1_Data -> pressure = registers[2];
    modbusRTU_1_Data -> voltage = registers[3];
    modbusRTU_1_Data -> current = registers[4];
    modbusRTU_1_Data -> frequency = registers[5];
    modbusRTU_1_Data -> power = registers[6];
    modbusRTU_1_Data -> motorStatus = registers[7];
    modbusRTU_1_Data -> alarmCode = registers[8];
    modbusRTU_1_Data -> rpmSetpoint = registers[9];
    modbusRTU_1_Data -> operatingHours =
        (static_cast<uint32_t>(registers[10])<<16)|
            static_cast<uint32_t>(registers[11]);


   return true;
}

bool modbusConnection::ReadInfos_ModbusRTU_2(ModbusRTU_Data *modbusRTU_2_Data) {
    if (this->modbusRTU_2 ==nullptr|| modbusRTU_2_Data ==nullptr) {
        return false;
    }

    uint16_t registers[12]={};
    int result=modbus_read_registers(
        this->modbusRTU_2,
        100,//start address
        12,//number of registers
        registers
        );
    if (result!=12) {
        return false;
    }

    //assign values
    modbusRTU_2_Data-> rpm = registers[0];
    modbusRTU_2_Data -> temp = static_cast<int16_t>(registers[1]);
    modbusRTU_2_Data -> pressure = registers[2];
    modbusRTU_2_Data -> voltage = registers[3];
    modbusRTU_2_Data -> current = registers[4];
    modbusRTU_2_Data -> frequency = registers[5];
    modbusRTU_2_Data -> power = registers[6];
    modbusRTU_2_Data -> motorStatus = registers[7];
    modbusRTU_2_Data -> alarmCode = registers[8];
    modbusRTU_2_Data -> rpmSetpoint= registers[9];
    modbusRTU_2_Data -> operatingHours =
        (static_cast<uint32_t>(registers[10])<<16)|
            static_cast<uint32_t>(registers[11]);


    return true;
}

void modbusConnection::CloseModbusRTU_1() {
    if (this->modbusRTU_1 !=nullptr) {
        modbus_close(this->modbusRTU_1);
        modbus_free(this->modbusRTU_1);
        this->modbusRTU_1 = nullptr;
    }
}
void modbusConnection::CloseModbusRTU_2() {
    if (this->modbusRTU_2 !=nullptr) {
        modbus_close(this->modbusRTU_2);
        modbus_free(this->modbusRTU_2);
        this->modbusRTU_2 = nullptr;
    }
}
