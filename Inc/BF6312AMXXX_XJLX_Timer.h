#ifndef __BF6312AMXXX_XJLX_TIMER_H__
#define __BF6312AMXXX_XJLX_TIMER_H__


#define	Timer0_EN          1     //Timer0使能配置，		 			1:使能编译，0:不使能编译
#define TIMER0_INIT_US     1000  //设置timer0计时时间，单位us  

#define	Timer1_EN          0     //Timer1使能配置，		 			1:使能编译，0:不使能编译
#define TIMER1_INIT_US     1000  //设置timer1计时时间，单位us   

#define	Timer2_EN          0     //Timer2使能配置，		 			1:使能编译，0:不使能编译
#define	TIMER2_CLK_SEL     0     //Timer2选择时钟源选择配置，		0为内部LIRC32K,1为外部晶振32768Hz,2为外部晶振4MHz
#define TIMER2_INIT_MS     1     //设置timer2计时时间，单位ms   选内部LIRC32K：取值范围1~1999；选外部晶振32768Hz：取值范围1~1999；选外部晶振4MHz：取值范围1~16

#define TIMER0_H      ((65536 - ((uint)((TIMER0_INIT_US*1.0)*((SYSCLK*1.0)/12.0))))>>8)
#define TIMER0_L      (65536 - ((uint)((TIMER0_INIT_US*1.0)*((SYSCLK*1.0)/12.0))))
#define T0_IE_SET     IEN0 |= 0x02         //开Timer0中断使能 
#define T0_IE_CLR     IEN0 &= ~0x02        //关Timer0中断使能
#define T0_IP_SET     IPL0 |= 0x02         //设置Timer0中断优级为高
#define T0_IP_CLR     IPL0 &= ~0X02        //设置Timer0中断优级为低

#define T0_MODE_SET(x)     {TMOD &= ~(0x03);TMOD |= (0x03&(x<<0));}//Timer0定时模式选择：0：13bit定时，1：16bit定时，2：8bit重载定时，3：两个8位定时寄存器 tiemr0_clk=(1/12)*sys_clk
#define T0_INT_FLAG_CLR    TCON &= ~0X20     //清除Timer0中断标志
#define T0_RUN             TCON |= 0X10      //1为开启Timer0
#define T0_STOP            TCON &= ~0X10     //0为停止Timer0

#define TIMER1_H           ((65536 - ((uint)((TIMER1_INIT_US*1.0)*((SYSCLK*1.0)/12.0))))>>8)
#define TIMER1_L           (65536 - ((uint)((TIMER1_INIT_US*1.0)*((SYSCLK*1.0)/12.0))))
#define T1_IE_SET          IEN0 |= 0x08      //开Timer1中断使能 
#define T1_IE_CLR          IEN0 &= ~0x08     //关Timer1中断使能
#define T1_IP_SET          IPL0 |= 0x08      //设置Timer1中断优级为高
#define T1_IP_CLR          IPL0 &= ~0X08     //设置Timer1中断优级为低

#define T1_MODE_SET(x)    {TMOD &= ~(0x30);TMOD |= (0x30&(x<<4));}//Timer1定时模式选择：0：13bit定时，1：16bit定时，2：8bit重载定时，3：两个8位定时寄存器 tiemr1_clk=(1/12)*sys_clk
#define T1_INT_FLAG_CLR   TCON &= ~0X80      //清除Timer1中断标志
#define T1_RUN            TCON |= 0X40       //1为开启 Timer1
#define T1_STOP           TCON &= ~0X40      //0为停止Timer1

#define TIMER2_4M_VALUE   ((TIMER2_INIT_MS * 4000)-1)
#define TIMER2_32K_VALUE  ((TIMER2_INIT_MS * 32.768)-1)
#define T2_MODE 0x02
#define T2_SART 0x02
#define T2_CLK  0x04 
#define T2_XTAL_SET(x)    {PD_ANA &= ~(0x04);PD_ANA |= (0x04&(x<<2));}                   //Timer2 外部晶振模块开关,1为关，0为开，默认关闭
#define T2_CLK_SET(x)     {TIMER2_CFG &= ~(0x04);TIMER2_CFG |= (0x04&(x<<2));}           //Timer2定时时钟选择：0：内部RC32KHz，1：外部晶振
#define XTAL_CLK_SEL(x)   {REG_ADDR=0x20;REG_DATA &= ~(0x01);REG_DATA|=(0x01&(x<<0));}   //外部晶振选择： 1：外部4MHz，0：外部32768Hz	
#define T2_IE_SET         IEN1 |= 0x80         //开Timer2中断使能 
#define T2_IE_CLR         IEN1 &= ~0x80        //关Timer2中断使能
#define T2_IP_SET         IPL1 |= 0x80         //设置Timer2中断优级为高
#define T2_IP_CLR         IPL1 &= ~0X80        //设置Timer2中断优级为低
#define T2_MODE_SET(x)    {TIMER2_CFG &= ~(0x02);TIMER2_CFG |= (0x02&(x<<1));}    //Timer2定时模式选择：0：手动重载模式，1：自动重载模式
#define T2_INT_FLAG_CLR   INT_PE_STAT &= ~0x01;IRCON1 &= ~0x80                    // 清除Timer2中断标志位
#define T2_RUN            TIMER2_CFG |= 0X01   //1为开启Timer2
#define T2_STOP           TIMER2_CFG &= ~0X01  //0为停止Timer2

#if Timer0_EN
extern void Timer0_Init(void);
extern uint xdata ctk_soft_reset_max_count;
extern uint xdata sclen_soft_reset_count;
extern uint xdata sclen_soft_reset_max_count;
#endif

#if Timer1_EN
extern void Timer1_Init(void);
#endif

#if Timer2_EN
#define TIMER2_CLK_RC32K 0 //Timer2时钟选择内部RC32K
#define TIMER2_CLK_XTAL 1 //Timer2时钟选择外部晶振
extern void Timer2_Init(void);
#endif

#endif