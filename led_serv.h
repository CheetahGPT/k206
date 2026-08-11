/*==============================================================================
 * led_serv.h — 指示灯服务接口
 * 说明: 三个指示灯复用数码管SEG8段(位于GR1/GR2/GR3)
 *============================================================================*/

#ifndef __LED_SERV_H__
#define __LED_SERV_H__

void LED_Init(void);            /*全部熄灭                 */
void LED_SetTemp(uchar on);     /*D15 温度灯: 1亮0灭          */
void LED_SetVolume(uchar on);   /*D16 容量灯: 1亮0灭          */
void LED_SetLock(uchar on);     /*D17 童锁灯: 1亮0灭          */

#endif /*__LED_SERV_H__*/