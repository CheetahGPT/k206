#include "Config.h"
#include "hardware_drv.h"

#define PUMP_PWM_PERIOD_MS       (1000U / PUMP_PWM_FREQUENCY_HZ)
#define PUMP_DUTY_PER_TICK       (HARDWARE_DUTY_MAX / PUMP_PWM_PERIOD_MS)
#define HEATER_PWM_PERIOD_MS     (1000U / HEATER_PWM_FREQUENCY_HZ)

static uint xdata s_pump_duty = HARDWARE_DUTY_MAX;
static uchar xdata s_pump_enabled = 0;
static uchar xdata s_pump_phase = 0;
static uchar xdata s_pump_on_ticks = 0;
static uchar xdata s_pump_base_ticks = PUMP_PWM_PERIOD_MS;
static uchar xdata s_pump_remainder = 0;
static uchar xdata s_pump_dither = 0;

static uint xdata s_heater_duty = HARDWARE_DUTY_MAX;
static uchar xdata s_heater_enabled = 0;
static uint xdata s_heater_phase = 0;

uint xdata flow_mc_num = 0;
uint xdata g_heating_flow = 0;
uchar xdata FLOWMETER_flag = 0;
uchar xdata G_Flowmeter_flag = 0;

static uint xdata s_flow_no_pulse_ms = FLOWMETER_TIMEOUT_MS;
static uchar xdata s_flow_monitoring = 0;
static uchar xdata s_flow_stop_pending = 0;
static uchar xdata s_flow_stop_reason = FLOWMETER_STOP_NONE;

static uchar Hardware_EnterCritical(void)
{
    uchar irq_state;
    irq_state = EA;
    EA = 0;
    return irq_state;
}

static void Hardware_ExitCritical(uchar irq_state)
{
    EA = irq_state;
}

void Valve_Init(void)
{
    SET_PB5_L;
    SET_PB5_PU_OFF;
    SET_PB5_IO_OUT;
}

void Valve_Set(uchar enabled)
{
    if(enabled) SET_PB5_H;
    else SET_PB5_L;
}

void Valve_On(void)
{
    Valve_Set(1);
}

void Valve_Off(void)
{
    Valve_Set(0);
}

uchar Valve_IsOn(void)
{
    return GET_PB5 ? 1 : 0;
}

void Pump_Init(void)
{
    SET_PB0_L;
    SET_PB0_PU_OFF;
    SET_PB0_IO_OUT;
    s_pump_duty = HARDWARE_DUTY_MAX;
    s_pump_enabled = 0;
    s_pump_phase = 0;
    s_pump_on_ticks = 0;
    s_pump_base_ticks = PUMP_PWM_PERIOD_MS;
    s_pump_remainder = 0;
    s_pump_dither = 0;
}

void Pump_SetDuty(uint duty)
{
    uchar irq_state;
    if(duty > HARDWARE_DUTY_MAX) duty = HARDWARE_DUTY_MAX;

    irq_state = Hardware_EnterCritical();
    s_pump_duty = duty;
    s_pump_base_ticks = (uchar)(duty / PUMP_DUTY_PER_TICK);
    s_pump_remainder = (uchar)(duty % PUMP_DUTY_PER_TICK);
    s_pump_dither = 0;
    if((s_pump_enabled == 0) || (duty == 0)) SET_PB0_L;
    else if(duty == HARDWARE_DUTY_MAX) SET_PB0_H;
    Hardware_ExitCritical(irq_state);
}

uint Pump_GetDuty(void)
{
    uchar irq_state;
    uint duty;
    irq_state = Hardware_EnterCritical();
    duty = s_pump_duty;
    Hardware_ExitCritical(irq_state);
    return duty;
}

void Pump_On(void)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    s_pump_enabled = 1;
    s_pump_phase = 0;
    s_pump_dither = 0;
    if(s_pump_duty == HARDWARE_DUTY_MAX) SET_PB0_H;
    else SET_PB0_L;
    Hardware_ExitCritical(irq_state);
}

void Pump_Off(void)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    s_pump_enabled = 0;
    s_pump_phase = 0;
    SET_PB0_L;
    Hardware_ExitCritical(irq_state);
}

uchar Pump_IsOn(void)
{
    return s_pump_enabled;
}

static void Pump_1msTick(void)
{
    if((s_pump_enabled == 0) || (s_pump_duty == 0))
    {
        SET_PB0_L;
        s_pump_phase = 0;
        return;
    }

    if(s_pump_phase == 0)
    {
        s_pump_on_ticks = s_pump_base_ticks;
        s_pump_dither += s_pump_remainder;
        if(s_pump_dither >= PUMP_DUTY_PER_TICK)
        {
            s_pump_dither -= PUMP_DUTY_PER_TICK;
            if(s_pump_on_ticks < PUMP_PWM_PERIOD_MS) s_pump_on_ticks++;
        }
    }

    if(s_pump_phase < s_pump_on_ticks) SET_PB0_H;
    else SET_PB0_L;

    s_pump_phase++;
    if(s_pump_phase >= PUMP_PWM_PERIOD_MS) s_pump_phase = 0;
}

void Heater_Init(void)
{
    SET_PB6_L;
    SET_PB6_PU_OFF;
    SET_PB6_IO_OUT;
    s_heater_duty = HARDWARE_DUTY_MAX;
    s_heater_enabled = 0;
    s_heater_phase = 0;
}

void Heater_SetDuty(uint duty)
{
    uchar irq_state;
    if(duty > HARDWARE_DUTY_MAX) duty = HARDWARE_DUTY_MAX;

    irq_state = Hardware_EnterCritical();
    s_heater_duty = duty;
    if((s_heater_enabled == 0) || (duty == 0)) SET_PB6_L;
    else if(duty == HARDWARE_DUTY_MAX) SET_PB6_H;
    Hardware_ExitCritical(irq_state);
}

uint Heater_GetDuty(void)
{
    uchar irq_state;
    uint duty;
    irq_state = Hardware_EnterCritical();
    duty = s_heater_duty;
    Hardware_ExitCritical(irq_state);
    return duty;
}

void Heater_On(void)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    s_heater_enabled = 1;
    s_heater_phase = 0;
    if(s_heater_duty > 0) SET_PB6_H;
    else SET_PB6_L;
    Hardware_ExitCritical(irq_state);
}

void Heater_Off(void)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    s_heater_enabled = 0;
    s_heater_phase = 0;
    SET_PB6_L;
    Hardware_ExitCritical(irq_state);
}

uchar Heater_IsOn(void)
{
    return s_heater_enabled;
}

static void Heater_1msTick(void)
{
    if((s_heater_enabled == 0) || (s_heater_duty == 0))
    {
        SET_PB6_L;
        s_heater_phase = 0;
        return;
    }
    if(s_heater_duty >= HARDWARE_DUTY_MAX)
    {
        SET_PB6_H;
        s_heater_phase = 0;
        return;
    }

    if(s_heater_phase < s_heater_duty) SET_PB6_H;
    else SET_PB6_L;
    s_heater_phase++;
    if(s_heater_phase >= HEATER_PWM_PERIOD_MS) s_heater_phase = 0;
}

uint NTC_InletReadADC(void)
{
    return Get_ADC(NTC_INLET_ADC_CHANNEL);
}

uint NTC_OutletReadADC(void)
{
    return Get_ADC(NTC_OUTLET_ADC_CHANNEL);
}

void Flowmeter_Init(void)
{
    uchar irq_state;

    SET_PB3_IO_IN;
    SET_PB3_PU_ON;
    irq_state = Hardware_EnterCritical();
    flow_mc_num = 0;
    g_heating_flow = 0;
    FLOWMETER_flag = 0;
    G_Flowmeter_flag = 0;
    s_flow_no_pulse_ms = FLOWMETER_TIMEOUT_MS;
    s_flow_monitoring = 0;
    s_flow_stop_pending = 0;
    s_flow_stop_reason = FLOWMETER_STOP_NONE;
    Hardware_ExitCritical(irq_state);
}

void Flowmeter_PulseISR(void)
{
    if(flow_mc_num < 0xFFFFU) flow_mc_num++;
    FLOWMETER_flag = 1;
    if((s_flow_monitoring != 0) &&
       (g_heating_flow != 0) &&
       (flow_mc_num >= g_heating_flow))
    {
        s_flow_monitoring = 0;
        s_flow_stop_reason = FLOWMETER_STOP_TARGET_REACHED;
        s_flow_stop_pending = 1;
    }
}

void Flowmeter_1msTick(void)
{
    if(FLOWMETER_flag != 0)
    {
        FLOWMETER_flag = 0;
        G_Flowmeter_flag = 1;
        s_flow_no_pulse_ms = 0;
    }
    else if(s_flow_no_pulse_ms < FLOWMETER_TIMEOUT_MS)
    {
        s_flow_no_pulse_ms++;
        if(s_flow_no_pulse_ms >= FLOWMETER_TIMEOUT_MS)
        {
            G_Flowmeter_flag = 0;
            if(s_flow_monitoring != 0)
            {
                s_flow_monitoring = 0;
                s_flow_stop_reason = FLOWMETER_STOP_TIMEOUT;
                s_flow_stop_pending = 1;
            }
        }
    }
}

void Flowmeter_ResetCount(void)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    flow_mc_num = 0;
    Hardware_ExitCritical(irq_state);
}

uint Flowmeter_GetPulseCount(void)
{
    uchar irq_state;
    uint pulse_count;
    irq_state = Hardware_EnterCritical();
    pulse_count = flow_mc_num;
    Hardware_ExitCritical(irq_state);
    return pulse_count;
}

uint Flowmeter_PulsesToVolumeMl(uint pulse_count)
{
    ulong volume_ml;

    volume_ml = ((ulong)pulse_count * 100UL) /
                (ulong)FLOWMETER_PULSES_PER_ML_X100;
    if(volume_ml > 0xFFFFUL)
    {
        volume_ml = 0xFFFFUL;
    }
    return (uint)volume_ml;
}

uint Flowmeter_GetVolumeMl(void)
{
    return Flowmeter_PulsesToVolumeMl(Flowmeter_GetPulseCount());
}

void Flowmeter_SetTargetPulses(uint target_pulses)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    g_heating_flow = target_pulses;
    Hardware_ExitCritical(irq_state);
}

int get_flow_size(uchar cup_size)
{
    return ((int)cup_size * 10);
}

uint get_ES_heat_time(int flow_size)
{
    ulong pulse_count;
    if(flow_size <= 0) return 0;
    pulse_count = ((ulong)flow_size * 36UL) / 10UL;
    if(pulse_count > 0xFFFFUL) pulse_count = 0xFFFFUL;
    return (uint)pulse_count;
}

void Flowmeter_SetCupSize(uchar cup_size)
{
    Flowmeter_SetTargetPulses(get_ES_heat_time(get_flow_size(cup_size)));
}

void Flowmeter_Start(void)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    flow_mc_num = 0;
    FLOWMETER_flag = 0;
    G_Flowmeter_flag = 0;
    s_flow_no_pulse_ms = 0;
    s_flow_stop_pending = 0;
    s_flow_stop_reason = FLOWMETER_STOP_NONE;
    s_flow_monitoring = 1;
    Hardware_ExitCritical(irq_state);
}

void Flowmeter_Stop(void)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    s_flow_monitoring = 0;
    s_flow_stop_pending = 0;
    s_flow_stop_reason = FLOWMETER_STOP_NONE;
    Hardware_ExitCritical(irq_state);
}

uchar Flowmeter_IsMonitoring(void)
{
    return s_flow_monitoring;
}

uchar Flowmeter_GetStopReason(void)
{
    return s_flow_stop_reason;
}

void Flowmeter_ClearStopReason(void)
{
    uchar irq_state;
    irq_state = Hardware_EnterCritical();
    if(s_flow_stop_pending == 0)
    {
        s_flow_stop_reason = FLOWMETER_STOP_NONE;
    }
    Hardware_ExitCritical(irq_state);
}

uchar Flowmeter_check(void)
{
    uchar irq_state;
    uchar stop_reason;
    irq_state = Hardware_EnterCritical();
    if(s_flow_stop_pending != 0)
    {
        s_flow_stop_pending = 0;
        stop_reason = s_flow_stop_reason;
    }
    else stop_reason = FLOWMETER_STOP_NONE;
    Hardware_ExitCritical(irq_state);

    if(stop_reason != FLOWMETER_STOP_NONE) Hardware_EmergencyStop();
    return stop_reason;
}

void Hardware_EmergencyStop(void)
{
    Heater_Off();
    Pump_Off();
    Valve_Off();
}

void Hardware_1msTick(void)
{
    Pump_1msTick();
    Heater_1msTick();
    Flowmeter_1msTick();
}

void Hardware_Init(void)
{
    Valve_Init();
    Pump_Init();
    Heater_Init();
    Flowmeter_Init();
}
