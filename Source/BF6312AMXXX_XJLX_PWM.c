#include "Config.h"

#if (PWM0_EN == 1)
	#pragma message "编译，void PWM0_Init(void)函数"
	//-----------------------------------------------------------------//
	//函数名：PWM0_Init(void)
	//功  能：初始化PWM0
	//参  数：无
	//返回值：无
  //-----------------------------------------------------------------//
	void PWM0_Init(void)
	{ 
		EA = 0;		
		#if PWM0_IO_SEL
		
			#if (PWM0_CH_EN & 0x01)
				
				SET_PB0_IO_OUT;
			#endif
			
			#if (PWM0_CH_EN & 0x02)
				SET_PC3_IO_OUT;
			#endif
			
			#if (PWM0_CH_EN & 0x04)
				SET_PC6_IO_OUT;
			#endif
			
			#if (PWM0_CH_EN & 0x08)
				SET_PC0_IO_OUT;
			#endif
		
		#else
			#if (PWM0_CH_EN & 0x01)
				
				SET_PB3_IO_OUT;
			#endif
			
			#if (PWM0_CH_EN & 0x02)
				SET_PB4_IO_OUT;
			#endif
			
			#if (PWM0_CH_EN & 0x04)
				SET_PB5_IO_OUT;
			#endif
			
			#if (PWM0_CH_EN & 0x08)
				SET_PB6_IO_OUT;
			#endif
		#endif
		
		PWM0_CLK_SEL(PWM0_CLOCK_SEL);          //PWM0计数时钟配置,0：24Mhz,1：12Mhz,2：6Mhz,3：2Mhz
		PWM0_CH_CTRL |= PWM0_CH_EN;            //bit[3:0]-PWM0D_CH3/PWM0C_CH2/PWM0B_CH1/PWM0A_CH0，对应的位为1时选择该通道，为0时不选择该通道
		PWM0_CH_CTRL |= (PWM0_POLO_SEL<<4);    //计数器溢出是输出低
		PWM0_IO_SET(PWM0_IO_SEL);              //0：设置PB0/1/2/3 口选择 PWM0_A/B/C/D 功能；1：设置PB5/PC0/PC3/PC5 口选择 PWM0_A1/B1/C1/D1 功能
		PWM_EN |= (PWM0_DUTY_MODE<<3);         //PWM0_DUTY_MODE：bit[2:0]-PWM0D_CH3/PWM0C_CH2/PWM0B_CH1，对应的位为1时选择CH0占空比，为0时选择自身通道占空比
		PWM_EN |= 0x01;                        //PWM0模块使能

		PWM0_CH0_CNT_L = 0x00;
		PWM0_CH0_CNT_H = 0x00;
		PWM0_CH1_CNT_L = 0x00;
		PWM0_CH1_CNT_H = 0x00;
		PWM0_CH2_CNT_L = 0x00;
		PWM0_CH2_CNT_H = 0x00;
		PWM0_CH3_CNT_L = 0x00;
		PWM0_CH3_CNT_H = 0x00;
		PWM0_MOD_L = 0x00;
		PWM0_MOD_H = 0x00;
		
		EA = 1;
	}
	
	//-----------------------------------------------------------------//
	//函数名：void PWM0A_Set(ulong pwm0a_fre, ulong pwm0a_rank)
	//功  能：设置PWM0A
	//参  数：pwm0a_fre频率。周期 =（PWM0_MOD+1）
	//参  数：pwm0a_rank占空比,pwm0a_cnt =(pwm0_clk*1000000)/(pwm0a_fre*1.0),pwm0a_rank 应<= pwm0a_cnt();
	//[pwm0a_fre,pwm0a_rank]-[4000,6000]--4KHz 100%duty,[pwm0a_fre,pwm0a_rank]-[2000,12000]--4KHz 100%duty
	//返回值：无
	//-----------------------------------------------------------------//
	#if (PWM0_CH_EN & 0x01)
	void PWM0A_Set(ulong pwm0a_fre, ulong pwm0a_rank)
	{ 
			uint pwm0a_cnt = 0;
		
			pwm0a_cnt = (pwm0_clk*1000000)/(pwm0a_fre*1.0)-1;
			if(pwm0a_rank <= pwm0a_cnt)
			{
					PWM0_CH0_CNT_L = (uchar)pwm0a_rank;
					PWM0_CH0_CNT_H = (uchar)(pwm0a_rank>>8);
			}
			else
			{
					PWM0_CH0_CNT_L = 0xFF;
					PWM0_CH0_CNT_H = 0xFF;
			}
			PWM0_MOD_L = (uchar)pwm0a_cnt;
			PWM0_MOD_H = (uchar)(pwm0a_cnt>>8);
			
			
	} 
	#endif
	//-----------------------------------------------------------------//
	//函数名：void PWM0B_Set(ulong pwm0b_fre, ulong pwm0b_rank)
	//功  能：设置PWM0B
	//参  数：pwm0b_fre频率，周期 =（PWM0_MOD+1）
	//参  数：pwm0b_rank占空比,pwm0b_cnt =(pwm0_clk*1000000)/(pwm0b_fre*1.0),pwm0b_rank 应<= pwm0b_cnt();
	//[pwm0b_fre,pwm0b_rank]-[4000,6000]--4KHz 100%duty,[pwm0b_fre,pwm0b_rank]-[2000,12000]--4KHz 100%duty
	//返回值：无
	//-----------------------------------------------------------------//
	#if (PWM0_CH_EN & 0x02)
	void PWM0B_Set(ulong pwm0b_fre, ulong pwm0b_rank)
	{ 
			uint pwm0b_cnt = 0;
		
			pwm0b_cnt = (pwm0_clk*1000000)/(pwm0b_fre*1.0)-1;
			if(pwm0b_rank <= pwm0b_cnt)
			{
					PWM0_CH1_CNT_L = (uchar)pwm0b_rank;
					PWM0_CH1_CNT_H = (uchar)(pwm0b_rank>>8);
			}
			else
			{
					PWM0_CH1_CNT_L = 0xFF;
					PWM0_CH1_CNT_H = 0xFF;
			}
			PWM0_MOD_L = (uchar)pwm0b_cnt;
			PWM0_MOD_H = (uchar)(pwm0b_cnt>>8);
			
	} 
	#endif
	
	//-----------------------------------------------------------------//
	//函数名：void PWM0C_Set(ulong pwm0c_fre, ulong pwm0c_rank)
	//功  能：设置PWM0C
	//参  数：pwm0c_fre频率，周期 =（PWM0_MOD+1）
	//参  数：pwm0c_rank占空比,pwm0c_cnt =(pwm0_clk*1000000)/(pwm0c_fre*1.0),pwm0c_rank 应<= pwm0c_cnt();
	//[pwm0c_fre,pwm0c_rank]-[4000,6000]--4KHz 100%duty,[pwm0c_fre,pwm0c_rank]-[2000,12000]--4KHz 100%duty
	//返回值：无
	//-----------------------------------------------------------------//
	#if (PWM0_CH_EN & 0x04)
	void PWM0C_Set(ulong pwm0c_fre, ulong pwm0c_rank)
	{ 
			uint pwm0c_cnt = 0;

			pwm0c_cnt = (pwm0_clk*1000000)/(pwm0c_fre*1.0)-1;
			if(pwm0c_rank <= pwm0c_cnt)
			{
					PWM0_CH2_CNT_L = (uchar)pwm0c_rank;
					PWM0_CH2_CNT_H = (uchar)(pwm0c_rank>>8);
			}
			else
			{
					PWM0_CH2_CNT_L = 0xFF;
					PWM0_CH2_CNT_H = 0xFF;
			}
			PWM0_MOD_L = (uchar)pwm0c_cnt;
			PWM0_MOD_H = (uchar)(pwm0c_cnt>>8);
	} 
	#endif
	
	//-----------------------------------------------------------------//
	//函数名：void PWM0D_Set(ulong pwm0d_fre, ulong pwm0d_rank)
	//功  能：设置PWM0D
	//参  数：pwm0d_fre频率，周期 =（PWM0_MOD+1）
	//参  数：pwm0d_rank占空比,pwm0d_cnt =(pwm0_clk*1000000)/(pwm0d_fre*1.0),pwm0d_rank 应<= pwm0d_cnt();
	//[pwm0d_fre,pwm0d_rank]-[4000,6000]--4KHz 100%duty,[pwm0d_fre,pwm0d_rank]-[2000,12000]--4KHz 100%duty
	//返回值：无
	//-----------------------------------------------------------------//
	#if (PWM0_CH_EN & 0x08)
	void PWM0D_Set(ulong pwm0d_fre, ulong pwm0d_rank)
	{ 
			uint pwm0d_cnt = 0;
	
			pwm0d_cnt = (pwm0_clk*1000000)/(pwm0d_fre*1.0)-1;
			if(pwm0d_rank <= pwm0d_cnt)
			{
					PWM0_CH3_CNT_L = (uchar)pwm0d_rank;
					PWM0_CH3_CNT_H = (uchar)(pwm0d_rank>>8);
			}
			else
			{
					PWM0_CH3_CNT_L = 0xFF;
					PWM0_CH3_CNT_H = 0xFF;
			}
			PWM0_MOD_L = (uchar)pwm0d_cnt;
			PWM0_MOD_H = (uchar)(pwm0d_cnt>>8);
		
	} 
	#endif
#endif
	
#if (PWM1_EN == 1)
	#pragma message "编译，void PWM1_Init(void)函数"
	
	//函数名：PWM1_Init(void)
	//功  能：初始化PWM1
	//参  数：无
	//返回值：无

	void PWM1_Init(void)
	{ 
		EA = 0;
		#if PWM1_IO_SEL
			SET_PC1_IO_OUT;
		#else 
			SET_PD3_IO_OUT;
		#endif	
		PWM1_CLK_SEL(PWM1_CLOCK_SEL);    //PWM1计数时钟配置,0：24Mhz,1：12Mhz,2：6Mhz,3：2Mhz
		PWM1_IO_SET(PWM1_IO_SEL);        //0：设置PD0 口选择 PWM1_A 功能；1：设置 PC6 口选择 PWM1_A1 功能
		PWM_EN |= 0x02;                  //通道使能
		PWM1_L_L = 0x00;
		PWM1_L_H = 0x00;
		PWM1_H_L = 0x00;
		PWM1_H_H = 0x00;
		
		EA = 1;	
	}
	
	
	#pragma message "编译 void PWM1_Set(bit pwm1_switch,ulong pwm1_fre,ulong pwm1_duty)函数"
	//-----------------------------------------------------------------//
	//函数名：void PWM1_Set(bit pwm1_switch,ulong pwm1_fre,ulong pwm1_duty);
	//功  能：PWM1配置
	//输出周期：TPWM1/2_data = (PWM1/2_H + PWM1/2_L)* T_CLK_24MHz(us)；
	//输出占空比：DPWM1/2_data = PWM1/2_H/(PWM1/2_L + PWM1/2_H)；
	//参  数：bit pwm1_switch:PWM1功能模块开关控制，0为关，1为开；ulong pwm1_fre频率(Hz);ulong pwm1_duty:PWM高电平级数 (0 <= pwm1_duty <= pwm1_h_l);
	//返回值：无
	//[pwm1_fre,pwm1_duty]-[4000-6000]-[4K,100%];[pwm1_fre,pwm1_duty]-[2000-12000]-[2K,100%];
	//-----------------------------------------------------------------//
	void PWM1_Set(bit pwm1_switch,ulong pwm1_fre,ulong pwm1_duty)
	{	
		uint xdata pwm1_h = 0X00;
		uint xdata pwm1_l = 0X00;	
		ulong xdata pwm1_h_l = ((pwm1_clk*1000000*1.0) / (pwm1_fre*1.0));
		if(pwm1_switch == 1)
		{
			PWM_EN |= 0x02;//通道使能
			if(pwm1_duty <= pwm1_h_l)
			{
				pwm1_h = pwm1_duty;
				pwm1_l = pwm1_h_l - (ulong)pwm1_h;
			}
			else
			{
				pwm1_h = (uint)pwm1_h_l;
				pwm1_l = 0;
			}
			PWM1_L_L = (uchar)(pwm1_l);
			PWM1_L_H = (uchar)(pwm1_l >> 8);
			PWM1_H_L = (uchar)(pwm1_h);
			PWM1_H_H = (uchar)(pwm1_h >> 8);
		}
		else
		{
				PWM1_L_L = 0x00;
				PWM1_L_H = 0x00;
				PWM1_H_L = 0x00;
				PWM1_H_H = 0x00;
				PWM_EN &= ~0x02;
				
				#if PWM1_IO_SEL
					SET_PC1_IO_OUT;
				#else 
					SET_PD3_IO_OUT;
				#endif	
		}	
	}  
	#endif
	
	#if (PWM2_EN == 1)
	#pragma message "编译，void PWM2_Init(void)函数"
	
	//函数名：PWM2_Init(void)
	//功  能：初始化PWM2
	//参  数：无
	//返回值：无

	void PWM2_Init(void)
	{ 
		EA = 0;
		
		#if PWM2_IO_SEL
			SET_PC2_IO_OUT;
		#else 
			SET_PD4_IO_OUT;
		#endif	
		PWM2_CLK_SEL(PWM2_CLOCK_SEL);    //PWM2计数时钟配置,0：24Mhz,1：12Mhz,2：6Mhz,3：2Mhz
		PWM2_IO_SET(PWM2_IO_SEL);        //0：PD1 口选择 PWM2_A 功能；1：PC7 口选择 PWM2_A1 功能
		PWM_EN |= 0x04;                  //通道使能
		PWM2_L_L = 0x00;
		PWM2_L_H = 0x00;
		PWM2_H_L = 0x00;
		PWM2_H_H = 0x00;
		
		EA = 1;
	}
	
	#pragma message "编译 void PWM2_Set(bit pwm2_switch,ulong pwm2_fre,ulong pwm2_duty)函数"
	//-----------------------------------------------------------------//
	//函数名：void PWM2_Set(bit pwm2_switch,ulong pwm2_fre,ulong pwm2_duty)
	//功  能：PWM2配置
	//输出周期：TPWM1/2_data = (PWM1/2_H + PWM1/2_L)* T_CLK_24MHz(us)；
	//输出占空比：DPWM1/2_data = PWM1/2_H/(PWM1/2_L + PWM1/2_H)；
	//参  数：bit pwm2_switch:PWM2功能模块开关控制，0为关，1为开；ulong pwm2_fre频率(Hz);ulong pwm2_duty:PWM高电平级数 (0 <= pwm2_duty <= pwm2_h_l);
	//返回值：无
	//[pwm1_fre,pwm1_duty]-[4000-6000]-[4K,100%];[pwm1_fre,pwm1_duty]-[2000-12000]-[2K,100%];
	//-----------------------------------------------------------------//
	void PWM2_Set(bit pwm2_switch,ulong pwm2_fre,ulong pwm2_duty)
	{	
		uint xdata pwm2_h = 0X00;
		uint xdata pwm2_l = 0X00;	
		ulong xdata pwm2_h_l = ((pwm2_clk*1000000*1.0) / (pwm2_fre*1.0));
		if(pwm2_switch == 1)
		{
			PWM_EN |= 0x04; //通道使能
			if(pwm2_duty <= pwm2_h_l)
			{
				pwm2_h = pwm2_duty;
				pwm2_l = pwm2_h_l - (ulong)pwm2_h;
			}
			else
			{
				pwm2_h = (uint)pwm2_h_l;
				pwm2_l = 0;
			}
			PWM2_L_L = (uchar)(pwm2_l);
			PWM2_L_H = (uchar)(pwm2_l >> 8);
			PWM2_H_L = (uchar)(pwm2_h);
			PWM2_H_H = (uchar)(pwm2_h >> 8);
		}
		else
		{
				PWM2_L_L = 0x00;
				PWM2_L_H = 0x00;
				PWM2_H_L = 0x00;
				PWM2_H_H = 0x00;
				PWM_EN &= ~0x04;
			
				#if PWM2_IO_SEL
					SET_PC2_IO_IN;
				#else 
					SET_PD4_IO_IN;
				#endif
		}	
	}  
	#endif
	