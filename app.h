/*==============================================================================
 * app.h — 应用层接口声明
 * 内容: 工作状态枚举、温度/水量档位定义
 *============================================================================*/

#ifndef __APP_H__
#define __APP_H__

#define STATE_INIT       0   /*开机状态: 响蜂鸣器进入锁定      */
#define STATE_LOCKED     1   /*童锁状态: 各键无效,可解锁       */
#define STATE_NORMAL     2   /*正常状态: 可调温/调量/出水    */
#define STATE_DISPENSING 3   /*出水状态: 再按出水键停止       */

#define APP_TEMP_25C   0     /*温度档: 25℃   */
#define APP_TEMP_45C   1     /*温度档: 45℃   */
#define APP_TEMP_65C   2     /*温度档: 65℃   */
#define APP_TEMP_85C   3     /*温度档: 85℃   */
#define APP_TEMP_100C  4     /*温度档: 100℃   */

#define CUP_VOL_100  100     /*水量档: 100ml */
#define CUP_VOL_250  250     /*水量档: 250ml */
#define CUP_VOL_400  400     /*水量档: 400ml */

void App_Init(void);        /*初始化: 模块初始化+开机提示音  */
void App_20msTick(void);    /*周期任务: 按键扫描→状态机处理*/

#endif /*__APP_H__*/