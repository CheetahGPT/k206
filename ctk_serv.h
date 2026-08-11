/*==============================================================================
 * ctk_serv.h — 触摸按键服务接口
 * 功能: 把触摸通道原始键值转换成"按下/松开/长按"事件
 *============================================================================*/

#ifndef __CTK_SERV_H__
#define __CTK_SERV_H__

#define CTK_NUM            4               /*按键数量: 温度/水量/出水/童锁 */

/*按键通道位定义(对应Config.h中Key0~Key3的SNS物理通道)*/
#define NK     0x0000UL                    /*无按键  */
#define K_TEMP ((ulong)0x01 << 0)          /*温度键(SNS18/PD5) */
#define K_VOL  ((ulong)0x01 << 1)          /*水量键(SNS19/PD6) */
#define K_TAKE ((ulong)0x01 << 2)          /*出水键(SNS20/PD7) */
#define K_LOCK ((ulong)0x01 << 3)          /*童锁键(SNS21/PD0) */

#define CTK_LONG_PRESS_MS  150             /*长按判定: 循环调用次数≈毫秒数 */

/* 按键事件位定义(每个通道占用3bit,组合进s_ctk_status) */
#define __CTK_BIT_PRESS    0x01UL          /*按下事件   */
#define __CTK_BIT_RELEASE  0x02UL          /*松开事件   */
#define __CTK_BIT_LONG     0x04UL          /*长按事件   */

/* 每个按键通道的事件位移位封装 */
#define CTK_CH0_STATUS  (0x07 << (0*3))
#define CTK_CH1_STATUS  (0x07 << (1*3))
#define CTK_CH2_STATUS  (0x07 << (2*3))
#define CTK_CH3_STATUS  (0x07 << (3*3))

#define CTK_CH0_PRESS   (__CTK_BIT_PRESS   << (0*3))
#define CTK_CH0_RELEASE (__CTK_BIT_RELEASE << (0*3))
#define CTK_CH0_LONG    (__CTK_BIT_LONG    << (0*3))

#define CTK_CH1_PRESS   (__CTK_BIT_PRESS   << (1*3))
#define CTK_CH1_RELEASE (__CTK_BIT_RELEASE << (1*3))
#define CTK_CH1_LONG    (__CTK_BIT_LONG    << (1*3))

#define CTK_CH2_PRESS   (__CTK_BIT_PRESS   << (2*3))
#define CTK_CH2_RELEASE (__CTK_BIT_RELEASE << (2*3))
#define CTK_CH2_LONG    (__CTK_BIT_LONG    << (2*3))

#define CTK_CH3_PRESS   (__CTK_BIT_PRESS   << (3*3))
#define CTK_CH3_RELEASE (__CTK_BIT_RELEASE << (3*3))
#define CTK_CH3_LONG    (__CTK_BIT_LONG    << (3*3))

/* 通道编号(配合CTK_GetStatus使用) */
#define CTK_CH_TEMP     0                  /*温度键   */
#define CTK_CH_VOLUME   1                  /*水量键   */
#define CTK_CH_TAKE     2                  /*出水键   */
#define CTK_CH_LOCK     3                  /*童锁键   */

void CTK_UserInit(void);          /*按键服务初始化,清事件       */
void CTK_Poll(void);              /*周期扫描: 检测按键边沿事件   */
uint CTK_GetStatus(uchar ch);     /*读取指定按键的当前事件        */
ulong CTK_GetMask(uchar idx);     /*读取指定按键的通道位掩码      */
void CTK_ClearAll(void);          /*清空所有按键事件             */

#endif /*__CTK_SERV_H__*/