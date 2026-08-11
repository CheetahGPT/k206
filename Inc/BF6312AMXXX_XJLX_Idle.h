#ifndef __BF6312AMXXX_XJLX_IDLE_H__
#define __BF6312AMXXX_XJLX_IDLE_H__

#define IDLE_MODE    0    //设置Idle模式功能：0关闭；1开启。
#if IDLE_MODE	

	//<h> 并联扫描参数配置

	//<o>PUIV_PARA:				并联模式PUIV<128-511> 
	//<i>PUIV_PARA:128-511并联模式PUIV。
	#define PUIV_PARA       300    //并联模式手指阈值,上电不自适应时，可在发送PUIV值时从最后一个base_line读值填入该处

	//<o>FTH_PARA:				并联模式手指阈值<1-65535> 
	//<i>FTH_PARA:1-65535并联模式下手指阈值。
	#define FTH_PARA        300    //并联模式手指阈值

	//<o>CTK_PARA_RESO:			并联按键扫描分辨率 <0=>9bit <1=>10bit <2=>11bit <3=>12bit <4=>13bit <5=>14bit <6=>15bit <7=>16bit
	//<i>CTK_PARA_RESO:0~7 CTK电容扫描分辨率，计数器位数：(CFG_CTK_RESOLUTION+9)位，建议CTK_PARA_RESO = CTK_RESO。			
	#define CTK_PARA_RESO   5      //0~7 CTK电容扫描分辨率，计数器位数：(CFG_CTK_RESOLUTION+9)位，建议CTK_PARA_RESO = CTK_RESO。

	//<o>CTK_PARA_PRS:			并联按键充放电频率<0-63> 
	//<i>CTK_PARA_PRS:0-63并联模式PRS(充放电频率) = 48/2/(x+4),62:正态分布(1~1.5~3)MHz,63:均匀分布(1~1.5~3)MHz,44--500KHz,26--800KHz,20--1MHz,12--1.5MHz,8--2MHz。
	#define CTK_PARA_PRS    44     //并联模式PRS(充放电频率) = 48/2/(x+4),62:正态分布(1~1.5~3)MHz,63:均匀分布(1~1.5~3)MHz,44--500KHz,26--800KHz,20--1MHz,12--1.5MHz,8--2MHz。

	//<o>CTK_PARA_RB:				并联按键放电电阻<4=>60K <5=>80K
	//<i>CTK_PARA_RB:4/5对应并联模式按键放电电阻：4:60K 5:80K
	#define CTK_PARA_RB 		4	//选择RB并联模式电阻大小4:60K 5:80K 
	#if (CTK_PARA_RB==4||CTK_PARA_RB==5)
	#else 
	#pragma message "CTK_PARA_RB 配置有误!"
	CTK_PARA_RB=ERROR
	#endif


	//<o>ADJUST_PARA_LINE_PER:				并联模式自适应目标线比例<4-9> 
	//<i>ADJUST_PARA_LINE_PER:默认7,并联模式自适应目标线比例。
	#define ADJUST_PARA_LINE_PER    7    //自适应目标线比例-分辨率最大计数的(ADJUST_LINE_PER*10)%

	//<o>CTK_PARA_REF:			并联按键参考电压<0=>1.5V <1=>2.1V <2=>2.5V <3=>2.9V <4=>3.2V <5=>3.5V <6=>3.9V <7=>4.2V 
	//<i>CTK_REF:0-7对应并联模式按键参考电压0:1.5V 1:2.1V 2:2.5V 3:2.9V 4:3.2V 5:3.5V 6:3.9V 7:4.2V。
	#define CTK_PARA_REF    0    //并联模式参考电压(0:1.5V),(1:2.1V),(2:2.5V),(3:2.9V),(4:3.2V),(5:3.5V),(6:3.9V),(7:4.2V);注：VCC-VTH>0.5V

	//<o>CS_PARA_EN: 并联模式CS_PARA_EN抗干扰使能<0=>不使能 <1=>使能
	//<i>CS_PARA_EN：0-1对应并联模式CS_PARA_EN抗干扰使能 0：不使能 1：使能
	#define CS_PARA_EN      0    //并联模式CS_PARA_EN抗干扰使能(0:不使能),(1:使能)

	//<o>PAR_NnoiseRenMaxCnt:			并联模式负噪声更新判断次数<0-255> 
	//<i>PAR_NnoiseRenMaxCnt:0-255并联模式负噪声更新判断次数,数值越小,并联模式基线更新越快，反之越慢。
	#define PAR_NnoiseRenMaxCnt    20    //并联模式负噪声更新判断次数

	//<o>PAR_PnoiseRenMaxCnt:			并联模式正噪声更新判断次数<0-255> 
	//<i>PAR_PnoiseRenMaxCnt:0-255并联模式正噪声更新判断次数,数值越小,并联模式基线更新越快，反之越慢。
	#define PAR_PnoiseRenMaxCnt    20    //并联模式正噪声更新判断次数
	//</h> 并联模式按键扫描参数配置
		
	#define ADJUST_PARA_LINE (((((ulong)0x0001<<(CTK_PARA_RESO + 9)))*ADJUST_PARA_LINE_PER*10)/100)//自适应目标线-分辨率最大计数的70%
	
	#define CTK_PARA_PUIV_DEFAULT  (511 - (((((unsigned int)ADJUST_PARA_LINE_PER*ref_table[CTK_PARA_REF])/rb_table[CTK_PARA_RB - 4])) << 1))	//电流源初始值
	
	
	extern uint Idle_Cnt;
	extern bit Idle_Flag;
	extern uint Idle_Wait_Count;
	extern uint xdata Step_In_Idle_Time;
	extern uint xdata Idle_Wake_UpTime;
	extern uint xdata Idle_Time_Count;
	extern uint xdata Idle_Time_Count1;
	extern unsigned int xdata pull_i_value_parallel ;
	extern bit parallel_mode;
	extern bit parallel_init_flag;
	extern void Idle(void);
	extern void Idle_Wake_Up_Init(uint _StepInIdleTime,uint _IdleWakeUpTime);
	extern void Idle_Delay_Us(uint us);
	extern unsigned int  xdata raw_data_parallel[];
	extern unsigned int  xdata base_line_parallel[];
	extern unsigned int xdata Cnt_Par[];
	void Set_Para_SNS(void);
	
	
	

#endif


#endif