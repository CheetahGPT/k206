#ifndef __BF6312AMXXX_XJLX_PWM_H__
#define __BF6312AMXXX_XJLX_PWM_H__

#define PWM0_EN           1       //PWM0ʹ������,1:ʹ�ܱ��룬0:��ʹ�ܱ���,PWM ���� = ({PWM0_MOD_H,PWM0_MOD_L+1}/24)us,PWM�ߵ�ƽ����{1~((24000000/(PWM0_Fre)-1)}��Ƶ�ʷ�Χ���Ƽ�370Hz~369KHz
#define PWM0_IO_SEL       0       //0��PB3/4/5/6 ��ѡ�� PWM0_A/B/C/D ���ܣ�1��PB0/PC3/PC6/PC0 ��ѡ�� PWM0_A1/B1/C1/D1 ����
#define PWM0_CH_EN        0x02    //bit[3:0]-PWM0D_CH3/PWM0C_CH2/PWM0B_CH1/PWM0A_CH0����Ӧ��λΪ1ʱѡ���ͨ����Ϊ0ʱ��ѡ���ͨ��
#define PWM0_DUTY_MODE    0x00    //bit[2:0]-PWM0D_CH3/PWM0C_CH2/PWM0B_CH1����Ӧ��λΪ1ʱѡ��CH0ռ�ձȣ�Ϊ0ʱѡ������ͨ��ռ�ձ�
#define PWM0_POLO_SEL     0x00    //bit[3:0]-PWM0D_CH3/PWM0C_CH2/PWM0B_CH1/PWM0A_CH0����Ӧ��λΪ1ʱ���������ʹ������ͣ�Ϊ0ʱ���������ʹ�������
#define PWM0_CLOCK_SEL    0       //PWM0ʱ��ѡ�� 0��24Mhz,1��12Mhz,2��6Mhz,3��2Mhz

#define PWM1_EN           0       //PWM1ʹ�����ã�		 	 				1:ʹ�ܱ��룬0:��ʹ�ܱ���
#define PWM1_IO_SEL       0       //0��PD3 ��ѡ�� PWM1_A ���ܣ�1��PC1 ��ѡ�� PWM1_A1 ����
#define PWM1_CLOCK_SEL    0       //PWM1ʱ��ѡ�� 0��24Mhz,1��12Mhz,2��6Mhz,3��2Mhz

#define PWM2_EN           0       //PWM2ʹ�����ã�		 	 				1:ʹ�ܱ��룬0:��ʹ�ܱ���
#define PWM2_IO_SEL       0       //0������ PD4 ��ѡ�� PWM2_A ���ܣ�1������ PC2 ��ѡ�� PWM2_A1 ����
#define PWM2_CLOCK_SEL    0       //PWM2ʱ��ѡ�� 0��24Mhz,1��12Mhz,2��6Mhz,3��2Mhz

#define PWM0_IO_SET(x)     {REG_ADDR=0x28;REG_DATA&=(~0x01);REG_DATA|=(0x01&(x<<0));}//0������PB3/4/5/6 ��ѡ�� PWM0_A/B/C/D ���ܣ�1������PB0/PC3/PC6/PC0 ��ѡ�� PWM0_A1/B1/C1/D1 ����
#define PWM1_IO_SET(x)     {REG_ADDR=0x28;REG_DATA&=(~0x02);REG_DATA|=(0x02&(x<<1));}//0������PD3 ��ѡ�� PWM1_A ���ܣ�1������ PC1 ��ѡ�� PWM1_A1 ����
#define PWM2_IO_SET(x)     {REG_ADDR=0x28;REG_DATA&=(~0x04);REG_DATA|=(0x04&(x<<2));}//0������PD4 ��ѡ�� PWM2_A ���ܣ�1������ PC2 ��ѡ�� PWM2_A1 ����

#define PWM0_CLK_SEL(x)    {REG_ADDR=0x30;REG_DATA&=(~0x03);REG_DATA|=(0x03&(x<<0));}//PWM0����ʱ������,0��24Mhz,1��12Mhz,2��6Mhz,3��2Mhz
#define PWM1_CLK_SEL(x)    {REG_ADDR=0x30;REG_DATA&=(~0x0C);REG_DATA|=(0x0C&(x<<2));}//PWM1����ʱ������,0��24Mhz,1��12Mhz,2��6Mhz,3��2Mhz
#define PWM2_CLK_SEL(x)    {REG_ADDR=0x30;REG_DATA&=(~0x30);REG_DATA|=(0x30&(x<<4));}//PWM2����ʱ������,0��24Mhz,1��12Mhz,2��6Mhz,3��2Mhz


#if (PWM0_CLOCK_SEL==0)
#define pwm0_clk  24
#elif (PWM0_CLOCK_SEL==1)
#define pwm0_clk  12
#elif (PWM0_CLOCK_SEL==2)
#define pwm0_clk  6
#elif (PWM0_CLOCK_SEL==3)
#define pwm0_clk  2
#else
#endif

#if (PWM1_CLOCK_SEL==0)
#define pwm1_clk  24
#elif (PWM1_CLOCK_SEL==1)
#define pwm1_clk  12
#elif (PWM1_CLOCK_SEL==2)
#define pwm1_clk  6
#elif (PWM1_CLOCK_SEL==3)
#define pwm1_clk  2
#else
#endif

#if (PWM2_CLOCK_SEL==0)
#define pwm2_clk  24
#elif (PWM2_CLOCK_SEL==1)
#define pwm2_clk  12
#elif (PWM2_CLOCK_SEL==2)
#define pwm2_clk  6
#elif (PWM1_CLOCK_SEL==3)
#define pwm2_clk  2
#else
#endif


#if (PWM0_EN == 1)
	extern 	void PWM0_Init(void);

	#if (PWM0_CH_EN & 0x01)
	extern void PWM0A_Set(ulong pwm0a_fre, ulong pwm0a_rank);
	#endif

	#if (PWM0_CH_EN & 0x02)
	extern void PWM0B_Set(ulong pwm0b_fre, ulong pwm0b_rank);
	#endif

	#if (PWM0_CH_EN & 0x04)
	extern void PWM0C_Set(ulong pwm0c_fre, ulong pwm0c_rank);
	#endif

	#if (PWM0_CH_EN & 0x08)
	extern void PWM0D_Set(ulong pwm0d_fre, ulong pwm0d_rank);
	#endif
#endif



#if (PWM1_EN == 1)
extern void PWM1_Init(void);
extern void PWM1_Set(bit pwm1_switch,ulong pwm1_fre,ulong pwm1_duty);
#endif

#if (PWM2_EN == 1)
extern void PWM2_Init(void);
extern void PWM2_Set(bit pwm2_switch,ulong pwm2_fre,ulong pwm2_duty);
#endif
#endif