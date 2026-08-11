/*==============================================================================
 * display_serv.c — 数码管显示服务
 * 功能: TM1652驱动,3位共阴数码管显示0~999数值
 *       数码管GR1/GR2/GR3的SEG8段另作指示灯(D15温度/D16容量/D17童锁)
 *============================================================================*/

#include "Config.h"
#include "display_serv.h"

/*显示缓冲区,由主循环定时发送给TM1652*/
xdata uchar dis_data[8] = {0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0xFA};
bit disdata_send_flag = 1;              /*允许发送标志(发完自动清零)   */
xdata uchar disdata_send_delay = 0;     /*发送间隔延时计数             */
xdata uchar disdata_send_cnt = 0;       /*当前发送到第几个字节         */

/*数码管段码表: 0~9及"-"(下标10),高位置1点亮SEG8(即对应指示灯位)*/
uchar code __display_kv__[11] = {
    0x7B,   /*0: abcdef  */
    0x11,   /*1: bc      */
    0x6D,   /*2: abged   */
    0x75,   /*3: abgcd   */
    0x17,   /*4: fgbc    */
    0x76,   /*5: afgcd   */
    0x7E,   /*6: afgedc  */
    0x31,   /*7: abc     */
    0x7F,   /*8: 全部段   */
    0x77,   /*9: abfgcd  */
    0x6E    /*-: g       */
};

/*------------------------------------------------------------------------------
 * Display_Init: 上电清屏
 *---------------------------------------------------------------------------*/
void Display_Init(void)
{
    dis_data[DIS_IDX_G1] = 0x00;
    dis_data[DIS_IDX_G2] = 0x00;
    dis_data[DIS_IDX_G3] = 0x00;
    dis_data[DIS_IDX_G4] = 0x00;
    dis_data[DIS_IDX_G5] = 0x00;
}

/*------------------------------------------------------------------------------
 * Display_Serv: 显示三位数值(百位空则熄灭)
 * 说明: 保留各位SEG8指示灯状态,避免覆盖D15/D16/D17
 *---------------------------------------------------------------------------*/
void Display_Serv(uint val)
{
    uchar seg8;

    if(val > 999) val = 999;        /*限幅,最多三位 */

    seg8 = dis_data[DIS_IDX_G1] & DIS_SEG8;    /*保留D15温度灯 */
    dis_data[DIS_IDX_G1] = seg8;
    if(val >= 100)
        dis_data[DIS_IDX_G1] |= __display_kv__[val / 100];   /*百位 */

    seg8 = dis_data[DIS_IDX_G2] & DIS_SEG8;    /*保留D16容量灯 */
    dis_data[DIS_IDX_G2] = __display_kv__[(val / 10) % 10] | seg8; /*十位 */

    seg8 = dis_data[DIS_IDX_G3] & DIS_SEG8;    /*保留D17童锁灯 */
    dis_data[DIS_IDX_G3] = __display_kv__[val % 10] | seg8;        /*个位 */
}