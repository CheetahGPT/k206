#include "Config.h"
#include "uart_proto.h"
#include "CTK_serv.h"
#include "display_serv.h"
#include "app.h"
#include "test.h"
#include "hardware_drv.h"
#include "testmodule.h"

bit t20ms_flag=0;
uchar t0_cnt=0;

void main(void)
{	
	MCU_Init();
	Hardware_Init();
	#if TESTMODULE_ENABLE
	TestModule_Init();
	#else
	App_Init();
	#endif
	//Test_Init();
	
	while(1)
	{	
	   WDT_CTRL = 7;
		Flowmeter_check();
	
		#if SNS_NUM	
			#ifdef VolDet_EN
				#if VolDet_EN
				if(low_power == 0)
				#endif
			#endif
			{
				BF6312AMXXX_XJLX_Set_Touch_Flag();	
			}
		#endif
		
		if(t20ms_flag)
		{
			t20ms_flag=0;

			CTK_Poll();
			
			#if TESTMODULE_ENABLE
			TestModule_20msTick();
			#else
			if(com_rec_owertimes>=150)
			{
				com_rec_cnt=0;
			}
			
			if(com_rec_flag==1)
			{
				com_rec_flag=0;
				UP_RecvDeal(); // deal \data after 9 bytes receive
				com_rec_cnt=0;
			}

			App_20msTick();
			#endif

			if(disdata_send_flag==1)
			{
				UART0_STATE = 0x0F;
				UART0_BUF = dis_data[0];
				disdata_send_cnt=0;
				disdata_send_delay=0;
				disdata_send_flag=0;
			}
			
		}
		if((disdata_send_flag==0)&&(disdata_send_delay==TM1652_DELAY_NUM))
		{
			UART0_STATE = 0x0F;
			UART0_BUF = dis_data[6];
			disdata_send_cnt=6;
			disdata_send_delay=99;
		}
		
	}
}
