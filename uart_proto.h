#ifndef __UART_PROTO_H__
#define __UART_PROTO_H__

#define UP_HEADER_0      0x99
#define UP_HEADER_1      0xFF
#define UP_FRAME_LEN     9
#define UP_REC_FRAME_LEN 9

#define UP_IDX_TAKE      2
#define UP_IDX_SETTING   3
#define UP_IDX_VOL       4
#define UP_IDX_UV        5
#define UP_IDX_TEMP      6

extern uchar com_send_data[];
extern uchar com_rec_data[];
extern uchar com_send_cnt;
extern uchar com_rec_cnt;
extern bit com_send_flag;
extern bit com_rec_flag;
extern uchar com_send_owertimes;
extern uchar com_rec_owertimes;

extern uchar xdata __f_take_water__;
extern uchar xdata __f_water_low__;
extern uchar xdata __f_uv__;
extern uchar xdata __cup_volume_s__;
extern uchar xdata __cup_volume_l__;
extern uint  xdata __n_display__;
extern bit s_volume_local;

uint MS_CRC16(uchar *puchmsg, uchar usdatalen);
void UP_FillFrame(uchar take_water, uchar setting_mode, uchar vol, uchar uv, uchar temp);
void UP_Send(void);
void UP_RecvDeal(void);

#endif
