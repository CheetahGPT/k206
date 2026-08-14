#ifndef __TESTMODULE_H__
#define __TESTMODULE_H__

/* 1: build the real-board PWM/valve test; 0: build the normal application. */
#define TESTMODULE_ENABLE          1

#define TESTMODULE_PWM_PUMP        0
#define TESTMODULE_PWM_HEATER      1

#define TESTMODULE_DUTY_STEP       100U

void TestModule_Init(void);
void TestModule_20msTick(void);
void TestModule_Stop(void);

uchar TestModule_GetPwmChannel(void);
uint TestModule_GetDuty(void);
uchar TestModule_GetValveState(void);

#endif
