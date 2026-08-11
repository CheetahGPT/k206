#ifndef __CONFIG_H__
#define __CONFIG_H__

typedef unsigned char uchar;
typedef unsigned int  uint;
typedef unsigned long ulong;
typedef unsigned char BYTE;

#define TRUE  1
#define FALSE 0

#define OPEN  1
#define CLOSE 0

#define CHIPTYPE   TRUE

#define CHIP_BF6312AMXXX_XJLX (CHIPTYPE == BF6312AMXXX_XJLX)
#define BF6312AMXXX_XJLX TRUE	 	

//-------------- <<< Use Configuration Wizard in Context Menu >>> --------------
/*******************************触摸参数配置*******************************************/
//<h> 触摸模式

//<o>触摸模式选择配置 <1=>调试模式 <0=>正常模式
//<i>TRACEMODE:1为调试模�?可通过串口位查看到触摸数据;0为正常模�?不通过串口位查看到触摸数据�?
#define TRACEMODE    0     //1: 调试模式;0: 正常模式

//<o>触摸查看选择配置 <0=>默认显示 <1=>查看触摸源�?<2=>查看Cx电阻�?
//<i>0: 默认显示;1: 查看触摸源�?2: 查看Cx电阻�?近似为查看值X/10)pF;
#define TRACE_SEL    0     //0: 默认显示;1: 查看触摸源�?2: 查看Cx电阻�?近似为查看值X/10)pF,需要CTK_ADJUST_SWITCH = 1;

//</h> 触摸模式选择配置

//<h> 触摸扫描通道配置

//<o>CH_MAX:				最大按键扫描通道�? <1-26> 
//<i>CH_MAX:0-26,通道与存储对应关系配�?
#define CH_MAX 			4		  	//1~26：最大按键扫描通道�?

//<o>SNS_NUM:				实际扫描通道�?<0-26> 
//<i>SNS_NUM:0-26,实际最大按键扫描通道�?
#define SNS_NUM 	 	4		    //<=CH_MAX

//<o>CTK_RESO:			触摸扫描分辨�?<0=>9bit <1=>10bit <2=>11bit <3=>12bit <4=>13bit <5=>14bit <6=>15bit <7=>16bit
//<i>CTK_RESO:0-7对应触摸扫描分辨�?bit~16bit�?
#define CTK_RESO     4      //0~7 CTK触摸扫描分辨率，具体有效位数(CTK_RESOLUTION+9)位数

//<o>CTK_DS:				触摸主频选择 <0=>24MHz <1=>12MHz <2=>6MHz <3=>4MHz
//<i>CTK_DS:0-3对应触摸主频选择0:24MHz,1:12MHz,2:6MHz,3:4MHz�?
#define CTK_DS       0      //触摸速度0:24MHz,1:12MHz,2:6MHz,3:4MHz�?

//<o>CTK_PRS:				触摸充放电频率选择<0-63> 
//<i>CTK_PRS:0-63对应PRS(充放电频�? = 48/2/(x+4),62:自适应分布(1~1.5~3)MHz,63:非均匀分布(1~1.5~3)MHz,26--800KHz,20--1MHz,12--1.5MHz,8--2MHz�?
#define CTK_PRS      62     //PRS(充放电频�? = 48/2/(x+4),62:自适应分布(1~1.5~3)MHz,63:非均匀分布(1~1.5~3)MHz,26--800KHz,20--1MHz,12--1.5MHz,8--2MHz

//<o>CTK_RB:				触摸充放电电�?4=>60K <5=>80K <6=>100K
//<i>CTK_RB:4/5/6对应触摸充放电电阻：4:60K 5:80K 6:100K 建议配置
#define CTK_RB       4      //选择RB电阻大小4:60K 5:80K 6:100K 建议配置
#if (CTK_RB == 	4)
	#define CTK_RB_VULE     60     //选择RB电阻60K
#endif
#if (CTK_RB == 5)
	#define CTK_RB_VULE     80     //选择RB电阻80K
#endif
#if (CTK_RB == 6)
	#define CTK_RB_VULE     100    //选择RB电阻100K
#endif
#if (CTK_RB==4||CTK_RB==5||CTK_RB==6)
#else 
#pragma message "CTK_RB 配置错误!"
CTK_RB=ERROR
#endif


//<o>触摸源自适应使能配置 <1=>触摸源自适应开 <0=>触摸源自适应�?
//<i>CTK_ADJUST_SWITCH:1:触摸源自适应算法开;0:触摸源自适应算法�?需要手动配置触摸源值，默认为触摸源值）
#define CTK_ADJUST_SWITCH     1     //1: 触摸源自适应算法开;0: 触摸源自适应算法�?

//<o>CTK_RB_ADJ:				CTK_RB_ADJ标准�? <56-105> 
//<i>CTK_RB_ADJ:				通过通信工具可以读取RB标准值，此RB标准值设为RB标准值CTK_RB_ADJ
//通过通信工具可以读取RB标准值，此RB标准值设为RB标准值CTK_RB_ADJ
#define CTK_RB_ADJ            80

//<o>CTK_REF:				触摸参考电�?0=>1.5V <1=>2.1V <2=>2.5V <3=>2.9V <4=>3.2V <5=>3.5V <6=>3.9V <7=>4.2V 
//<i>CTK_REF:0-7对应触摸参考电�?:1.5V 1:2.1V 2:2.5V 3:2.9V 4:3.2V 5:3.5V 6:3.9V 7:4.2V�?
#define CTK_REF               4     //参考电�?0:1.5V),(1:2.1V),(2:2.5V),(3:2.9V),(4:3.2V),(5:3.5V),(6:3.9V),(7:4.2V);注意VCC-VTH>0.5V


/***通道及配�?SCAN_XX:0~25,SCAN_00~SCAN_SNS_NUM为有效，SCAN_00默认值为255***/
//<h> 触摸扫描顺序配置
//<i> 触摸扫描顺序配置，SCAN_00到SCAN_SNS_NUM扫描，对应值为SNS通道号�?
//<o>SCAN_00:				通道�?0-25> 
#define SCAN_00 18 // SNS18=温度�?PD5)
#define SCAN_01 19 // SNS19=水量�?PD6)
#define SCAN_02 20 // SNS20=出水�?PD7)
#define SCAN_03 21 // SNS21=童锁�?PD0)
#define SCAN_04 21
//<o>SCAN_05:				通道�?0-25> 
#define SCAN_05 21
//<o>SCAN_06:				通道�?0-25> 
#define SCAN_06 21
//<o>SCAN_07:				通道�?0-25> 
#define SCAN_07 21
#define SCAN_08 21
//<o>SCAN_09:				通道�?0-25> 
#define SCAN_09 9
//<o>SCAN_10:				通道�?0-25> 
#define SCAN_10 10
//<o>SCAN_11:				通道�?0-25> 
#define SCAN_11 11
//<o>SCAN_12:				通道�?0-25> 
#define SCAN_12 12
//<o>SCAN_13:				通道�?0-25> 
#define SCAN_13 13
//<o>SCAN_14:				通道�?0-25> 
#define SCAN_14 14
//<o>SCAN_15:				通道�?0-25> 
#define SCAN_15 15
//<o>SCAN_16:				通道�?0-25> 
#define SCAN_16 16
//<o>SCAN_17:				通道�?0-25> 
#define SCAN_17 17
//<o>SCAN_18:				通道�?0-25> 
#define SCAN_18 18
//<o>SCAN_19:				通道�?0-25> 
#define SCAN_19 19
//<o>SCAN_20:				通道�?0-25> 
#define SCAN_20 20
//<o>SCAN_21:				通道�?0-25> 
#define SCAN_21 21
//<o>SCAN_22:				通道�?0-25> 
#define SCAN_22 22
//<o>SCAN_23:				通道�?0-25> 
#define SCAN_23 23
//<o>SCAN_24:				通道�?0-25> 
#define SCAN_24 23
//<o>SCAN_25:				通道�?0-25> 
#define SCAN_25 23


//</h> 触摸扫描顺序配置


//<h> 触摸阈值设定配�?
//<i> 触摸阈值设定值FTH00~FTH25，扫描顺序SCAN_00~SCAN_25对应,FTH00~FTHSNS_NUM为有�?
/*******************阈阈值设定配置，SCAN_XX对应********/
//<o>FTH00:				SNS00阈值设定�?1-65535> 
#define FTH00 500 // SNS00=温度�?
#define FTH01 500 // SNS01=水量�?
#define FTH02 500 // SNS02=出水�?
#define FTH03 600 // SNS03=童锁�?
#define FTH04 300
#define FTH05 300
#define FTH06 300
#define FTH07 300
#define FTH08 300
//<o>FTH09:				SCAN09阈值设定�?1-65535> 
#define FTH09 300
//<o>FTH10:				SCAN10阈值设定�?1-65535> 
#define FTH10 300
//<o>FTH11:				SCAN11阈值设定�?1-65535> 
#define FTH11 300
//<o>FTH12:				SCAN12阈值设定�?1-65535> 
#define FTH12 300
//<o>FTH13:				SCAN13阈值设定�?1-65535> 
#define FTH13 300
//<o>FTH14:				SCAN14阈值设定�?1-65535> 
#define FTH14 300
//<o>FTH15:				SCAN15阈值设定�?1-65535> 
#define FTH15 300
//<o>FTH16:				SCAN16阈值设定�?1-65535> 
#define FTH16 300
//<o>FTH17:				SCAN17阈值设定�?1-65535> 
#define FTH17 300
//<o>FTH18:				SCAN18阈值设定�?1-65535> 
#define FTH18 300
//<o>FTH19:				SCAN19阈值设定�?1-65535> 
#define FTH19 300
//<o>FTH20:				SCAN20阈值设定�?1-65535> 
#define FTH20 300
//<o>FTH21:				SCAN21阈值设定�?1-65535> 
#define FTH21 300
//<o>FTH22:				SCAN22阈值设定�?1-65535> 
#define FTH22 300
//<o>FTH23:				SCAN23阈值设定�?1-65535> 
#define FTH23 300
//<o>FTH24:				SCAN24阈值设定�?1-65535> 
#define FTH24 300
//<o>FTH25:				SCAN25阈值设定�?1-65535> 
#define FTH25 300

//</h> 触摸阈值设定配�?


//<h> 默认触摸源值配�?
//<i> 触摸阈值设定值PUIV00~PUIV25，扫描顺序SCAN_00~SCAN_25对应,PUIV00~PUIVSNS_NUM为有�?

//<o>PUIV00:				SCAN_00通道对应默认触摸源�?128-511> 
#define PUIV00 300
//<o>PUIV01:				SCAN_01通道对应默认触摸源�?128-511> 
#define PUIV01 300
//<o>PUIV02:				SCAN_02通道对应默认触摸源�?128-511> 
#define PUIV02 300
//<o>PUIV03:				SCAN_03通道对应默认触摸源�?128-511> 
#define PUIV03 300
//<o>PUIV04:				SCAN_04通道对应默认触摸源�?128-511> 
#define PUIV04 300
//<o>PUIV05:				SCAN_05通道对应默认触摸源�?128-511> 
#define PUIV05 300
//<o>PUIV06:				SCAN_06通道对应默认触摸源�?128-511> 
#define PUIV06 300
//<o>PUIV07:				SCAN_07通道对应默认触摸源�?128-511> 
#define PUIV07 300
//<o>PUIV08:				SCAN_08通道对应默认触摸源�?128-511> 
#define PUIV08 300
//<o>PUIV09:				SCAN_09通道对应默认触摸源�?128-511> 
#define PUIV09 300
//<o>PUIV10:				SCAN_10通道对应默认触摸源�?128-511> 
#define PUIV10 300
//<o>PUIV11:				SCAN_11通道对应默认触摸源�?128-511> 
#define PUIV11 300
//<o>PUIV12:				SCAN_12通道对应默认触摸源�?128-511> 
#define PUIV12 300
//<o>PUIV13:				SCAN_13通道对应默认触摸源�?128-511> 
#define PUIV13 300
//<o>PUIV14:				SCAN_14通道对应默认触摸源�?128-511> 
#define PUIV14 300
//<o>PUIV15:				SCAN_15通道对应默认触摸源�?128-511> 
#define PUIV15 300
//<o>PUIV16:				SCAN_16通道对应默认触摸源�?128-511> 
#define PUIV16 300
//<o>PUIV17:				SCAN_17通道对应默认触摸源�?128-511> 
#define PUIV17 300
//<o>PUIV18:				SCAN_18通道对应默认触摸源�?128-511> 
#define PUIV18 300
//<o>PUIV19:				SCAN_19通道对应默认触摸源�?128-511> 
#define PUIV19 300
//<o>PUIV20:				SCAN_20通道对应默认触摸源�?128-511> 
#define PUIV20 300
//<o>PUIV21:				SCAN_21通道对应默认触摸源�?128-511> 
#define PUIV21 300
//<o>PUIV22:				SCAN_22通道对应默认触摸源�?128-511> 
#define PUIV22 300
//<o>PUIV23:				SCAN_23通道对应默认触摸源�?128-511> 
#define PUIV23 300
//<o>PUIV24:				SCAN_24通道对应默认触摸源�?128-511> 
#define PUIV24 300
//<o>PUIV25:				SCAN_25通道对应默认触摸源�?128-511> 
#define PUIV25 300


//</h> 默认触摸源值配�?


//<h>触摸 CS 滤波器配�?

//<h>触摸算法配置

//<o>CS_EN
#define CS_EN     0     //触摸使能CS_EN:(0:不使�?,(1:使能)

//<h> 触摸算法及滤波配�?


//<h>平滑算法配置

//<o>SMOOTH_ALG_EN
#define SMOOTH_ALG_EN        0     //平滑算法SMOOTH_ALG_EN:(0:不使�?,(1:使能)
//<i>SMOOTH_ALG_EN:默认关闭		SMOOTH_ALG_EN = 1�?触摸按键响应速度会变慢�?

#if (SMOOTH_ALG_EN == 1)
//<o>SMOOTH_ALG_PRO:			 平滑算法比例系数<1-6> 
//<i>SMOOTH_ALG_PRO:默认建议2
#define SMOOTH_ALG_PRO       2     //比例系数
#endif


//<h> 触摸  CS  滤波器配�?
//<o>CS_SW
#define CS_SW					0//CS滤波算法开关，1为打开0为关: 此处配置�?时请将ADJUST_LINE_PER配置�? 
//<i>CS_SW:默认关闭		CS_SW = 1�?触摸按键响应速度会变慢，普通模�?对CTK_PRS配置无影�?

#if (CS_SW == 1)
//<o>CS_MODE:			 滤波模式<0-1> 
//<i>CS_MODE:默认0�?模式响应速度比较快Xdata使用空间小，1模式响应速度比较快，占用Xdata空间
#define CS_MODE			  0	//CS�?时，相关数据滤波配置

//<o>CS_F_NUM:			 滤波器数据个�?3-16> 
//<i>CS_F_NUM:当CS_MODE配置�?时CS_F_NUM的取值范围为�?;当CS_MODE配置�?时CS_F_NUM的取值范围为�?-16;
#define CS_F_NUM			6 //CS�?时，相关数据滤波配置

	#if (CS_MODE==0)
		#if (CS_F_NUM>=6&&CS_F_NUM<=16)
		#else 
		#pragma message "CS_F_NUM 配置错误!"
		CS_F_NUM=ERROR
		#endif
	#else
		#if (CS_F_NUM==3)
		#else 
		#pragma message "CS_F_NUM 配置错误!"
		CS_F_NUM=ERROR
		#endif
	#endif
	
#endif

//<e>WP_SW
//<h> 触摸WP模式或消抖配�?

//<h> 触摸WP模式配置
//<e>WP_SW
#define WP_SW                     0    //WP开�?1为WP或消抖算法开�?为WP或消抖算法关:
//<i>WP_SW:默认关闭			WP_SW = 1�?触摸按键响应速度会变慢�?

#if (WP_SW == 1)
//<o>WP_RATE:			WP或消抖算法判断比�?2-20> 
//<i>WP_RATE:默认4，WP或消抖算法判断比�?
#define WP_RATE                   4    //WP_SW�?�?differ > WP_RATE*fth/10时置flag

//<o>WP_FTH_RATE:			WP模式阈值设定比�?2-20> 
//<i>WP_FTH_RATE:默认5，WP模式阈值设定比�?
#define WP_FTH_RATE               5    //判断进入WP模式�?fth = fth * WP_FTH_RATE/10

//<o>WP_NTH_RATE:			WP模式阈值设定比�?2-20> 
//<i>WP_NTH_RATE:默认3，WP模式阈值设定比�?
#define WP_NTH_RATE               3    //判断differ > wp_nth�?wp_base_line下降，wp_nth = fth * WP_NTH_RATE/10

//<o>WP_RENO_COUNT_MAX:			连续WP判断计数�?0-255> 
//<i>WP_RENO_COUNT_MAX:默认15，连续WP判断计数�?
#define WP_RENO_COUNT_MAX         15   //连续WP判断计数�?当计�?> WP_RENO_COUNT_MAX时，wp_base_line下降，值越小越灵敏

//<o>WP_KEY_NUM_MAX:			连续WP模式连续判断个数<2-26> 
//<i>WP_KEY_NUM_MAX:默认3，连续WP模式连续判断个数
#define WP_KEY_NUM_MAX            3    //连续WP模式连续判断个数,differ > WP_RATE*fth/10时置�?

//<o>WP_CONFIRM_COUNT_MAX:			连续WP判断计数�?0-255> 
//<i>WP_CONFIRM_COUNT_MAX:默认5，连续WP判断计数�?
#define WP_CONFIRM_COUNT_MAX      5     //连续WP判断计数�?differ > WP_RATE*fth/10的个�?>= WP_KEY_NUM_MAX时即判断为wp模式

//<o>WP_LEFT_COUNT_MAX:			离开WP判断计数�?0-255> 
//<i>WP_LEFT_COUNT_MAX:默认2，离开WP判断计数�?
#define WP_LEFT_COUNT_MAX         2     //离开WP判断计数�?differ < WP_RATE*fth/10的个�?>= WP_LEFT_COUNT_MAX 时即判断为非wp模式

#endif
//</e>WP_SW

//</h> 触摸算法及滤波配�?


//<h> 触摸算法及数据处理配�?

//<o>ADJUST_LINE_PER:				触摸自适应基线比例<4-9> 
//<i>ADJUST_LINE_PER:默认7,触摸自适应基线比例，当CS_SW=1时，此配置必须为7�?
#define ADJUST_LINE_PER          7       //触摸自适应基线比例-占直接数据的百分�?ADJUST_LINE_PER*10)%  当CS_SW=1时，此配置必须为7

//<o>基线更新开�?<1=>基线更新开�?<0=>基线更新�?
//<i>TK_RENOVATE_SW:0-1,基线更新开关，1为开�?为关�?
#define TK_RENOVATE_SW           1       //TK_RENOVATE_SW:0-1,基线更新开关，1为开�?为关�?

//<o>MUL_KEY_CLR_NUM:			多按键判断后是否更新基线<2-26>
//<i>MUL_KEY_CLR_NUM:默认0
#define MUL_KEY_CLR_NUM          0       //多按键判断后是否更新基线2-26，当differ > 阈值设定的按键个数>=MUL_KEY_CLR_NUM时更新基�? 0时取消多按键判断更新�? //20221125

//<o>MULTI_KEY_RST_COUNT:				多按键判断后基线复位计数�?0-255> 
//<i>MULTI_KEY_RST_COUNT:0-255,多按键判断后基线复位计数器，
#define MULTI_KEY_RST_COUNT		  10				//多按键判断后基线复位计数�?	

//<o>TK_COMFIRM_COUNT_MAX:				阈值设定确认次�?0-255> 
//<i>TK_COMFIRM_COUNT_MAX:0-255,阈值设定确认次数，
#define	TK_COMFIRM_COUNT_MAX     5       //阈值设定确认次�?
                                
//<o>TK_LEFT_COUNT_MAX:				阈值设定离开判断次数<0-255> 
//<i>TK_LEFT_COUNT_MAX:0-255,阈值设定离开判断次数�?
#define TK_LEFT_COUNT_MAX        2       //阈值设定离开判断次数


//<o>LONG_KEY_COUNT_MAX:				长按最长判断次�?0-65535> 
//<i>LONG_KEY_COUNT_MAX:0-65535,延时0即不延时0.xms，长按长按判断次数，1000�?.xms*1000,0为取消长按判断功能�?
#define	LONG_KEY_COUNT_MAX       15000   //长按延时0即不1ms，长按长按判断次数，计数1000�?ms*1000,0为取消长按判断功�?

//<o>TK_EOT:				触摸结束,0不判�?0-25> 
//<i>TK_EOT:0-25,differ小于TK_EOT*fth�?0时取消判�?
#define TK_EOT                   0       //结束判断TK_EOT*fht,0时取消判�?

	
//<o>RENOVATE_FTH_RATE:				触摸阈值设定比�?1-20> 
//<i>RENOVATE_FTH_RATE:1-20,触摸阈值设定�? fht*RENOVATE_FTH_RATE/10�?
#define RENOVATE_FTH_RATE        6       //触摸阈值设定�? fht*RENOVATE_FTH_RATE/10		

//<o>TK_RATE_HY:				阈值设定值比例系�?1-20> 
//<i>TK_RATE_HY:1-20,有按键按下时阈值设定值FingerThreshold = FingerThreshold*TK_RATE_HY/10;
#define TK_RATE_HY               8       //有按键按下时阈值设定值FingerThreshold = FingerThreshold*TK_RATE_HY/10;
//<o>RENOVATE_NTH_RATE:				触摸阈值设定比�?1-20> 
//<i>RENOVATE_NTH_RATE:1-20,触摸阈值设定�? fht*RENOVATE_NTH_RATE/10�?
#define RENOVATE_NTH_RATE        2       //触摸阈值设定�? fht*RENOVATE_NTH_RATE/10	

//<o>UNDER_N:				小于等于负UNDER_N倍阈值设定值范�?1-30> 
//<i>UNDER_N:1-30,小于等于负UNDER_N倍阈值设定值范�?differ>=-(UNDER_N*((int)fth)*RENOVATE_FTH_RATE/10))�?
#define UNDER_N                  5       //小于等于负UNDER_N倍阈值设定值范�?differ>=-(UNDER_N*((int)fth)*RENOVATE_FTH_RATE/10))


//<o>P_NOISE_RANO_COUNT_MAX:				differ正范围时更新基线记录次数 <0-255> 
//<i>P_NOISE_RANO_COUNT_MAX:0-255,differ正范围时更新基线，值越小更新基线越快�?
#define P_NOISE_RANO_COUNT_MAX		25     //nth <= differ <= fth正范围时更新基线，值越小更新基线越快�?

//<o>P0_NOISE_RANO_COUNT_MAX:				differ正范围时更新基线记录次数 <0-255> 
//<i>P0_NOISE_RANO_COUNT_MAX:0-255,differ正范围时更新基线，值越小更新基线越快�?
#define P0_NOISE_RANO_COUNT_MAX     15      //0 <= differ <= nth正范围时更新基线，值越小更新基线越快�?

//<o>N0_NOISE_RANO_COUNT_MAX:				differ正范围时更新基线记录次数 <0-255> 
//<i>N0_NOISE_RANO_COUNT_MAX:0-255,differ正范围时更新基线，值越小更新基线越快�?
#define N0_NOISE_RANO_COUNT_MAX     15      //-nth <= differ <= 0正范围时更新基线，值越小更新基线越快�?

//<o>N_NOISE_RANO_COUNT_MAX:				differ正范围时更新基线记录次数 <0-255> 
//<i>N_NOISE_RANO_COUNT_MAX:0-255,differ正范围时更新基线，值越小更新基线越快�?
#define N_NOISE_RANO_COUNT_MAX      20     //-nth*UNDER_N<differ<-nth 正范围时更新基线，值越小更新基线越快�?

//<o>UNDER_NN_NOISE_MAX_COUNT:				小于等于负UNDER_N倍阈值设定值范围，更新<0-255> 
//<i>UNDER_NN_NOISE_MAX_COUNT:0-255,小于等于负UNDER_N倍阈值设定值范围，更新基线，值越小更新基线越快�?
#define	UNDER_NN_NOISE_MAX_COUNT    25      //differ<-nth*UNDER_N 正范围时更新基线，值越小更新基线越�?


//</h> 触摸算法及数据处理配�?


//<h> 异常判断及处理配�?

//<e>UN_NORMAL_CHECK
#define UN_NORMAL_CHECK                  0      //Rawdata 异常判断 1为开�?为关,注意:有识别到触摸时异�?
//<i>UN_NORMAL_CHECK:默认关闭		UN_NORMAL_CHECK = 1�?开启异常判断�?

#if UN_NORMAL_CHECK

//<o>UN_NORMAL_MAX_COUNT:			 异常判断次数 
//<i>UN_NORMAL_MAX_COUNT:默认3�?
#define UN_NORMAL_MAX_COUNT              3      //Rawdata>=直接数据最大�?0%时异常判断次�?

//<o>UN_NORMAL_RECOVER_MAX_COUNT:			 判断Rawdata异常时恢复自适应
//<i>CS_F_NUM:默认2�?
#define UN_NORMAL_RECOVER_MAX_COUNT      2      //判断Rawdata异常时恢复自适应

#endif
//</e>UN_NORMAL_CHECK

//</h> 异常判断及处理配�?

//</h>

/*******************************触摸参数配置*******************************************/
//-------------------- <<< end of configuration section >>> --------------------
#include "BF6312AMXXX_XJLX.h"
#include "absacc.h"
#include "intrins.h"
#include "stdlib.h"
#include "math.H"
#include "BF6312AMXXX_XJLX_TraceMode.h"

#include "BF6312AMXXX_XJLX_TK_Lib.h"
#include "BF6312AMXXX_XJLX_TK.h"
#include "BF6312AMXXX_XJLX_Timer.h"
#include "BF6312AMXXX_XJLX_LVDT.h"
#include "Touch_MCU_Init.h"

#include "BF6312AMXXX_XJLX_LED.h"
#include "BF6312AMXXX_XJLX_ADC.h"
#include "BF6312AMXXX_XJLX_UART.h"
#include "BF6312AMXXX_XJLX_IIC.h"
#include "BF6312AMXXX_XJLX_EEP.h"
#include "BF6312AMXXX_XJLX_SLEEP.h"
//#include "BF6312AMXXX_XJLX_ldle.h"
#include "BF6312AMXXX_XJLX_PWM.h"
#include "BF6312AMXXX_XJLX_Read_UID.h"
#include "BF6312AMXXX_XJLX_INT.h"

#if CS_SW
#if CS_MODE
	#include "BF6312AMXXX_XJLX_CS1_Lib.h"
#else
	#include "BF6312AMXXX_XJLX_CS_Lib.h"
#endif
#endif

#include "Project.h"

/**********************以下代码不需要修�?*************************/
#define SCAN_00_ID (((ulong)0x00000001) << SCAN_00)
#define SCAN_01_ID (((ulong)0x00000001) << SCAN_01)
#define SCAN_02_ID (((ulong)0x00000001) << SCAN_02)
#define SCAN_03_ID (((ulong)0x00000001) << SCAN_03)
#define SCAN_04_ID (((ulong)0x00000001) << SCAN_04)
#define SCAN_05_ID (((ulong)0x00000001) << SCAN_05)
#define SCAN_06_ID (((ulong)0x00000001) << SCAN_06)
#define SCAN_07_ID (((ulong)0x00000001) << SCAN_07)
#define SCAN_08_ID (((ulong)0x00000001) << SCAN_08)
#define SCAN_09_ID (((ulong)0x00000001) << SCAN_09)
#define SCAN_10_ID (((ulong)0x00000001) << SCAN_10)
#define SCAN_11_ID (((ulong)0x00000001) << SCAN_11)
#define SCAN_12_ID (((ulong)0x00000001) << SCAN_12)
#define SCAN_13_ID (((ulong)0x00000001) << SCAN_13)
#define SCAN_14_ID (((ulong)0x00000001) << SCAN_14)
#define SCAN_15_ID (((ulong)0x00000001) << SCAN_15)
#define SCAN_16_ID (((ulong)0x00000001) << SCAN_16)
#define SCAN_17_ID (((ulong)0x00000001) << SCAN_17)
#define SCAN_18_ID (((ulong)0x00000001) << SCAN_18)
#define SCAN_19_ID (((ulong)0x00000001) << SCAN_19)
#define SCAN_20_ID (((ulong)0x00000001) << SCAN_20)
#define SCAN_21_ID (((ulong)0x00000001) << SCAN_21)
#define SCAN_22_ID (((ulong)0x00000001) << SCAN_22)
#define SCAN_23_ID (((ulong)0x00000001) << SCAN_23)
#define SCAN_24_ID (((ulong)0x00000001) << SCAN_24)
#define SCAN_25_ID (((ulong)0x00000001) << SCAN_25)


#if (SNS_NUM == 1)
#define SNS_OPEN (SCAN_00_ID)
#endif

#if (SNS_NUM == 2)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID)
#endif

#if (SNS_NUM == 3)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID)
#endif

#if (SNS_NUM == 4)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID)
#endif

#if (SNS_NUM == 5)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID)
#endif

#if (SNS_NUM == 6)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID)
#endif

#if (SNS_NUM == 7)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID)
#endif

#if (SNS_NUM == 8)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID)
#endif

#if (SNS_NUM == 9)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID)
#endif

#if (SNS_NUM == 10)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID)
#endif

#if (SNS_NUM == 11)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID)
#endif

#if (SNS_NUM == 12)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID)
#endif

#if (SNS_NUM == 13)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID)
#endif


#if (SNS_NUM == 14)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID)
#endif

#if (SNS_NUM == 15)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID)
#endif

#if (SNS_NUM == 16)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID)
#endif

#if (SNS_NUM == 17)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID)
#endif

#if (SNS_NUM == 18)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID)
#endif

#if (SNS_NUM == 19)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID|SCAN_18_ID)
#endif


#if (SNS_NUM == 20)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID|SCAN_18_ID|SCAN_19_ID)
#endif

#if (SNS_NUM == 21)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID|SCAN_18_ID|SCAN_19_ID|SCAN_20_ID)
#endif

#if (SNS_NUM == 22)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID|SCAN_18_ID|SCAN_19_ID|SCAN_20_ID|SCAN_21_ID)
#endif

#if (SNS_NUM == 23)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID|SCAN_18_ID|SCAN_19_ID|SCAN_20_ID|SCAN_21_ID|SCAN_22_ID)
#endif

#if (SNS_NUM == 24)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID|SCAN_18_ID|SCAN_19_ID|SCAN_20_ID|SCAN_21_ID|SCAN_22_ID|SCAN_23_ID)
#endif

#if (SNS_NUM == 25)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID|SCAN_18_ID|SCAN_19_ID|SCAN_20_ID|SCAN_21_ID|SCAN_22_ID|SCAN_23_ID|SCAN_24_ID)
#endif

#if (SNS_NUM == 26)
#define SNS_OPEN (SCAN_00_ID|SCAN_01_ID|SCAN_02_ID|SCAN_03_ID|SCAN_04_ID|SCAN_05_ID|SCAN_06_ID|SCAN_07_ID|SCAN_08_ID|SCAN_09_ID|SCAN_10_ID|SCAN_11_ID|SCAN_12_ID|\
									SCAN_13_ID|SCAN_14_ID|SCAN_15_ID|SCAN_16_ID|SCAN_17_ID|SCAN_18_ID|SCAN_19_ID|SCAN_20_ID|SCAN_21_ID|SCAN_22_ID|SCAN_23_ID|SCAN_24_ID|SCAN_25_ID)
#endif

#define SNS_OPEN_00  (SNS_OPEN&0xFF)
#define SNS_OPEN_01  ((SNS_OPEN>>8)&0xFF)
#define SNS_OPEN_02  ((SNS_OPEN>>16)&0xFF)
#define SNS_OPEN_03  ((SNS_OPEN>>24)&0xFF)

#define ADJUST_LINE (((((ulong)0x0001<<(CTK_RESO + 9)))*ADJUST_LINE_PER*10)/100) 

#define CTK_PUIV_DEFAULT  (511 - (((((unsigned int)ADJUST_LINE_PER*ref_table[vth])/rb_table[rb - 4])) << 1))	//触摸源初始�?

#endif  
