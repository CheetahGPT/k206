#include "Config.h"
#include "uart_proto.h"
#include "CTK_serv.h"
#include "buzz_serv.h"
#include "display_serv.h"
#include "led_serv.h"
#include "test.h"

static uint test_cnt = 0;
static uint test_send_cnt = 0;

void Test_Init(void)
{
	Buzz_Init();
	Display_Init();
	LED_Init();
	CTK_UserInit();
	com_send_flag = 0;
	test_cnt = 0;
	test_send_cnt = 0;
}

void Test_Tick(void) //20ms
{
	test_cnt++;

#if (TEST_MODULE == 1)
	if(test_cnt >= 50)
	{
		test_cnt = 0;
		Buzz_Single();
	}

#elif (TEST_MODULE == 2)
	if(test_cnt < 100)
	{
		Display_Serv(350);
	}
	else if(test_cnt < 200)
	{
		dis_data[DIS_IDX_G1] = 0x00;
		dis_data[DIS_IDX_G2] = 0x00;
		dis_data[DIS_IDX_G3] = 0x00;
	}
	else
	{
		test_cnt = 0;
	}

#elif (TEST_MODULE == 3)
	{
		uchar i;
		uint phase = test_cnt / 20;
		if(phase >= 10) test_cnt = 0;

		dis_data[DIS_IDX_G4] = (phase < 8) ? (1 << phase ):0x00;
		dis_data[DIS_IDX_G5] = (phase >= 8) ? (1 << ((phase - 8) * 4)) : 0x00;
	}

#elif (TEST_MODULE == 4)
	
	{
		uchar led = 0;
		ulong kf = keys_flag;
			Display_Serv((uint)(keys_flag& 0xFF));
			if(kf & 0x01 << 6)  led |= 0x01; //65c sns22
			if(kf & 0x01 << 5)  led |= 0x02; //45c sns19
			if(kf & 0x01 << 4)  led |= 0x04; //85c sns18
			if(kf & 0x01 << 3)  led |= 0x08; //100c sns17
			if(kf & 0x01 << 2) led |= 0x10; //25c sns05
			if(kf & 0x01 << 1) led |= 0x20; //lock sns04
			if(kf & 0x01) led |= 0x40; //cupvol sns00
			if(kf & 0x01 << 7) led |= 0x80; //uv sns23
		
			dis_data[DIS_IDX_G4] = led;
		/*if(CTK_GetStatus(CTK_CH_LOCK) & __CTK_BIT_RELEASE)
		{
			Buzz_Single();
		}
		CTK_ClearAll();
			*/
	}

#elif (TEST_MODULE == 5)
	UP_RecvDeal();
	com_rec_cnt = 0;
		if(__f_take_water__) Display_G4_Set(DIS_G4_100C); else Display_G4_Clr(DIS_G4_100C);
	if(__f_water_low__) Display_G5_Set(DIS_G5_WATER_LOW); else Display_G5_Clr(DIS_G5_WATER_LOW);
	if(__f_uv__) Display_G5_Set(DIS_G5_UV); else Display_G5_Clr(DIS_G5_UV);
	Display_Serv((uint)__n_display__);

#elif (TEST_MODULE == 6)
	CTK_Poll();
	UP_RecvDeal();
	com_rec_cnt = 0;

	if(__f_water_low__)
	{
		Display_E2();
		LED_SetWaterLow(1);
	}
	else if(__f_take_water__)
	{
		Display_Serv(__n_display__);
	}

	if(__f_uv__) LED_SetUV(1); else LED_SetUV(0);

	if(CTK_GetStatus(CTK_CH_LOCK) & __CTK_BIT_RELEASE) Buzz_Single();
	if(CTK_GetStatus(CTK_CH_UV) & __CTK_BIT_RELEASE) Buzz_Single();
	CTK_ClearAll();

#elif (TEST_MODULE == 7)
	{
		uchar ch;
		uchar raw_ch = 0xFF;
		ulong kf = keys_flag;
		static xdata ulong kfmasks[8] = {K19, K18, K17, K6, K5, K4, K3, K22};
		uchar i;
		for(i = 0; i < 8; i++)
		{
			if(kf & kfmasks[i])
			{
				raw_ch = i; //real ch
				break;
			}
		}
		
		
		for(ch = 0; ch < CTK_NUM; ch++)
		{
			uint st = CTK_GetStatus(ch); //roll call all ch status
			if(st & __CTK_BIT_RELEASE)
			{
				test_send_cnt++;
				UP_FillFrame(ch, (raw_ch << 4) | st, 

					(uchar)CTK_GetMask(5), (uchar)CTK_GetMask(6), 0); //getmask no problem
				Display_Serv(ch * 100 + (uint)raw_ch);
				Buzz_Single();
				break;
			}
		}
		CTK_ClearAll();
	}

	

#endif

}
