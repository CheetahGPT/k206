/*==============================================================================
 * app.c — 应用层
 * 功能: 开机自检、童锁控制、温度/水量循环、出水启停
 * 调用: 由 main 循环每约20ms调用 App_20msTick()
 *============================================================================*/

#include "Config.h"
#include "CTK_serv.h"     /*触摸按键服务: 读取按键事件   */
#include "buzz_serv.h"    /*蜂鸣器服务: 按键/开机提示音   */
#include "display_serv.h" /*显示服务: 数码管数值显示     */
#include "led_serv.h"     /*指示灯服务: 温度/容量/锁   */
#include "uart_proto.h"   /*语音协议: 语音指令解析        */
#include "app.h"

static xdata uchar g_state = STATE_INIT;        /*当前工作状态               */
static xdata uint s_init_cnt = 0;               /*开机提示音计时(20ms计数)    */
static xdata uchar s_temperature = APP_TEMP_25C;/*当前温度档位                */
static xdata uchar s_cup_vol_idx = 0;           /*容量档位下标(0=100,1=250,2=400)*/
static xdata uint s_volume = CUP_VOL_250;       /*当前出水量(ml)              */
static xdata uint s_dispense_cnt = 0;           /*出水累计量(ml),从0叠加到设定容量*/
static xdata uchar s_dispense_tick = 0;         /*出水显示叠加节拍计数(5=0.1秒)    */

bit s_volume_local = 0;   /*本地刚刚修改过水量标志(语音模块不重复写显示)   */

code uchar TEMP_DISP_MAP[5] = {25, 45, 65, 85, 100};        /*温度档→显示数值   */
code uint  CUP_VOL_MAP[3]   = {CUP_VOL_100, CUP_VOL_250, CUP_VOL_400};/*档→ml */

/*------------------------------------------------------------------------------
 * App_ShowTemp: 显示当前温度档,并点亮温度灯(D15)
 *---------------------------------------------------------------------------*/
static void App_ShowTemp(void)
{
    LED_SetVolume(0);   /*熄灭容量灯       */
    LED_SetTemp(1);     /*点亮温度灯       */
    Display_Serv(TEMP_DISP_MAP[s_temperature]);
}

/*------------------------------------------------------------------------------
 * App_ShowVolume: 显示当前水量,并点亮容量灯(D16)
 *---------------------------------------------------------------------------*/
static void App_ShowVolume(void)
{
    LED_SetTemp(0);     /*熄灭温度灯       */
    LED_SetVolume(1);   /*点亮容量灯       */
    Display_Serv(s_volume);
}

/*------------------------------------------------------------------------------
 * App_Init: 全部初始化,开机显示25度+童锁灯+蜂鸣器长响(由状态机计时1秒)
 *---------------------------------------------------------------------------*/
void App_Init(void)
{
    g_state = STATE_INIT;      /*先进入开机自检状态   */
    s_init_cnt = 0;
    s_temperature = APP_TEMP_25C;  /*默认25度          */
    s_cup_vol_idx = 0;
    s_volume = CUP_VOL_250;       /*默认250ml        */

    CTK_UserInit();      /*按键服务初始化      */
    Buzz_Init();         /*蜂鸣器初始化(不响)  */
    Display_Init();      /*显示清零            */
    LED_Init();          /*指示灯全灭          */

    App_ShowTemp();       /*显示25℃            */
    LED_SetLock(1);       /*开机默认上锁        */
    Buzz_On();            /*开机提示音开始,计时1秒后停 */
}

/*------------------------------------------------------------------------------
 * App_20msTick: 周期任务,处理按键事件的状态机
 *  按键事件: __CTK_BIT_PRESS按下 / __CTK_BIT_RELEASE松开 / __CTK_BIT_LONG长按
 * 按键分配: 温度键PD5 水量键PD6 出水键PD7 童锁键PD0
 *---------------------------------------------------------------------------*/
void App_20msTick(void)
{
    uint st;    /*中间变量: 按键状态临时值 */

    switch(g_state)
    {
    /*------ 开机组: 开机提示音响1秒,随后进入童锁状态 ------*/
    case STATE_INIT:
        s_init_cnt++;
        if(s_init_cnt == 50)     /*满1秒(50×20ms)停止提示音 */
        {
            Buzz_Off();
        }
        if(s_init_cnt >= 60)     /*1.2秒后进入童锁状态 */
        {
            s_init_cnt = 0;
            g_state = STATE_LOCKED;
        }
        break;

    /*------ 童锁状态: 按童锁键解锁,其他键只响不动作 ------*/
    case STATE_LOCKED:
        st = CTK_GetStatus(CTK_CH_LOCK);
        if(st & __CTK_BIT_RELEASE)         /*童锁键松开 → 解锁 */
        {
            Buzz_Single();                 /*按键提示音        */
            LED_SetLock(0);                /*熄灭童锁灯         */
            g_state = STATE_NORMAL;        /*进入正常状态       */
        }
        else if(CTK_GetStatus(CTK_CH_TEMP) | CTK_GetStatus(CTK_CH_VOLUME)
              | CTK_GetStatus(CTK_CH_TAKE))
        {
            Buzz_Single();                 /*锁定中其他键: 只响 */
        }
        break;

    /*------ 正常状态: 调整温度/水量/出水/上锁 ------*/
    case STATE_NORMAL:
        if(CTK_GetStatus(CTK_CH_TEMP) & __CTK_BIT_RELEASE)   /*温度键   */
        {
            Buzz_Single();                 /*按键提示音 */
            s_temperature++;               /*温度+1档   */
            if(s_temperature > APP_TEMP_100C) s_temperature = APP_TEMP_25C;/*回卷 */
            App_ShowTemp();                /*刷新显示   */
        }
        else if(CTK_GetStatus(CTK_CH_VOLUME) & __CTK_BIT_RELEASE)  /*水量键 */
        {
            Buzz_Single();
            s_cup_vol_idx++;                     /*切换下一档   */
            if(s_cup_vol_idx >= 3) s_cup_vol_idx = 0;
            s_volume = CUP_VOL_MAP[s_cup_vol_idx];
            App_ShowVolume();
        }
        else if(CTK_GetStatus(CTK_CH_TAKE) & __CTK_BIT_RELEASE)  /*出水键 */
        {
            Buzz_Single();
            s_dispense_cnt = 0;              /*出水计数从0开始       */
            s_dispense_tick = 0;             /*叠加节拍清零          */
            LED_SetTemp(0);                  /*熄灭温度灯           */
            LED_SetVolume(1);                /*点亮容量灯           */
            Display_Serv(0);                 /*显示从0起步          */
            g_state = STATE_DISPENSING;      /*进入出水状态         */
        }
        else if(CTK_GetStatus(CTK_CH_LOCK) & __CTK_BIT_RELEASE)  /*童锁键 */
        {
            Buzz_Single();
            LED_SetLock(1);                  /*点亮童锁灯   */
            g_state = STATE_LOCKED;          /*进入锁定     */
        }
        break;

    /*------ 出水状态: 再按出水键停止,其他键只响 ------*/
    case STATE_DISPENSING:
        if(CTK_GetStatus(CTK_CH_TAKE) & __CTK_BIT_RELEASE)   /*再按出水 */
        {
            Buzz_Single();
            g_state = STATE_NORMAL;          /*回到正常状态 */
            App_ShowTemp();                  /*恢复显示温度 */
        }
        else if(CTK_GetStatus(CTK_CH_TEMP) | CTK_GetStatus(CTK_CH_VOLUME)
              | CTK_GetStatus(CTK_CH_LOCK))
        {
            Buzz_Single();                   /*出水期间其他键只响 */
        }
        else
        {
            s_dispense_tick++;               /*20ms周期计数        */
            if(s_dispense_tick >= 5)         /*满0.1秒(5×20ms)    */
            {
                s_dispense_tick = 0;
                if(s_dispense_cnt < s_volume)/*未达到设定容量      */
                {
                    s_dispense_cnt++;        /*每0.1秒叠加1(ml)   */
                    Display_Serv(s_dispense_cnt);/*累加显示        */
                    if(s_dispense_cnt >= s_volume)  /*加到设定容量 */
                    {
                        Buzz_Single();       /*提示音: 出水结束   */
                        g_state = STATE_NORMAL;  /*自动回到待机    */
                        App_ShowTemp();      /*恢复显示温度       */
                    }
                }
            }
        }
        break;

    default:
        g_state = STATE_NORMAL;
        break;
    }

    CTK_ClearAll();   /*清除本次所有按键事件 */
}