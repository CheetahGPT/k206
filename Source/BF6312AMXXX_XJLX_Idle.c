#include "Config.h"


#if IDLE_MODE
	uint Idle_Cnt = 0;
	bit Idle_Flag = 0;
	uint Idle_Wait_Count = 0;
	uint xdata Idle_Time_Count = 0;
	uint xdata Idle_Time_Count1 = 0;
	uint xdata Step_In_Idle_Time = 0;
	uint xdata Idle_Wake_Up_Time = 0;
	
	unsigned int  xdata raw_data_parallel[1] =  {0};
	unsigned int  xdata base_line_parallel[1] = {0};	
	unsigned int xdata Cnt_Par[4] = 0;
	
	bit parallel_mode = 0;
	bit parallel_init_flag = 0;
	bit ctk_para_done = 0;
	
	unsigned int xdata pull_i_value_parallel=200 ;
	
	uchar para_init_flag=0;
	
#endif

#if IDLE_MODE

	#pragma message "编译，Idle功能相关函数"

	//-----------------------------------------------------------------//
	//函数名称： Idle_IORecovrey()
	//函数功能： 唤醒后，将使用的应用的IO口设置成需要的状态
	//输入参数： 无
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void Idle_IORecovrey()
	{
	//根据应用还原IO口状态
	}
	//-----------------------------------------------------------------//
	//函数名称： void Idle_Delay_Us(uint us)
	//函数功能： 延时为几us
	//输入参数： us
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void Idle_Delay_Us(uint us)//1--2.38us@12MHz;10-11.8us@12MHz;100-106us@12MHz;1000-1.045ms
	{
		for (; us > 0; us--)
		{	
			WDT_CTRL = 0x07;
		}		
	}

	//-----------------------------------------------------------------//
	//函数名称： Idle_IO_Init()
	//函数功能： Idle模式初始化IO,建议将未用到的IO口设置为输出为低
	//输入参数： 无
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void Idle_IO_Init()
	{
	//根据应用初始化IO	
//		SNS_IO_SEL1 = 0x00;//bit0~bit7-0：设置为IO口；1：设置为SNS；
//		SNS_IO_SEL2 = 0x00;//bit0~bit7-0：设置为IO口；1：设置为SNS；
//		SNS_IO_SEL3 = 0x00;//bit0~bit7-0：设置为IO口；1：设置为SNS；
//		SNS_IO_SEL4 = 0x00;//bit0~bit1-0：设置为IO口；1：设置为SNS；
//	
//	
//		PU_PA = 0x00;		//0：设置为上拉不使能；1：设置为上拉使能；
//		PU_PB = 0x00;		//0：设置为上拉不使能；1：设置为上拉使能；
//		PU_PC = 0x00;		//0：设置为上拉不使能；1：设置为上拉使能；
//		PU_PD = 0x00;		//0：设置为上拉不使能；1：设置为上拉使能；
//	
//		PD_PB = 0x00;		//0：设置为下拉不使能；1：设置为下拉使能；
//	
//		DATAA = 0x00;
//		DATAB = 0x00;
//		DATAC = 0x00;
//		DATAD = 0x00;	  //0：设置为输出低；1：设置为输出高；
//	
//		TRISA = 0x00;
//		TRISB = 0x00;
//		TRISC = 0x00;
//		TRISD = 0x00;	   //0：设置为输出；1：设置为输入；
	}

	//-----------------------------------------------------------------//
	//函数名称： void Idle_Wake_Up_Init(uint _Step_In_Idle_Time,uint _Idle_Wake_Up_Time)
	//函数功能： Idle模式初始化设置
	//输入参数： uint _Step_In_Idle_Time为连续无按键触摸_Step_In_Idle_Time毫秒后进入睡眠模式(建议>=5000),该值必须大于一轮keysFlagSN置位的时间
	//			 			uint _Idle_Wake_Up_Time,WDT唤醒时间0~7
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void Idle_Wake_Up_Init(uint _Step_In_Idle_Time,uint _Idle_Wake_Up_Time)
	{
		Idle_IO_Init();
		Step_In_Idle_Time = _Step_In_Idle_Time;//开启Time0，Timer0中断函数中使用。
		Idle_Wake_Up_Time = _Idle_Wake_Up_Time;
		pull_i_value_parallel = PUIV_PARA;
	}
	
	//-----------------------------------------------------------------//
	//函数名称： void Set_Para_SNS(void)
	//函数功能： 设置并联模式通道参数
	//输入参数： 无
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//	
	void Set_Para_SNS(void)
	{
			CTK_PAR_SET(1);//0为单通道模式，1为多通道并联模式
			
			CTK_EN_ANTI_Interference(CS_PARA_EN);
			CTK_RESO_SET(CTK_PARA_RESO); 
			CTK_RB_SET(CTK_PARA_RB);
			CTK_VTH_SET(CTK_PARA_REF);
			prs_init=CTK_PARA_PRS;
	}
	
	//-----------------------------------------------------------------//
	//函数名称： void Idle()
	//函数功能： 进入Idle模式函数，根据实际应用情况进行中断的开关及IO配置，
	//配置了手指触摸后进入睡眠的时间以及为触摸时扫描按键的时间
	//输入参数： 无
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void Idle()
	{
		
		long differ_para = 0;
		if(para_init_flag<2)
		{
			base_line_parallel[0] =raw_data_tem;
			para_init_flag++;
		}
		
		raw_data_parallel[0]=raw_data_tem;
		
		scan_pull=pull_i_value_parallel;
		Set_Para_SNS();
		if(Idle_Flag == 1)
		{		
			#if SNS_NUM
				CTK_IE_CLR;//关CTK中断
				differ_para = ((long)base_line_parallel[0] - (long)raw_data_parallel[0]);
			
				if(differ_para >= 0)
				{
					if(differ_para >= FTH_PARA)
					{
							Cnt_Par[0]++;
							if(Cnt_Par[0] >= 1)
							{
								Cnt_Par[0]= 0; 
							
								Idle_Flag = 0;
								parallel_mode = 0;										
							
								differ_para = 0;
								Idle_Time_Count1 = 0;
								Idle_Wait_Count = 0;
										
							}
							Cnt_Par[1] = 0;
							Cnt_Par[2] = 0;
							Cnt_Par[3] = 0;
							
					}
					else if(differ_para >= FTH_PARA/5)
					{
							Cnt_Par[1]++;
							if(Cnt_Par[1] >= PAR_PnoiseRenMaxCnt)
							{
									Cnt_Par[1]= 0; 
									base_line_parallel[0] -= 5;
							}
							Cnt_Par[0] = 0;
							Cnt_Par[2] = 0;
							Cnt_Par[3] = 0;
						
						
					}
					
					else if(differ_para >= 0)
					{
							Cnt_Par[2]++;
							if(Cnt_Par[2] >= PAR_PnoiseRenMaxCnt)
							{
									Cnt_Par[2]= 0; 
									base_line_parallel[0]--;
							}
							Cnt_Par[0] = 0;
							Cnt_Par[1] = 0;
							Cnt_Par[3] = 0;
							
					}
				}
				else
				{

						Cnt_Par[3]++;
						if(Cnt_Par[3] >= PAR_NnoiseRenMaxCnt)
						{
								Cnt_Par[3]= 0; 
								base_line_parallel[0] = raw_data_parallel[0];
						}
						Cnt_Par[0] = 0;
						Cnt_Par[1] = 0;
						Cnt_Par[2] = 0;
				}
				
				
				CTK_IE_SET;//开CTK中断
				
				
			#if (TRACEMODE == 0)	
				if(Idle_Flag == 1)
				{
					WDT_IE_SET;         //开WDT中断使能
					
					Idle_IO_Init();
					
					//关闭已打开的所有会产生中断的模块及其中断使能并清除相关中断标志位，仅保留用于唤醒的模块
					T0_STOP;                   //关闭 Timer0
					T0_IE_CLR;                 //关闭 Timer0 中断
					T0_INT_FLAG_CLR;           //清除 Timer0 中断标志

					CTK_STOP;
					CTK_PD_SET(1);             //0为CTK开，1为CTK关
					CTK_IE_CLR;                //关CTK中断
					CTK_INT_FLAG_CLR;          //清除CTK中断标志
					
					LVDT_OFF;                  //关闭LVDT检测模块
					LVDT_IE_CLR;               //关降压升压检中断
					LVDT_INT_DOWN_FLAG_CLR;    //清除电压下降中断标志位	
					LVDT_INT_UP_FLAG_CLR;      //清除电压上升中断标志位
					LVDT_INT_FLAG_CLR;         //清除降压升压中断标志位
					
					EA = 0;                    //关总中断
					
					/******重新开启用于唤醒的模块，WDT固定重开********/
					WDT_EN = 0x00;             //必须开启
					
					Idle_Delay_Us(100);        //执行PCON = 0x01前延时>=100us
					WDT_CTRL = Idle_Wake_Up_Time;    //设置看门狗溢出时间
					
					EA = 1;                    //开总中断
					PCON = 0x01;//进入省电模式等待唤醒,在进入省电模式之前，根据实际应用情况来关闭/开启模块及中断，唤醒后根据实际应用情况来恢复模块
					EA = 0;                    //关总中断
					
					BOR_ON;                    //开掉电复位功能
					
					//唤醒后根据实际应用情况来恢复相应模块及其中断使能
					T0_IE_SET;                 //开定时器0中断,唤醒后根据实际应用开启模块功能
					T0_RUN;                    //开启 Timer0
					
					CTK_PD_SET(0);             //0为CTK开，1为CTK关
					CTK_IE_SET;                //开CTK中断
					
					LVDT_IE_SET;               //开降压升压检中断
					LVDT_ON;                   //开启LVDT检测模块
					
					Idle_IORecovrey();
					
					EA=1 ;

				}
			#endif
			
			 ctk_para_done = 0;
			
			#if TRACE_SEL==1
				raw_data[CH_MAX-1] = raw_data_parallel[0];
				base_line[CH_MAX-1] = pull_i_value_parallel;//查看并联模式数据时，raw_data[CH_MAX-1]对应的SNS关闭,发送电流源值
			#else
				raw_data[CH_MAX-1] = raw_data_parallel[0];
				base_line[CH_MAX-1] = base_line_parallel[0];//查看并联模式数据时，raw_data[CH_MAX-1]对应的SNS关闭
			#endif

			#endif
			
		}//IDLE
		else
		{
				#if TRACEMODE
		
				#if TRACE_SEL==1
					raw_data[CH_MAX-1] = raw_data_parallel[0];
					base_line[CH_MAX-1] = pull_i_value_parallel;//查看并联模式数据时，raw_data[CH_MAX-1]对应的SNS关闭,发送电流源值
				#else
					raw_data[CH_MAX-1] = raw_data_parallel[0];
					base_line[CH_MAX-1] = base_line_parallel[0];//查看并联模式数据时，raw_data[CH_MAX-1]对应的SNS关闭
				#endif

					
				#endif
		}
	}	
#endif	
		
