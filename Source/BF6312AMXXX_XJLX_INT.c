#include "Config.h"
#include "hardware_drv.h"


#if (ExtInt0_EN|ExtInt1_EN|ExtInt2_EN)
	//-----------------------------------------------------------------//
	//函数名称： void INT_Delay_us(unsigned int us)
	//函数功能： 延时函数
	//输入参数： uint us：1--2.38us@12MHz;10-11.8us@12MHz;100-106us@12MHz;1000-1.045ms*2
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void INT_Delay_Us(unsigned int us)
	{
		for (; us > 0; us--)
		{	
			WDT_CTRL = 0x07;
		}		
	}
#endif


//----------------------------------------------------------------//
//函数名称： void ExtInt0_Init(uchar TriggerMode)
//函数功能： 外部中断0初始化
//输入参数：
//外部中断0触发方式选择，uchar TriggerMode
//			 TriggerMode = 0，触发方式为下降沿触发
//			 TriggerMode = 1，触发方式为上升沿触发
//			 TriggerMode = 2，触发方式为双边沿触发
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------// 
#if ExtInt0_EN
#pragma message "编译，void ExtInt0_Init(uchar TriggerMode)函数"
void ExtInt0_Init(uchar TriggerMode)
{
	EA = 0;                   //关总中断；

	EXT_FIL_SET(1);           //INT0滤波使能
	EXT_FIL_CLK_SEL(1);       //INT0滤波时钟选择
	INT0_FUN_SET(1);          //0选择为IO口功能，1选择为INT中断功能
	INT_Delay_Us(300); 
	INT0_IP_SET;              //设置IN0中断优级为高
	INT0_INT_FLAG_CLR;        //清除INT0中断标志，根据实际应运设置优先级

	switch(TriggerMode)
	{
		case 0:	
			EXT_INT_CON |= 0x01;   //设置为下降沿触发 
		break;
		case 1:						
			EXT_INT_CON &= ~0x01;	
			EXT_INT_CON |= 0x02;   //设置为上升沿触发
		break;	 
		case 2:						
			EXT_INT_CON |= 0x03;   //设置为双边沿触发
		break;
						
		default:
			EXT_INT_CON |= 0x01;   //设置为下降沿触发
		break;	
	}
	INT0_IE_SET;    //使能外部INT0中断 
	EA = 1;         //开总中断	
}

//-----------------------------------------------------------------//
//函数名称： void Ext0_ISR() interrupt 0
//函数功能： 外部中断0中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------// 
void Ext0_ISR() interrupt 0 
{
	INT0_INT_FLAG_CLR;//清除INT0中断标志
} 
#endif

//-----------------------------------------------------------------//
//函数名称： void ExtInt1_Init(uchar TriggerMode)
//函数功能： 外部中断1初始化
//输入参数： 
//外部中断1触发方式选择，uchar TriggerMode
//			 TriggerMode = 0，触发方式为下降沿触发
//			 TriggerMode = 1，触发方式为上升沿触发
//			 TriggerMode = 2，触发方式为双边沿触发
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------// 
#if ExtInt1_EN
#pragma message "编译，void ExtInt1_Init(uchar TriggerMode)函数"
void ExtInt1_Init(uchar TriggerMode)
{
	EA = 0;                //关总中断；
	
	EXT_FIL_SET(1);        //INT1滤波使能
	EXT_FIL_CLK_SEL(1);    //INT1滤波时钟选择
	INT1_FUN_SET(1);       //0选择为IO口功能，1选择为INT中断功能
	INT_Delay_Us(300); 
	INT1_INT_FLAG_CLR;     //清除INT1中断标志
	INT1_IP_SET;           //设置INT1中断优级为高，根据实际应运设置优先级

	switch(TriggerMode)
	{
		case 0:	
								
			EXT_INT_CON |= 0x04;    //设置为下降沿触发 
			
		break;

		case 1:						
			EXT_INT_CON &= ~0x04;	
			EXT_INT_CON |= 0x08;  	//设置为上升沿触发
		break;
							 
		case 2:						
			EXT_INT_CON |= 0x0C;    //设置为双边沿触发
		
		break;
							

		default:
			EXT_INT_CON |= 0x04;    //设置为下降沿触发
		break;	
	}
	INT1_IE_SET;    //使能外部INT1中断 
	EA = 1;         //开总中断	
}

//-----------------------------------------------------------------//
//函数名称： void Ext1_ISR() interrupt 2
//函数功能： 外部中断1中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------// 
void Ext1_ISR() interrupt 2 
{
	INT1_INT_FLAG_CLR;//清除INT1中断标志
}
#endif


//-----------------------------------------------------------------//
//函数名称： void ExtInt2_Init(uchar TriggerMode)
//函数功能： 外部中断2初始化
//输入参数： 
//外部中断1触发方式选择，uchar TriggerMode
//			 TriggerMode = 0，触发方式为下降沿触发
//			 TriggerMode = 1，触发方式为上升沿触发
//			 TriggerMode = 2，触发方式为双边沿触发
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------// 
#if ExtInt2_EN
#pragma message "编译，void ExtInt2_Init(uchar TriggerMode)函数"
void ExtInt2_Init(uchar TriggerMode)
{
	EA = 0;                //关总中断；
	
	EXT_FIL_SET(1);        //INT2滤波使能
	EXT_FIL_CLK_SEL(1);    //INT2滤波时钟选择
	INT2_FUN_SET(1);       //0选择为IO口功能，1选择为INT中断功能
	INT_Delay_Us(300); 
	INT2_INT_FLAG_CLR;     //清除INT2中断标志
	INT2_IP_SET;           //设置INT2中断优级为高，根据实际应运设置优先级

	switch(TriggerMode)
	{
		case 0:	
								
			EXT_INT_CON |= 0x10;    //设置为下降沿触发 
			
		break;

		case 1:						
			EXT_INT_CON &= ~0x10;	
			EXT_INT_CON |= 0x20;    //设置为上升沿触发
		break;
							 
		case 2:						
			EXT_INT_CON |= 0x30;    //设置为双边沿触发
		
		break;
							

		default:
			EXT_INT_CON |= 0x10;	//设置为下降沿触发
		break;	
	}
	INT2_IE_SET;    //使能外部INT2中断 
	EA = 1;         //开总中断	
}

//-----------------------------------------------------------------//
//函数名称： void Ext2_ISR() interrupt 9
//函数功能： 外部中断2中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------// 
void Ext2_ISR() interrupt 9 
{
	INT2_INT_FLAG_CLR;//清除INT2中断标志	
}
#endif

//-----------------------------------------------------------------//
//函数名称： void ExtInt3_Init(uchar TriggerMode,ulong Int3_X_Sel)
//函数功能： 外部中断3初始化
//输入参数： 
//外部中断1触发方式选择，uchar TriggerMode
//			 TriggerMode = 0，触发方式为下降沿触发
//			 TriggerMode = 1，触发方式为上升沿触发
//输出参数： 无
//返 回 值： 无
//注：开启多个INT3_X中断时，同一时刻只能响应一个中断，需要释放后才响应下一个INT3_X
//-----------------------------------------------------------------// 
#if ExtInt3_EN
#pragma message "编译，void ExtInt3_Init(uchar TriggerMode,ulong Int3_X_Sel)函数"
void ExtInt3_Init(uchar TriggerMode,ulong Int3_X_Sel)
{
	EA = 0;                //关总中断；
	REG_ADDR=0x25;
	REG_DATA = (uchar)(Int3_X_Sel>>16);
	
	TRISD |= ((uchar)((Int3_X_Sel>>16)<<4))&(0xF1);
	if(Int3_X_Sel&0x00100000)
	{
		TRISD|=0x01;
	}
	if(Int3_X_Sel&0x00200000)
	{
		TRISA|=0x02;
	}
	if(Int3_X_Sel&0x00400000)
	{
		TRISA|=0X01;
	}

	REG_ADDR=0x26;
	REG_DATA  = (uchar)(Int3_X_Sel>>8);
	TRISC |= (uchar)((Int3_X_Sel>>8)<<3);
	if(Int3_X_Sel&0x00002000)
	{
		TRISC |= 0x01;
	}
	if(Int3_X_Sel&0x00004000)
	{
		TRISC |= 0x02;
	}
	if(Int3_X_Sel&0x00008000)
	{
		TRISC |= 0x04;
	}
	
	REG_ADDR=0x27;
	REG_DATA = (uchar)(Int3_X_Sel);
	TRISB |= (uchar)(Int3_X_Sel<<3);
	if(Int3_X_Sel&0x00000020)
	{
		TRISB |= 0x01;
	}
	if(Int3_X_Sel&0x00000040)
	{
		TRISB |= 0x02;
	}
	if(Int3_X_Sel&0x00000080)
	{
		TRISB |= 0x04;
	}
	
	INT3_INT_FLAG_CLR;    //清除INT3中断标志
	INT3_IP_SET;          //设置INT3中断优级为高，根据实际应运设置优先级
	switch(TriggerMode)
	{
		case 0:									
			EXT_INT_CON &= ~0x40;    //设置为下降沿触发 			
		break;

		case 1:						
			EXT_INT_CON |= 0x40;     //设置为上升沿触发
		break;
							 
		default:
			EXT_INT_CON &= ~0x40;    //设置为下降沿触发 
		break;	
	}
	INT3_IE_SET;    //使能外部INT3中断 
	EA = 1;         //开总中断	
}
//-----------------------------------------------------------------//
//函数名称： void Ext3_ISR() interrupt 18
//函数功能： 外部中断3中断子函数，同一时刻只能响应一个外部中断输入信号，INT3_X开启多个引脚检测时，电平状态需要释放才后才能响应。
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------// 
void Ext3_ISR() interrupt 18 
{
	INT3_INT_FLAG_CLR;//清除INT2中断标志
	Flowmeter_PulseISR();
	
//	if((DATAB&0x01))//PB0引脚为高电平时，读IO电平状态
//	{
//				
//	}
//	else//PB0引脚为低电平时，读IO电平状态
//	{
//			
//	}
}
#endif
