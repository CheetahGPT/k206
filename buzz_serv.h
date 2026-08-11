/*==============================================================================
 * buzz_serv.h — 蜂鸣器服务接口
 * 说明: PWM0_B(PB4)驱动4kHz无源蜂鸣器
 *============================================================================*/

#ifndef __BUZZ_SERV_H__
#define __BUZZ_SERV_H__

void Buzz_Init(void);   /*初始化PWM,默认静音         */
void Buzz_On(void);     /*蜂鸣器持续响                */
void Buzz_Off(void);    /*停止蜂鸣器                */
void Buzz_Single(void); /*短响一声(按键提示音)        */
void Buzz_Double(void); /*连响两声(提示音)            */

#endif /*__BUZZ_SERV_H__*/