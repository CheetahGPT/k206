#ifndef __HARDWARE_DRV_H__
#define __HARDWARE_DRV_H__

#define HARDWARE_DUTY_MAX              1000U
#define PUMP_PWM_FREQUENCY_HZ          100U
#define HEATER_PWM_FREQUENCY_HZ        1U

#define NTC_INLET_ADC_CHANNEL          9U
#define NTC_OUTLET_ADC_CHANNEL         16U

#define FLOWMETER_TIMEOUT_MS           80U
#define FLOWMETER_PULSES_PER_LITER     360U
#define FLOWMETER_PULSES_PER_ML_X100   36U

#define FLOWMETER_STOP_NONE            0U
#define FLOWMETER_STOP_TIMEOUT         1U
#define FLOWMETER_STOP_TARGET_REACHED  2U

extern uint xdata flow_mc_num;
extern uint xdata g_heating_flow;
extern uchar xdata FLOWMETER_flag;
extern uchar xdata G_Flowmeter_flag;

void Hardware_Init(void);
void Hardware_1msTick(void);
void Hardware_EmergencyStop(void);

void Valve_Init(void);
void Valve_Set(uchar enabled);
void Valve_On(void);
void Valve_Off(void);
uchar Valve_IsOn(void);

void Pump_Init(void);
void Pump_SetDuty(uint duty);
uint Pump_GetDuty(void);
void Pump_On(void);
void Pump_Off(void);
uchar Pump_IsOn(void);

void Heater_Init(void);
void Heater_SetDuty(uint duty);
uint Heater_GetDuty(void);
void Heater_On(void);
void Heater_Off(void);
uchar Heater_IsOn(void);

uint NTC_InletReadADC(void);
uint NTC_OutletReadADC(void);

void Flowmeter_Init(void);
void Flowmeter_PulseISR(void);
void Flowmeter_1msTick(void);
void Flowmeter_ResetCount(void);
uint Flowmeter_GetPulseCount(void);
uint Flowmeter_PulsesToVolumeMl(uint pulse_count);
uint Flowmeter_GetVolumeMl(void);
void Flowmeter_SetTargetPulses(uint target_pulses);
void Flowmeter_SetCupSize(uchar cup_size);
void Flowmeter_Start(void);
void Flowmeter_Stop(void);
uchar Flowmeter_IsMonitoring(void);
uchar Flowmeter_GetStopReason(void);
void Flowmeter_ClearStopReason(void);
uchar Flowmeter_check(void);

uint get_ES_heat_time(int flow_size);
int get_flow_size(uchar cup_size);

#endif
