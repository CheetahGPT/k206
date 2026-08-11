#include "Config.h"

#if CH_MAX
unsigned int  xdata raw_data[CH_MAX] = {0};
unsigned int  xdata base_line[CH_MAX] = {1};	

#ifdef SMOOTH_ALG_EN
unsigned int  xdata pre_raw_rawdata[CH_MAX] = {0};
#endif
#endif

#if SNS_NUM
unsigned char code 	SNS[26]	={SCAN_00,SCAN_01,SCAN_02,SCAN_03,SCAN_04,SCAN_05,SCAN_06,SCAN_07,SCAN_08,SCAN_09,SCAN_10,SCAN_11,SCAN_12,SCAN_13,SCAN_14,SCAN_15,SCAN_16,SCAN_17,SCAN_18,SCAN_19,SCAN_20,SCAN_21,SCAN_22,SCAN_23,SCAN_24,SCAN_25};
unsigned int  code  FTH[26]	={FTH00,FTH01,FTH02,FTH03,FTH04,FTH05,FTH06,FTH07,FTH08,FTH09,FTH10,FTH11,FTH12,FTH13,FTH14,FTH15,FTH16,FTH17,FTH18,FTH19,FTH20,FTH21,FTH22,FTH23,FTH24,FTH25};
unsigned int  code 	PUIV[26]={PUIV00,PUIV01,PUIV02,PUIV03,PUIV04,PUIV05,PUIV06,PUIV07,PUIV08,PUIV09,PUIV10,PUIV11,PUIV12,PUIV13,PUIV14,PUIV15,PUIV16,PUIV17,PUIV18,PUIV19,PUIV20,PUIV21,PUIV22,PUIV23,PUIV24,PUIV25};

unsigned int  xdata pull_i_value[SNS_NUM] = {300};   //电流源

unsigned char xdata touch_confirm_count[SNS_NUM] = {0};
unsigned char xdata touch_left_count[SNS_NUM] = {0};
unsigned char xdata noise_reno_count[SNS_NUM] = {0};
unsigned char xdata noise_class[SNS_NUM] = {0};  

unsigned int  xdata wp_base_line[SNS_NUM] = {1};
unsigned char xdata wp_p_nth_reno_count[SNS_NUM] = {0};

unsigned char ctk_rb_adj = CTK_RB_ADJ;


#if CS_SW
unsigned char cs_num = 0;
#if CS_MODE==1
int xdata DiffCmp[SNS_NUM][3]={0};
	#endif
#endif
//-----------------------------------------------------------------//
//函数名称： void CTK_Set_DefaultPUIV(void)
//函数功能： 开启电流源自适应时，设置每个通道的起始PUIV
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//	
void CTK_Set_DefaultPUIV(void)
{
	uchar i=0;
	for (i = 0; i < sns_sum; i++)
	{
		#if (CTK_ADJUST_SWITCH == 1)

			#ifdef IDLE_MODE
			#if IDLE_MODE
			if(parallel_init_flag==0)
			{
				pull_i_value[i] =CTK_PARA_PUIV_DEFAULT ;
			}
			else
			{
				pull_i_value[i] =CTK_PUIV_DEFAULT ;
			}
			#else
				pull_i_value[i] =CTK_PUIV_DEFAULT ;
			#endif
		#endif
		#ifndef IDLE_MODE
			pull_i_value[i] =CTK_PUIV_DEFAULT ;
		#endif
		#else
			ctk_adjust_done = 1;
			pull_i_value[i] = PUIV[i];
		#endif
		//初始化电流源参数
		raw_data[i] = 0;
		base_line[i] = 0x0001;
		
	}
	scan_pull=pull_i_value[0];
	
}

#if UN_NORMAL_CHECK
		unsigned char xdata un_normal_count = 0;
		unsigned char xdata un_normal_recover_count = 0;

//-----------------------------------------------------------------//
//函数名称： void Rawdata_Un_Normal()
//函数功能： Rawdata异常判断，注：不能识别所有异常情况，此功能根据实际项目情况添加。
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Rawdata_Un_Normal()
{
	if(cs_scan_one_done == 1)
	{
		#if (CTK_RESO>=5)
		if(raw_data[sns_index] >= ((((unsigned long)(((unsigned long)0x0001)<<(((SNS_SCAN_CFG3>>4)&0x07) + 9)))*8/10)))	
		#else
		if(raw_data[sns_index] >= ((((unsigned long)(((unsigned long)0x0001)<<(((SNS_SCAN_CFG3>>4)&0x07) + 9)))*8/10)<<5-reso))	
		#endif

		{
			un_normal_count++;
			if(un_normal_count >= UN_NORMAL_MAX_COUNT)
			{
				un_normal_count = 0;
				if(un_normal_recover_count < UN_NORMAL_RECOVER_MAX_COUNT)//允许异常判断恢复un_normal_recover_max_count次
				{
					
					un_normal_recover_count++;
					ctk_adjust_done = 0;
					sns_index=0;
					cs_scan_one_done=0;
					base_line_reno_count=0;
					#ifdef IDLE_MODE
						#if IDLE_MODE
							parallel_init_flag=0;
						#endif
					#endif

					CTK_Set_DefaultPUIV();
					
				}
			}
		}
	}
}
#endif

//-----------------------------------------------------------------//
//函数名称： void Set_Change_Para()
//函数功能： 设置可变常规参数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//	
void Set_Change_Para(void)
{
	CTK_PAR_SET(mode); 					//0为单通道模式，1为多通道并联模式
	CTK_RB_SET(rb);							//选择RB电阻大小4:60K 5:80K 6:100K
	CTK_VTH_SET(vth);						//参考电压(0:1.5V),(1:2.1V),(2:2.5V),(3:2.9V),(4:3.2V),(5:3.5V),(6:3.9V),(7:4.2V);注：VCC-VTH>0.5V
	CTK_RESO_SET(reso);   			//0~7 CTK电容扫描分辨率，计数器位数：(CFG_CTK_RESOLUTION+9)位。
	prs_init=CTK_PRS;
}


//-----------------------------------------------------------------//
//函数名称： void CTK_Set_Para(void)
//函数功能： 设置CTK扫描参数及基线更新参数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void CTK_Set_Para(void)
{
		reso 						= CTK_RESO;
		vth							= CTK_REF;//5-3.5V,
		rb 							= CTK_RB;  
		prs_sw					= 0;//prs开关，1:关，0开
		ctk_adjust_sw 	= CTK_ADJUST_SWITCH;
		sns_sum 			  = SNS_NUM;
		mode            = 0 ; //0:设置为并联模式，1：设置为并连模式
	
		#if TRACEMODE
			trace_sel 		= TRACE_SEL;
			#if(TRACE_SEL == 2)
				ctk_adjust_sw = 1;
			#endif
		#endif
	
		prs_init 				    = CTK_PRS;
		tk_reno_sw 					= TK_RENOVATE_SW;
		fth_rate 						= RENOVATE_FTH_RATE;
		nth_rate						= RENOVATE_NTH_RATE;
		fth_hy_rate 				= TK_RATE_HY;
		tk_eot 							= TK_EOT;
		multi_key_clr_num 	= MUL_KEY_CLR_NUM;	
		multi_key_rst_count = MULTI_KEY_RST_COUNT;
		
		tk_comfirm_count_max 	= TK_COMFIRM_COUNT_MAX;
		tk_left_count_max 		= TK_LEFT_COUNT_MAX;
		tk_longkey_count_max 	= LONG_KEY_COUNT_MAX;
		p_noise_count_max 		= P_NOISE_RANO_COUNT_MAX;
		n_noise_count_max 		= N_NOISE_RANO_COUNT_MAX;
		
		p0_noise_count_max 		= P0_NOISE_RANO_COUNT_MAX;
		n0_noise_count_max 		= N0_NOISE_RANO_COUNT_MAX;
		
		n_nth_rate         		= UNDER_N;
		under_nn_noise_count_max  = UNDER_NN_NOISE_MAX_COUNT;
		
		ctk_rb_adj = CTK_RB_ADJ ;
	
		#if (CS_SW == 1)
			cs_sw 			= CS_SW;
			cs_num 			= CS_F_NUM;
		#endif
		
		#if (WP_SW == 1)
			wp_key_num_max 				= WP_KEY_NUM_MAX;
			wp_rate 							= WP_RATE;
			wp_nth_rate 					= WP_NTH_RATE;
			wp_fth_rate 					= WP_FTH_RATE;
			wp_confirm_count_max 	= WP_CONFIRM_COUNT_MAX;
			wp_left_count_max 		= WP_LEFT_COUNT_MAX;
			wp_nth_count_max 			= WP_RENO_COUNT_MAX;
		#endif
		
		CTK_Set_DefaultPUIV();
	
}

//-----------------------------------------------------------------//
//函数名称： void CTK_Init(void)
//函数功能： CTK初始化
//输入参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//

void CTK_Init(void)
{
		
		EA = 0;//关总中断										
		
		CTK_Set_Para();//设置CTK扫描参数及基线更新参数
		
		CTK_IE_SET;
		CTK_IP_CLR;	
		
		SNS_IO_SEL1 |= SNS_OPEN_00;
		SNS_IO_SEL2 |= SNS_OPEN_01;
		SNS_IO_SEL3 |= SNS_OPEN_02;
		SNS_IO_SEL4 |= SNS_OPEN_03;//SNS、IO选择
		
		Set_Change_Para();

		CTK_EN_ANTI_Interference(CS_EN);    //CSD抗干扰使能 0:不使能  1:使能 
	
		CTK_DS_SET(CTK_DS); 				//检测速度0:24MHz,1:12MHz,2:6MHz,3:4MHz
		CTK_PRE_CH_SET(1);					//预充电时间：0为20us,1为40us
		CTK_PRE_DISCH_SET(1);				//预放电时间：0为2us,1为10us

		CTK_PD_SET(0);							//0为CTK开，1为CTK关
		CTK_STOP;										//停止扫描
		
		#if TRACEMODE
		p_raw_data=&raw_data[0];
		p_base_line=&base_line[0];
		#endif
		
		EA = 1;											//开总中断
}

/**
* @fn void BF6312AMXXX_XJLX_Set_Touch_Flag(void)
* @brief CTK按键扫描
* @param 无
* @retval 无
*/
void BF6312AMXXX_XJLX_Set_Touch_Flag(void)
{	
	#if CS_SW	
		#ifdef IDLE_MODE
			#if IDLE_MODE
				if((parallel_mode==1)||(ctk_adjust_done==0&&parallel_init_flag==0))
					CTK_Scan_One();
				else
			#endif
		#endif
		#if (CS_MODE==0)
				CTK_Scan_CS();
		#else
			  CTK_Scan_CS1(); 
		#endif	
	#else
			CTK_Scan_One();
	#endif
	if(scan_one_done == 1)
	{
		
		scan_one_done = 0;
		scan_one_wait = 0;
		#ifdef IDLE_MODE
			#if IDLE_MODE
			if(parallel_mode==0)
			{
			#endif
		#endif
		
		#if (CTK_ADJUST_SWITCH == 1)
			if(ctk_adjust_done == 0)
			{	
				#ifdef IDLE_MODE
					#if IDLE_MODE
						if(parallel_init_flag == 1)	
					#endif
				#endif				
				CTK_Adjust(ADJUST_LINE);	
			
				#ifdef IDLE_MODE
					#if IDLE_MODE
					if(parallel_init_flag == 0)
					{
						Set_Para_SNS();
						if(sns_index==(SNS_NUM-1))
						{
 						CTK_Adjust(ADJUST_PARA_LINE);
						}
						sns_index=SNS_NUM-1;
						scan_pull=pull_i_value[SNS_NUM-1];
						
						if(ctk_adjust_done==1)
						{
							sns_index=0;
							parallel_init_flag = 1;
							ctk_adjust_done = 0;
							Set_Change_Para();
							base_line_parallel[0] = raw_data_parallel[0]=raw_data_tem;	
							pull_i_value_parallel=pull_i_value[SNS_NUM-1];
							CTK_Set_DefaultPUIV();
						 }	
					 }
						#endif
					#endif			
			
			}
			else
			#endif
			{	
				
				#ifdef IDLE_MODE
					#if IDLE_MODE
						Set_Change_Para();
					#endif
				#endif
				
				#if CS_SW
					#if (CS_MODE==0)
						CTK_CS_Deal();
					#else
						CTK_CS_Deal1(); 
					#endif	
				#endif
				
				CTK_RawData_Set();
				
				#if SMOOTH_ALG_EN			
					CTK_SMOOTH_ALG(SMOOTH_ALG_PRO);
				#endif
				
				#if UN_NORMAL_CHECK
					Rawdata_Un_Normal();
				#endif
		
				#if TRACEMODE
				  Trace_keys_flag=keys_flag;
					#if (TRACE_SEL != 0)				
						CTK_Trace_Mode();				
					#endif
				#endif
							
				#if WP_SW
					CTK_WP_Deal();
				#endif
			
				#if MUL_KEY_CLR_NUM
					CTK_MultiKey_Deal();
				#endif
			
				CTK_TK_Deal();
					
			}
	
			#ifdef IDLE_MODE
				#if IDLE_MODE	
		}
		else
		{
			
			Idle();		
	
		}
			#endif
		#endif
		
 }

}
#endif
