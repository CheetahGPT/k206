/*==============================================================================
 * display_serv.h — 数码管显示服务接口
 * 说明: 硬件为TM1652 3位共阴数码管 + 指示灯复用SEG8段
 *============================================================================*/

#ifndef __DISPLAY_SERV_H__
#define __DISPLAY_SERV_H__

/*显示缓冲区下标: 0=控制命令 1~5=GR1~GR5位码 6/7=命令扩展*/
#define DIS_IDX_CMD   0
#define DIS_IDX_G1    1    /*百位/温度灯位  */
#define DIS_IDX_G2    2    /*十位/容量灯位  */
#define DIS_IDX_G3    3    /*个位/童锁灯位  */
#define DIS_IDX_G4    4
#define DIS_IDX_G5    5

#define DIS_SEG8 0x80      /*SEG8段位,复用为指示灯  */

/*指示灯位定义: 与数码管段位复用 */
#define DIS_LED_TEMP    DIS_SEG8   /*D15 温度灯 -> GR1 SEG8 */
#define DIS_LED_VOLUME  DIS_SEG8   /*D16 容量灯 -> GR2 SEG8 */
#define DIS_LED_LOCK    DIS_SEG8   /*D17 童锁灯 -> GR3 SEG8 */

#define TM1652_DELAY_NUM    6      /*TM1652发送节流延时   */

extern xdata uchar dis_data[];          /*显示缓冲区(主循环轮询发送) */
extern xdata uchar disdata_send_cnt;    /*当前发送字节下标           */
extern xdata uchar disdata_send_delay;  /*发送节流计数               */
extern bit disdata_send_flag;           /*发送状态: 1空闲可发,0发送中 */

extern uchar code __display_kv__[11];   /*0~9及'-'的段码表          */

void Display_Init(void);    /*上电清屏                  */
void Display_Serv(uint val);/*显示0~999数值,保留指示灯位 */

#endif /*__DISPLAY_SERV_H__*/