#ifndef __BF6312AMXXX_XJLX_TK_H__
#define __BF6312AMXXX_XJLX_TK_H__

#define CTK_START           {CSD_START &= ~0X01;CSD_START |= 0X01;}//CTK模块开启从低0到1
#define CTK_STOP            (CSD_START &= ~0X01)//CTK模块停止
#define CTK_PULL_I_SET(x)   {PULL_I_SELA_L = x;SNS_SCAN_CFG2 &= (~0x40);SNS_SCAN_CFG2 |= ((0x100&x)>>2);}//上拉电流源设置
#define CTK_PRS_SW_SET(x)   {SNS_SCAN_CFG1 &= ~(0x40);SNS_SCAN_CFG1 |= (0x40&(((unsigned char)x)<<6));}//前端充放电开关,1为关，0为开
#define CTK_PRS_SET(x)      {SNS_SCAN_CFG1 &= ~(0x7F);SNS_SCAN_CFG1 |= (0x7F&(x<<0));}//PRS(充放电频率) = 48/2/(x+4),62:正态分布(1~1.5~3)MHz,63:均匀分布(1~1.5~3)MHz,26--800KHz,20--1MHz,12--1.5MHz,8--2MHz

#define CTK_PAR_SET(x)        {SNS_SCAN_CFG2 &= ~(0x20);SNS_SCAN_CFG2 |= (0x20&(x<<5));}//1:为多通道并联模式；0：为单通道模式
#define CTK_ADDR_SET(x)       {SNS_SCAN_CFG2 &= ~(0x1F);SNS_SCAN_CFG2 |= (0x1F&(x<<0));}//设置通道地址0~25
#define CTK_RESO_SET(x)       {SNS_SCAN_CFG3 &= ~(0x70);SNS_SCAN_CFG3 |= (0x70&(x<<4));}//0~7 CTK电容扫描分辨率，计数器位数：(CFG_CTK_RESOLUTION+9)位。
#define CTK_DS_SET(x)         {SNS_SCAN_CFG3 &= ~(0x0C);SNS_SCAN_CFG3 |= (0x0C&(x<<2));}//检测速度0:24MHz,1:12MHz,2:6MHz,3:4MHz
#define CTK_PRE_CH_SET(x)     {SNS_SCAN_CFG3 &= ~(0x02);SNS_SCAN_CFG3 |= (0x02&(x<<1));}//预充电时间：0为20us,1为40us
#define CTK_PRE_DISCH_SET(x)  {SNS_SCAN_CFG3 &= ~(0x01);SNS_SCAN_CFG3 |= (0x01&(x<<0));}//预放电时间：0为2us,1为10us

#define CTK_PD_SET(x)         {PD_ANA &= ~0x02;PD_ANA |= (0x02&(x<<1));}//0为CTK开，1为CTK关
#define CTK_RB_SET(x)         {SNS_ANA_CFG &= (~0x38);SNS_ANA_CFG |= (0x38&(x<<3));}//选择RB电阻大小4:60K 5:80K 6:100K
#define CTK_VTH_SET(x)        {SNS_ANA_CFG &= (~0x07);SNS_ANA_CFG |= (0x07&(x<<0));}//参考电压(0:1.5V),(1:2.1V),(2:2.5V),(3:2.9V),(4:3.2V),(5:3.5V),(6:3.9V),(7:4.2V);注：VCC-VTH>0.5V

#define CTK_INT_FLAG_CLR IRCON1 &= ~0X20  //清除CTK中断标志位

#define CTK_IE_SET    IEN1 |= 0X20        //开CTK中断使能
#define CTK_IE_CLR    IEN1 &= ~0X20       //关CTK中断使

#define CTK_IP_SET    IPL1 |= 0X20        //设置CTK中断优级为高
#define CTK_IP_CLR    IPL1 &= ~0X20       //设置CTK中断优级为低

#if CH_MAX
extern unsigned int  xdata raw_data[];
extern unsigned int  xdata base_line[];
extern unsigned int  xdata pre_raw_rawdata[];
#endif

#if SNS_NUM

extern unsigned int   code 	FTH[];
extern unsigned char  code 	SNS[];
extern unsigned int   code 	PUIV[]; 


extern unsigned int  xdata pull_i_value[];

extern unsigned char xdata touch_confirm_count[];
extern unsigned char xdata touch_left_count[];

extern void CTK_Set_Para(void);
extern void CTK_Init(void);
extern void BF6312AMXXX_XJLX_Set_Touch_Flag();
#endif


#endif  