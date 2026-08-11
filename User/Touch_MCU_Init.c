#include "Config.h"

//-----------------------------------------------------------------//
//函数名称： void CFG_Check(void)
//函数功能： 配置参数比较判断(应用GC102B芯片)
//入口参数： 无
//出口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
uchar xdata CFG_Rb = 80;
void CFG_Check(void)
{   
	unsigned char i = 0;
	unsigned int   code add_cfg[9] =     {0x407F,0x407D,0x407B,0x4079,0x4077,0x4075,0x4073,0x4071,0x406F};
	unsigned char  code add_cfg_Bit[9] = {0x00,	 0x1F,	0x3F,  0xFF,  0xFF,	 0xFF,	0x3F,  0xFF,  0x7F};
	uint rom_offset = 0;
	EA = 0;//关闭中断
	REG_ADDR = 0x23;
	rom_offset = ((uint)REG_DATA)<<8;
	REG_ADDR = 0x22;
	rom_offset |= REG_DATA;
	for(i = 1; i < 9;i++)
	{
		REG_ADDR = i+1;
	
		if((CBYTE[add_cfg[i]-rom_offset]&add_cfg_Bit[i]) != (REG_DATA&add_cfg_Bit[i]))
		{
			SOFT_RST = 0x55;
		}
	}
	
	if((CBYTE[0x404D-rom_offset] >= 56)&&(CBYTE[0x404D-rom_offset] <= 105))
	{
		CFG_Rb=CBYTE[0x404D-rom_offset];
	}

 	P2_XH = 0;//使用MOVX 访问PDATA时，P2口为0
	EA = 1;//打开中断	
}

//-----------------------------------------------------------------//
//函数名称： void Delay_Us(uint us)
//函数功能： 延时为us
//入口参数： us
//出口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
//void Delay_Us(uint us)//1--2.38us@12MHz;10-11.8us@12MHz;100-106us@12MHz;1000-1.045ms
//{
//	for (; us > 0; us--)
//	{
//		WDT_CTRL = 0x07;
//	}
//}
 

//-----------------------------------------------------------------//
//函数名称： void Bor_Init(void)
//函数功能： 欠压复位初始化
//入口参数： 无 
//出口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Bor_Init(void) 
{
	EA = 0;

	V_BOR_SET(2);//设置欠压复位点:(0/1-关闭)-(2-2.8V)-(3-3.3V)-(4-3.7V)-(5/6/7-4.2V)
	BOR_DELAY_SET(1);//0延时1，1延时2;(延时越长复位越可靠)

	BOR_ON;//打开欠压复位
	EA = 1;
}

//-----------------------------------------------------------------//
//函数名称： void Set_Sys_Clk(void)
//函数功能： 系统时钟配置
//入口参数： 无 
//出口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Set_Sys_Clk(void) 
{
	SYS_CLK_SET(SYSCLK_SEL);//系统时钟选择0-12MHz,1-6MHZ,2-4MHZ,3-1MHz
}


//-----------------------------------------------------------------//
//函数名称： void Pow_Delay(uint t)
//函数功能： 上电延时程序，实际应用可以选择使用。
//入口参数： t
//出口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
//void Pow_Up_Delay(uint ms)//1--1ms@12MHz;10-10.05ms@12MHz;100-100ms*2@12MHz;1000-1000ms
//{  
//	uint a = 954,b = ms;

//	for (b = ms; b > 0; b--)
//	{
//		for (a = 954; a > 0; a--)
//		{
//			WDT_CTRL = 0x07;
//		} 
//	}
//}


//-----------------------------------------------------------------//
//函数名称： void Delay_Ms(uint t)
//函数功能： ms延时程序
//入口参数： t
//出口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
//void Delay_Ms(uint ms)//1--1ms@12MHz;10-10.05ms@12MHz;100-100ms@12MHz;1000-1000ms
//{
//	uint a = 954,b = ms;
//	for (b = ms; b > 0; b--)
//	{
//		for (a = 954; a > 0; a--)
//		{
//			WDT_CTRL = 0x07;
//		}
//	}
//}
//

//-----------------------------------------------------------------//
//函数名称： void WDT_Init(void)
//函数功能： 看门狗初始化
//入口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void WDT_Init(void)
{
	EA = 0;//关总中断，
	WDT_IP_CLR;//设置WDT中断级为低，实际应用中可配置优先级
	WDT_INT_FLAG_CLR;//清看门狗中断标志
	WDT_ON_OFF(0);//写0x55时关闭看门狗
	WDT_CTRL = 7;//设置WDT溢出时间(0~7--18ms~2.304S)7--2.304S
	WDT_IE_SET;	//开WDT中断使能
	EA = 1;//打开中断	
}


//-----------------------------------------------------------------//
//函数名称： void Init_IO(void)
//函数功能： IO口初始化,没用到的悬空或接地的IO口，配置为IO且为低
//入口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
//void Init_IO(void)
//{
//	#if (TRACEMODE == FALSE)
//		//IO口配置
//		//推:SET_PB0_IO_OUT;
//		//高:SET_PB0_H;

//	#endif

//	#if (TRACEMODE == TRUE)
////		SET_PB3_IO_OUT;
////		SET_PB3_H;
//	#endif
//}

//-----------------------------------------------------------------//
//函数名称： void Default_Set_IO(void)
//函数功能： 默认IO口配置
//入口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Default_Set_IO(void)
{   
	SNS_IO_SEL1 = 0x00;//bit0~bit7-0配置为IO口，1配置为SNS脚
	SNS_IO_SEL2 = 0x00;//bit0~bit7-0配置为IO口，1配置为SNS脚
	SNS_IO_SEL3 = 0x00;//bit0~bit7-0配置为IO口，1配置为SNS脚
	SNS_IO_SEL4 = 0x00;//bit0~bit1-0配置为IO口，1配置为SNS脚

	PU_PA = 0x00;      //0：端口为上拉使能，1：端口为上拉使能，
	PU_PB = 0x00;      //0：端口为上拉使能，1：端口为上拉使能，
	PU_PC = 0x00;      //0：端口为上拉使能，1：端口为上拉使能，
	PU_PD = 0x00;      //0：端口为上拉使能，1：端口为上拉使能，

	PD_PB = 0x00;      //0：端口为下拉使能，1：端口为下拉使能，

	DATAA = 0x00;
	TRISA = 0x00;

	DATAB = 0x00;
	TRISB = 0x00;

	DATAC = 0x00;
	TRISC = 0x00;

	DATAD = 0x00;      //0：端口为输出低，1：端口为输出高，
	TRISD = 0x00;      //0：端口为输出，1：端口为输入；
}


//-----------------------------------------------------------------//
//函数名称： void Function_Init(void)
//函数功能： 触摸模块初始化
//入口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Function_Init(void)
{
	#if (TRACEMODE == TRUE)
			BF6312AMXXX_XJLX_Trace_Mode_Init(0);//调试模式初始化
	#endif

	#ifdef Timer0_EN
		#if Timer0_EN
			Timer0_Init();//定时器0初始化
		#endif
	#endif

	#ifdef Timer1_EN
		#if Timer1_EN
			Timer1_Init();//定时器1初始化
		#endif
	#endif

	#ifdef Timer2_EN
		#if Timer2_EN
			Timer2_Init();//定时器2初始化
		#endif
	#endif

	#ifdef IDLE_MODE
		#if IDLE_MODE
			Idle_Wake_Up_Init(5000,3);//Idle初始化
		#endif 
	#endif

	#ifdef UART0_EN
		#if(UART0_EN == 1)
			UART0_Init();//UART0初始化
		#endif
	#endif

	#ifdef UART1_EN
		#if(UART1_EN == 1)
			UART1_Init();//UART1初始化
		#endif
	#endif

	#ifdef PWM0_EN
		#if (PWM0_EN == 1)
			PWM0_Init();
			#if (PWM0_CH_EN & 0x01)
				PWM0A_Set(4000,0);
			#endif

			#if (PWM0_CH_EN & 0x02)
				PWM0B_Set(4000,0);
			#endif

			#if (PWM0_CH_EN & 0x04)
				PWM0C_Set(4000,3000);
			#endif

			#if (PWM0_CH_EN & 0x08)
				PWM0D_Set(4000,3000);
			#endif
		#endif
	#endif

	#ifdef PWM1_EN
		#if (PWM1_EN == 1)
			PWM1_Init();
			PWM1_Set(1,4000,1500);
		#endif
	#endif

	#ifdef PWM2_EN
		#if (PWM2_EN == 1)
			PWM2_Init();
			PWM2_Set(1,4000,1500);
		#endif
	#endif

	#ifdef ExtInt0_EN
		#if ExtInt0_EN
			ExtInt0_Init(0);
		#endif
	#endif

	#ifdef ExtInt1_EN
		#if ExtInt1_EN
			ExtInt1_Init(0);
		#endif
	#endif

	#ifdef ExtInt2_EN
		#if ExtInt2_EN
			ExtInt2_Init(0);
		#endif
	#endif

	#ifdef ExtInt3_EN
		#if ExtInt3_EN
			ExtInt3_Init(0,ExtInt3_SEL);
		#endif
	#endif

	#ifdef VolDet_EN
		#if ((VolDet_EN == 1))
			LVDT_Init();
		#endif
	#endif

	#ifdef EEPROM_EN
		#if ((EEPROM_EN == 1))
			Eeprom_Init();
		#endif
	#endif

	#ifdef ADC_IS_OPEN
		#if ADC_IS_OPEN
			ADC_Init();
		#endif
	#endif

	#if (TRACEMODE == FALSE)
		#ifdef IICS_EN
			#if IICS_EN
				IIC_Slave_Init(0xC0,0);
			#endif
		#endif
	#endif

	#ifdef LED_EN
		#if LED_EN
			LED_SER_Init();
		#endif
	#endif

	#ifdef SNS_NUM
		#if SNS_NUM
			//CTK初始化	
			CTK_Init();
		#endif
	#endif

	FLASH_LOCK_SET(0);//FLASH读写控制 0:FLASH可读写,1：FLASH只读
}

//-----------------------------------------------------------------//
//函数名称： void MCU_Init(void)
//函数描述:	 MUC初始化
//入口参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void MCU_Init(void)
{	 
	//欠压复位初始化
	Bor_Init();
	
	//看门狗初始化
	WDT_Init();

	//设置系统时钟
	Set_Sys_Clk();
	
	//配置参数比较判断
	CFG_Check();

	//IO口默认配置
	Default_Set_IO();
	
//	//IO口初始化
//	Init_IO();

	//功能模块初始化
	Function_Init(); 
}
