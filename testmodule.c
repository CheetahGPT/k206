#include "Config.h"
#include "ctk_serv.h"
#include "buzz_serv.h"
#include "display_serv.h"
#include "led_serv.h"
#include "hardware_drv.h"
#include "testmodule.h"

static uchar xdata s_pwm_channel = TESTMODULE_PWM_PUMP;
static uint xdata s_pwm_duty = 0U;
static uchar xdata s_valve_on = 0U;

static void TestModule_ShowState(void)
{
    /* Display duty as 000..100 percent. */
    Display_Serv(s_pwm_duty / 10U);
    LED_SetVolume(s_pwm_channel == TESTMODULE_PWM_PUMP);
    LED_SetTemp(s_pwm_channel == TESTMODULE_PWM_HEATER);
    LED_SetLock(s_valve_on);
}

static void TestModule_ApplyPwm(void)
{
    /* Only one power output is allowed to run during the bench test. */
    Pump_Off();
    Heater_Off();

    if(s_pwm_duty == 0U)
    {
        return;
    }

    if(s_pwm_channel == TESTMODULE_PWM_PUMP)
    {
        Pump_SetDuty(s_pwm_duty);
        Pump_On();
    }
    else
    {
        Heater_SetDuty(s_pwm_duty);
        Heater_On();
    }
}

void TestModule_Init(void)
{
    s_pwm_channel = TESTMODULE_PWM_PUMP;
    s_pwm_duty = 0U;
    s_valve_on = 0U;

    CTK_UserInit();
    Buzz_Init();
    Display_Init();
    LED_Init();

    Hardware_EmergencyStop();
    TestModule_ShowState();
}

void TestModule_20msTick(void)
{
    if(CTK_GetStatus(CTK_CH_TEMP) & __CTK_BIT_RELEASE)
    {
        /* Temperature key: switch between PB0 pump and PB6 heater PWM. */
        if(s_pwm_channel == TESTMODULE_PWM_PUMP)
        {
            s_pwm_channel = TESTMODULE_PWM_HEATER;
        }
        else
        {
            s_pwm_channel = TESTMODULE_PWM_PUMP;
        }
        TestModule_ApplyPwm();
        Buzz_Single();
    }
    else if(CTK_GetStatus(CTK_CH_VOLUME) & __CTK_BIT_RELEASE)
    {
        /* Volume key: decrease duty by 10%. */
        if(s_pwm_duty >= TESTMODULE_DUTY_STEP)
        {
            s_pwm_duty -= TESTMODULE_DUTY_STEP;
        }
        else
        {
            s_pwm_duty = 0U;
        }
        TestModule_ApplyPwm();
        Buzz_Single();
    }
    else if(CTK_GetStatus(CTK_CH_TAKE) & __CTK_BIT_RELEASE)
    {
        /* Take-water key: increase duty by 10%. */
        if(s_pwm_duty <= (HARDWARE_DUTY_MAX - TESTMODULE_DUTY_STEP))
        {
            s_pwm_duty += TESTMODULE_DUTY_STEP;
        }
        else
        {
            s_pwm_duty = HARDWARE_DUTY_MAX;
        }
        TestModule_ApplyPwm();
        Buzz_Single();
    }
    else if(CTK_GetStatus(CTK_CH_LOCK) & __CTK_BIT_RELEASE)
    {
        /* Lock key: toggle the PB5 solenoid valve. */
        s_valve_on = !s_valve_on;
        Valve_Set(s_valve_on);
        Buzz_Single();
    }

    TestModule_ShowState();
    CTK_ClearAll();
}

void TestModule_Stop(void)
{
    s_pwm_duty = 0U;
    s_valve_on = 0U;
    Hardware_EmergencyStop();
    TestModule_ShowState();
}

uchar TestModule_GetPwmChannel(void)
{
    return s_pwm_channel;
}

uint TestModule_GetDuty(void)
{
    return s_pwm_duty;
}

uchar TestModule_GetValveState(void)
{
    return s_valve_on;
}
