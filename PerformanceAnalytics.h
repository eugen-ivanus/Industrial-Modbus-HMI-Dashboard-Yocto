// PerformanceAnalytics.h
#pragma once
#include <cstdint>
#include "modbusConnection.h"
#include "modbusConnectionTCP.h"

struct SpeedPerformance {
    int32_t SpeedDeviation = 0;   // setpoint - rpm
    double SpeedAccuracy = 0.0;   // %
    double SpeedRatio = 0.0;      // %
};

struct ElectricalPerformance {
    double ThreePhaseApparentPower = 0.0;   // VA: sqrt(3) * U * I
    double ThreePhasePowerFactor = 0.0;     // P / ApparentPower (0..1)
    double SinglePhaseApparentPower = 0.0;   // VA: U * I
    double SinglePhasePowerFactor = 0.0;     // P / ApparentPower (0..1)
};
struct LoadPowerAnalytics {
    double Torque=0.0;
    double PowerPerRpm=0.0;
    double PressurePowerIndex=0.0;
    double TorquePressureIndex=0.0;

};
class PerformanceAnalytics {
public:
    PerformanceAnalytics(modbusConnection *connRTU, modbusConnectionTCP *connTCP);
    ~PerformanceAnalytics() = default;


    PerformanceAnalytics(const PerformanceAnalytics &) = delete;
    PerformanceAnalytics &operator=(const PerformanceAnalytics &) = delete;

    void ReadSpeedPerformance(SpeedPerformance *SP_RTU1, SpeedPerformance *SP_RTU2, SpeedPerformance *SP_TCP);
    void ReadElectricalPerformance(ElectricalPerformance *EP_RTU1, ElectricalPerformance *EP_RTU2, ElectricalPerformance *EP_TCP);
    void ReadLoadPowerAnalytics(LoadPowerAnalytics *LP_RTU1, LoadPowerAnalytics *LP_RTU2, LoadPowerAnalytics *LP_TCP);
private:
    modbusConnection *m_rtuConn=nullptr;
    modbusConnectionTCP *m_tcpConn=nullptr;
};