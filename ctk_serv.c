/*==============================================================================
 * ctk_serv.c — 触摸按键服务层实现
 * 原理: 每周期比较 keys_flag(底层触摸扫描结果)与上次值,
 *       记录每个按键的 按下/松开/长按 事件,供应用查询
 *============================================================================*/

#include "Config.h"
#include "CTK_serv.h"

static xdata ulong s_prev_key = NK;         /*上次扫描到的按键组合      */
static xdata ulong s_ctk_status = 0;        /*各按键事件标志位        */
static xdata uint  s_longpress[CTK_NUM];    /*各按键持续按住计数       */
static xdata ulong ctk_ch_mask[CTK_NUM] = {K_TEMP, K_VOL, K_TAKE, K_LOCK};

/*------------------------------------------------------------------------------
 * __ctk_evt_detect: 边沿检测,产生按下/松开/长按事件
 *---------------------------------------------------------------------------*/
static void __ctk_evt_detect(void)
{
    ulong key = keys_flag;   /*当前所有触摸键状态位 */
    uchar i;
    for(i = 0; i < CTK_NUM; i++)
    {
        ulong mask = ctk_ch_mask[i];
        uchar shift = i * 3;    /*本通道事件在s_ctk_status中的移位 */

        if((key & mask) && !(s_prev_key & mask))
        {
            s_ctk_status |= (__CTK_BIT_PRESS << shift);  /*新按下  */
            s_longpress[i] = 0;
        }
        else if(!(key & mask) && (s_prev_key & mask))
        {
            s_ctk_status |= (__CTK_BIT_RELEASE << shift);/*新松开  */
            s_longpress[i] = 0;
        }
        else if((key & mask) && (s_prev_key & mask))
        {
            s_longpress[i]++;                            /*持续长按 */
            if(s_longpress[i] >= CTK_LONG_PRESS_MS)
            {
                s_ctk_status |= (__CTK_BIT_LONG << shift);
                s_longpress[i] = 0;
            }
        }
    }
    s_prev_key = key;
}

/*------------------------------------------------------------------------------
 * CTK_UserInit: 初始化状态变量
 *---------------------------------------------------------------------------*/
void CTK_UserInit(void)
{
    uchar i;
    s_prev_key = 0;
    s_ctk_status = 0;
    for(i = 0; i < CTK_NUM; i++)
    {
        s_longpress[i] = 0;
    }
}

/*------------------------------------------------------------------------------
 * CTK_Poll: 周期调用一次,更新按键事件(约20ms一次)
 *---------------------------------------------------------------------------*/
void CTK_Poll(void)
{
    __ctk_evt_detect();
}

/*------------------------------------------------------------------------------
 * CTK_GetStatus: 返回指定通道的事件标志(PRES/RELEASE/LONG), 无事件为0
 *---------------------------------------------------------------------------*/
uint CTK_GetStatus(uchar ch)
{
    if(ch >= CTK_NUM) return 0;
    return (s_ctk_status >> (ch * 3)) & 0x07;
}

/*------------------------------------------------------------------------------
 * CTK_ClearAll: 清空按键事件,应用处理完必须调用
 *---------------------------------------------------------------------------*/
void CTK_ClearAll(void)
{
    s_ctk_status = 0;
}

/*------------------------------------------------------------------------------
 * CTK_GetMask: 返回指定索引按键的物理通道掩码(用于调试)
 *---------------------------------------------------------------------------*/
ulong CTK_GetMask(uchar idx)
{
    if(idx >= CTK_NUM) return 0;
    return ctk_ch_mask[idx];
}