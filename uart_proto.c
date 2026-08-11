#include "Config.h"
#include "uart_proto.h"

uchar com_send_data[15]={0};
uchar com_rec_data[15]={0};
uchar com_send_cnt=0;
uchar com_rec_cnt=0;
bit com_send_flag=0;
bit com_rec_flag=0;
uchar com_send_owertimes=0;
uchar com_rec_owertimes=0;

uchar xdata __f_take_water__   = 0;
uchar xdata __f_water_low__    = 0;
uchar xdata __f_uv__           = 1;
 uchar xdata __cup_volume_s__   = 18;
uchar xdata __cup_volume_l__   = 32;
uint  xdata __n_display__     = 0;

uint MS_CRC16(uchar *puchmsg, uchar usdatalen)
{
	uint ucrc=0xFFFF;
	uchar num;
	uchar x;

	for(num=0; num<usdatalen; num++)
	{
		ucrc=(*puchmsg++)^ucrc;
		for(x=0; x<8; x++)
		{
			if(ucrc&0x0001)
			{
				ucrc=ucrc>>1;
				ucrc=ucrc^0xA001;
			}
			else
			{
				ucrc=ucrc>>1;
			}
		}
	}
	return ucrc;
}

void UP_FillFrame(uchar take_water, uchar setting_mode, uchar vol, uchar uv, uchar temp)
{
	uint crc_tmp;

	com_send_data[0] = UP_HEADER_0;
	com_send_data[1] = UP_HEADER_1;
	com_send_data[UP_IDX_TAKE]    = take_water;
	com_send_data[UP_IDX_SETTING] = setting_mode;
	com_send_data[UP_IDX_VOL]     = vol - 11;
	com_send_data[UP_IDX_UV]      = uv;
  com_send_data[UP_IDX_TEMP]    = temp;

	crc_tmp = MS_CRC16(com_send_data, 7);
	com_send_data[7] = (uchar)(crc_tmp >> 8);
	com_send_data[8] = (uchar)(crc_tmp);
	com_send_flag = 1;
	UP_Send();
}

void UP_Send(void)
{
	if(com_send_flag == 1)
	{
		UART1_STATE = 0x0F;
		UART1_BUF = com_send_data[0];
		com_send_cnt = 0;
		com_send_flag = 0;
	}
}

void UP_RecvDeal(void)
{
	uchar status;
	status = com_rec_data[2];

	if(!s_volume_local)
	{
		if(com_rec_data[3] == 0x01)
		{
			__cup_volume_s__ = com_rec_data[4] / 10;
		}
	}
		__n_display__    = ((uint)com_rec_data[5]) * 10;
	__f_water_low__  = (~com_rec_data[6]) & 0x01;

	if(status == 0x01)
	{
		__f_take_water__ = 1;
	}
	else if(status == 0x02 )
	{
		__f_take_water__ = 0;
	}
}
