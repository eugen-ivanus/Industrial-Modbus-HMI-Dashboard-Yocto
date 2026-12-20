// PerformanceAnalytics.cpp
#include "PerformanceAnalytics.h"
#include <cmath>


PerformanceAnalytics::PerformanceAnalytics(modbusConnection *connRTU, modbusConnectionTCP *connTCP) {
    this->m_rtuConn = connRTU;
    this->m_tcpConn = connTCP;
}
void PerformanceAnalytics::ReadSpeedPerformance(SpeedPerformance *SP_RTU1,
                                                SpeedPerformance *SP_RTU2,
                                                SpeedPerformance *SP_TCP) {
    bool check = true;
    if (this->m_rtuConn!=nullptr) {
        if (SP_RTU1 != nullptr) {
            ModbusRTU_Data d1{};
            if (m_rtuConn->ReadInfos_ModbusRTU_1(&d1)) {
                SP_RTU1->SpeedDeviation = static_cast<int32_t>(d1.rpmSetpoint) - static_cast<int32_t>(d1.rpm);
                if (d1.rpmSetpoint != 0) {
                    double relErr = std::abs(static_cast<double>(d1.rpmSetpoint) - static_cast<double>(d1.rpm))
                                    / static_cast<double>(d1.rpmSetpoint);
                    SP_RTU1->SpeedAccuracy = (1.0 - relErr) * 100.0;
                    SP_RTU1->SpeedRatio = (static_cast<double>(d1.rpm) / static_cast<double>(d1.rpmSetpoint)) * 100.0;
                }
            }
        }

        if (SP_RTU2 != nullptr) {
            ModbusRTU_Data d2{};
            if (m_rtuConn->ReadInfos_ModbusRTU_2(&d2)) {
                SP_RTU2->SpeedDeviation = static_cast<int32_t>(d2.rpmSetpoint) - static_cast<int32_t>(d2.rpm);
                if (d2.rpmSetpoint != 0) {
                    double relErr = std::abs(static_cast<double>(d2.rpmSetpoint) - static_cast<double>(d2.rpm))
                                    / static_cast<double>(d2.rpmSetpoint);
                    SP_RTU2->SpeedAccuracy = (1.0 - relErr) * 100.0;
                    SP_RTU2->SpeedRatio = (static_cast<double>(d2.rpm) / static_cast<double>(d2.rpmSetpoint)) * 100.0;
                }
            }
        }
    }else {
        check =false;
    }
    if (this->m_tcpConn!=nullptr) {
        if (SP_TCP != nullptr) {
            ModbusTCP_data dTcp{};
            if (m_tcpConn->ReadInfos_ModbusTCP(&dTcp)) {
                SP_TCP->SpeedDeviation = static_cast<int32_t>(dTcp.rpmSetpoint) - static_cast<int32_t>(dTcp.rpm);
                if (dTcp.rpmSetpoint != 0) {
                    double relErr = std::abs(static_cast<double>(dTcp.rpmSetpoint) - static_cast<double>(dTcp.rpm))
                                    / static_cast<double>(dTcp.rpmSetpoint);
                    SP_TCP->SpeedAccuracy = (1.0 - relErr) * 100.0;
                    SP_TCP->SpeedRatio = (static_cast<double>(dTcp.rpm) / static_cast<double>(dTcp.rpmSetpoint)) * 100.0;
                }
            }
        }

    }else {
        check =false;
    }
    if (check==false) {
        return;
    }
}
void PerformanceAnalytics::ReadElectricalPerformance(ElectricalPerformance *EP_RTU1,
                                                     ElectricalPerformance *EP_RTU2,
                                                     ElectricalPerformance *EP_TCP ) {
    bool check = true;
    if (m_rtuConn!=nullptr) {
        if (EP_RTU1 != nullptr) {
            ModbusRTU_Data d1{};
            if (m_rtuConn->ReadInfos_ModbusRTU_1(&d1)) {
                EP_RTU1->ThreePhaseApparentPower= sqrt(3)*static_cast<double>(d1.voltage)*static_cast<double>(d1.current);
                EP_RTU1->SinglePhaseApparentPower= static_cast<double>(d1.voltage)*static_cast<double>(d1.current);
                if (d1.power != 0.0) {
                    if (EP_RTU1->ThreePhaseApparentPower!=0.0) {
                        EP_RTU1->ThreePhasePowerFactor= static_cast<double>(d1.power*1000.0)/EP_RTU1->ThreePhaseApparentPower;
                    }
                    if (EP_RTU1->SinglePhaseApparentPower!=0.0) {
                        EP_RTU1->SinglePhasePowerFactor= static_cast<double>(d1.power*1000.0)/EP_RTU1->SinglePhaseApparentPower;
                    }
                }
            }
        }
        if (EP_RTU2 != nullptr) {
            ModbusRTU_Data d2{};
            if (m_rtuConn->ReadInfos_ModbusRTU_2(&d2)) {
                EP_RTU2->ThreePhaseApparentPower= sqrt(3)*static_cast<double>(d2.voltage)*static_cast<double>(d2.current);
                EP_RTU2->SinglePhaseApparentPower= static_cast<double>(d2.voltage)*static_cast<double>(d2.current);
                if (d2.power != 0.0) {
                    if (EP_RTU2->ThreePhaseApparentPower!=0.0) {
                        EP_RTU2->ThreePhasePowerFactor= static_cast<double>(d2.power*1000.0)/EP_RTU2->ThreePhaseApparentPower;
                    }
                    if (EP_RTU2->SinglePhaseApparentPower!=0.0) {
                        EP_RTU2->SinglePhasePowerFactor= static_cast<double>(d2.power*1000.0)/EP_RTU2->SinglePhaseApparentPower;
                    }
                }

            }
        }
    }else {
        check = false;
    }
    if (m_tcpConn!=nullptr) {
        if (EP_TCP != nullptr) {
            ModbusTCP_data dTcp{};
            if (m_tcpConn->ReadInfos_ModbusTCP(&dTcp)) {
                EP_TCP->ThreePhaseApparentPower= sqrt(3)*static_cast<double>(dTcp.voltage)*static_cast<double>(dTcp.current);
                EP_TCP->SinglePhaseApparentPower= static_cast<double>(dTcp.voltage)*static_cast<double>(dTcp.current);
                if (dTcp.power != 0.0) {
                    if (EP_TCP->ThreePhaseApparentPower!=0.0) {
                        EP_TCP->ThreePhasePowerFactor= static_cast<double>(dTcp.power*1000.0)/EP_TCP->ThreePhaseApparentPower;
                    }
                    if (EP_TCP->SinglePhaseApparentPower!=0.0) {
                        EP_TCP->SinglePhasePowerFactor= static_cast<double>(dTcp.power*1000.0)/EP_TCP->SinglePhaseApparentPower;
                    }
                }
            }
        }
    }else {
        check = false;
    }
    if (check==false) {
        return;
    }

}

void PerformanceAnalytics::ReadLoadPowerAnalytics(LoadPowerAnalytics *LP_RTU1,
                                                  LoadPowerAnalytics *LP_RTU2,
                                                  LoadPowerAnalytics *LP_TCP) {
    bool check = true;
    if (m_rtuConn!=nullptr) {
        if (LP_RTU1 != nullptr) {
            ModbusRTU_Data d1{};
            if (m_rtuConn->ReadInfos_ModbusRTU_1(&d1)) {
                if (d1.rpm != 0.0) {
                    LP_RTU1->Torque=9550*static_cast<double>(d1.power)/static_cast<double>(d1.rpm);
                    LP_RTU1->PowerPerRpm= static_cast<double>(d1.power)/static_cast<double>(d1.rpm);
                }
                if (d1.power != 0.0) {
                    LP_RTU1->PressurePowerIndex= static_cast<double>(d1.pressure)/static_cast<double>(d1.power);
                }
                if (d1.pressure != 0.0) {
                    LP_RTU1->TorquePressureIndex=LP_RTU1->Torque/static_cast<double>(d1.pressure);
                }
            }
        }
        if (LP_RTU2 != nullptr) {
            ModbusRTU_Data d2{};
            if (m_rtuConn->ReadInfos_ModbusRTU_2(&d2)) {
                if (d2.rpm != 0.0) {
                    LP_RTU2->Torque=9550*static_cast<double>(d2.power)/static_cast<double>(d2.rpm);
                    LP_RTU2->PowerPerRpm= static_cast<double>(d2.power)/static_cast<double>(d2.rpm);
                }
                if (d2.power != 0.0) {
                    LP_RTU2->PressurePowerIndex= static_cast<double>(d2.pressure)/static_cast<double>(d2.power);
                }
                if (d2.pressure != 0.0) {
                    LP_RTU2->TorquePressureIndex=LP_RTU2->Torque/static_cast<double>(d2.pressure);
                }
            }
        }
    }else {
        check = false;
    }
    if (m_tcpConn!=nullptr) {
        if (LP_TCP != nullptr) {
            ModbusTCP_data dTcp{};
            if (m_tcpConn->ReadInfos_ModbusTCP(&dTcp)) {
                if (dTcp.rpm != 0.0) {
                    LP_TCP->Torque=9550*static_cast<double>(dTcp.power)/static_cast<double>(dTcp.rpm);
                    LP_TCP->PowerPerRpm= static_cast<double>(dTcp.power)/static_cast<double>(dTcp.rpm);
                }
                if (dTcp.power != 0.0) {
                    LP_TCP->PressurePowerIndex= static_cast<double>(dTcp.pressure)/static_cast<double>(dTcp.power);
                }
                if (dTcp.pressure != 0.0) {
                    LP_TCP->TorquePressureIndex=LP_TCP->Torque/static_cast<double>(dTcp.pressure);
                }
            }
        }
    }else {
        check = false;
    }
    if (check==false) {
        return;
    }
}
