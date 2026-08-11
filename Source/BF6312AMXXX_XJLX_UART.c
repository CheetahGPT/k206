#include "Config.h"
#include "uart_proto.h"
#include "display_serv.h"


//#if ((UART0_EN == 1)||(UART1_EN == 1))
/****************************************************************/
//��������uchar UART_Rece_Check(uchar n,uchar *nSendByte)  
//��  �ܣ�UART����У��
//��  ����uchar n:����У���ֽ�����uchar *nCheckByte1,uchar *nCheckByte2
//����ֵ��1:У�鲻ͨ����0:У��ͨ��
/****************************************************************/

//uchar UART_Rece_Check(uchar n,uchar *nCheckByte1,uchar *nCheckByte2)  
//{
//	uchar i = 0;
//	for(i = 0; i < n; i++)
//	{
//		if((*(nCheckByte1 + i)) != (*(nCheckByte2 + i)))
//		{
//				return 1;
//		}
//	}	
//	return 0;
//}
//#endif

#if (UART0_EN == 1)

	//-----------------------------------------------------------------//
	//�������ƣ� void UART0_Init(void)  
	//�������ܣ� UART0��ʼ��
	//��������� ��
	//��������� ��
	//�� �� ֵ�� ��
	//-----------------------------------------------------------------//
	void UART0_Init(void) 
	{ 
		EA = 0;                    //�����жϣ�
		UART0_IP_SET;              //����UART0�ж��ż�Ϊ�ߣ�����ʵ��Ӧ���������ȼ�

		UART0_INT_FLAG_CLR;        //���UART0�жϱ�־
			
		UART0_RX_EN_SET(1);        //������ʹ�� ,1Ϊʹ�ܣ�0Ϊ��ֹ
		UART0_MULTI_SET(0);        //�ദ����ͨ��ʹ��,1Ϊʹ�ܣ�0Ϊ��ֹ
		UART0_SEND_MODE_SET(1);    //��������ģʽbit[3]��0��8λģʽ��1��9λģʽģʽ
		UART0_STOP_MODE_SET(0);    //STOPλ ,1Ϊ2λSTOP��0Ϊ1λSTOP
		UART0_OD_EN_SET(1);        //��żУ��ʹ�� ,1Ϊʹ�ܣ�ʹ����żУ��ʱ�迪��9λ����ģʽ����0Ϊ��ʹ��
		UART0_OD_SET(1);           //��żУ��ѡ�� ,1Ϊ��У�飬0ΪżУ��
			
		UART0_RX_FUN_SET(0);       //UART0���Ž��չ���ʹ��,0Ϊʹ�ܣ�1Ϊ��ֹ
		UART0_TX_FUN_SET(0);       //UART0���ŷ��͹���ʹ��,0Ϊʹ�ܣ�1Ϊ��ֹ
			
		UART0_PC_SET(UART0_PAD_CHANGE);   //TX/RX���Ź��ܻ���,1Ϊ���ܻ�����0Ϊ���ܲ�����

		UART0_BDL = (uchar)M_HEX_OF_BR(UART0_CFG_BAUD_RATE);     //���ò�����=BUSCLK/(16*(UART_BDH[0:1],UART_BDL))
		UART0_CON2 |= (((((uint)(M_HEX_OF_BR(UART0_CFG_BAUD_RATE)))>>8)&0x03));    //����UART0_BDH[0:1]����λ
		UART0_TX_IE_SET(1);        //UART0�����ж�ʹ��,1Ϊ�ж�ʹ�ܣ�0Ϊ�жϽ�ֹ
		UART0_RX_IE_SET(1);        //UART0�����ж�ʹ��,1Ϊ�ж�ʹ�ܣ�0Ϊ�жϽ�ֹ
				
		UART0_PORT_SET(UART0_PORT);//UART0 RX/TXӳ��ѡ��,0:PA1/PA0;1:PB6/PB7��2/3:PC3/PC4;4:PD1/PA0,5:PD2/PA1��6/7��PD7/PD0
		
		#if(UART0_PORT == UART0_MAP_A) //0
			#if UART0_PAD_CHANGE
			TRISA |=  0x01;         //����TXΪ����
			TRISA &= ~0x02;         //����RXΪ���
			#else
			TRISA &= ~0x01;					//����TXΪ���
			TRISA |= 0x02;          //����RXΪ����
			#endif
		#elif(UART0_PORT == UART0_MAP_B)//1
			#if UART0_PAD_CHANGE
			TRISB |=  0x80;         //����TXΪ����
			TRISB &= ~0x40;         //����RXΪ���
			#else 
			TRISB &= ~0x80;         //����TXΪ���
			TRISB |=  0x40;         //����RXΪ����
			#endif
		#elif(UART0_PORT == UART0_MAP_C)//6
			#if UART0_PAD_CHANGE
			TRISD |=  0x01;         //����TXΪ����
			TRISD &= ~0x80;         //����RXΪ���
			#else 
			TRISD &= ~0x01;         //����TXΪ���
			TRISD |=  0x80;         //����RXΪ����
			#endif
		#elif(UART0_PORT == UART0_MAP_D)//2
			#if UART0_PAD_CHANGE
			TRISC |=  0x10;         //����TXΪ����
			TRISC &= ~0x08;         //����RXΪ���
			#else 
			TRISC &= ~0x10;         //����TXΪ���
			TRISC |=  0x08;         //����RXΪ����
			#endif
		#elif(UART0_PORT == UART0_MAP_E)//4
			#if UART0_PAD_CHANGE
			TRISA |=  0x01;         //����TXΪ����
			TRISD &= ~0x02;         //����RXΪ���
			#else 
			TRISA &= ~0x01;         //����TXΪ���         
			TRISD |= 0x02;          //����RXΪ����
			#endif
		#elif(UART0_PORT == UART0_MAP_F) //5
			#if UART0_PAD_CHANGE
			TRISA |=  0x02;         //����TXΪ����
			TRISD &= ~0x04;         //����RXΪ���
			#else 
			TRISA &= ~0x02;         //����TXΪ���
			TRISD |=  0x04;         //����RXΪ����
			#endif
		#else

		#endif

		TI0 = 0;                  //��������жϱ�־λ
		RI0 = 0;                  //��������жϱ�־λ
		UART0_IE_SET;             //��UART�ж�ʹ��	
		UART0_MODULE_SET(1);      //UAERT0ģ�鿪��,1Ϊ����0Ϊ��
			
		EA = 1;                   //�����ж�
	}
	
//#pragma disable 
//void UART0_Send_Word(uint willSendWord)   
//{
//	UART0_Send_Byte(willSendWord>>8);
//	UART0_Send_Byte(willSendWord);
//}
//	
//#pragma message "����,UART0����"
///****************************************************************/
////��������void UART0_Send_NByte(uchar n,uchar *nSendByte)  
////��  �ܣ�UART0����N BYTES
////��  ����uchar n:�����ֽ�����uchar *nSendByte����������ָ��
////����ֵ����
///****************************************************************/
//#pragma disable 
//void UART0_Send_NByte(uchar n,uchar *nSendByte)  
//{
//	uchar i = 0;
//	for(i = 0; i < n; i++)
//	{
//		UART0_Send_Byte(*(nSendByte + i));
//	}		
//}	

//#pragma disable 
//void UART0_Send_Byte(uchar willSendByte)  
//{
//	UART0_STATE = 0x0F;      //��������жϱ�־λ
//	UART0_TX_IE_SET(0);      //UART0�����ж�ʹ��,1Ϊ�ж�ʹ�ܣ�0Ϊ�жϽ�ֹ
//	UART0_BUF = willSendByte;
//	if(UART0_CON1 & 0x40)
//	{
//		while(TI0 == 0);
//		UART0_STATE = 0x0F;    //��������жϱ�־λ
//	}
//}

////#pragma disable 
//void UART0_Int_Send_Byte(uchar willSendByte)  
//{
//		UART0_BUF = willSendByte;
//		if(UART0_CON1 & 0x40)
//		{
//			while(TI0 == 0);
//		}
//}

//-----------------------------------------------------------------//
//�������ƣ� void UART0_ISR() interrupt 16
//�������ܣ� UART0�ж��Ӻ���
//��������� ��
//��������� ��
//�� �� ֵ�� ��
//-----------------------------------------------------------------//
void UART0_ISR() interrupt 16
{    
	unsigned char temp;	
	UART0_INT_FLAG_CLR;      //���UART0�жϱ�־	
			
	if(RI0 == 1)
	{
		UART0_STATE = 0x17;//��������жϱ�־λ
		temp = UART0_BUF;
	}

	if((TI0 == 1)&&((UART0_CON2&0x08)==0x08))
	{
		UART0_STATE = 0x0F;//��������жϱ�־λ
		
		disdata_send_cnt++;
		if(disdata_send_cnt<6)//���͵�1����
		{
			UART0_BUF = dis_data[disdata_send_cnt];////
		}
		else if(disdata_send_cnt==6)//���͵�1������ɺ���ͣ3ms
		{
			if(disdata_send_delay==0)
			{
				disdata_send_delay++;//������ͣ>=3ms����ʱ��
			}
		}
		else if(disdata_send_cnt==7)//���͵�2����
		{
			UART0_BUF = dis_data[disdata_send_cnt];////
		}
		else
		{
			disdata_send_cnt=0;
			disdata_send_delay=0;
			disdata_send_flag=1;//��ʾ�������
		}
		
	}
}

#endif
	
#if (UART1_EN == 1)

//#pragma disable 
//void UART1_Send_Word(uint willSendWord)   
//{
//	UART1_Send_Byte(willSendWord>>8);
//	UART1_Send_Byte(willSendWord);
//}
//#pragma disable 
//#pragma message "����,UART0����"
		
/****************************************************************/
//��������void UART1_Send_NByte(uchar n,uchar *nSendByte)  
//��  �ܣ�UART1����N BYTES
//��  ����uchar n:�����ֽ�����uchar *nSendByte����������ָ��
//����ֵ����
/****************************************************************/
//void UART1_Send_NByte(uchar n,uchar *nSendByte)  
//{
//	uchar i = 0;
//	for(i = 0; i < n; i++)
//	{
//		UART1_Send_Byte(*(nSendByte + i));
//	}		
//}
//	
//#pragma disable 
//void UART1_Send_Byte(uchar willSendByte)  
//{
//	UART1_STATE = 0x0F;    //��������жϱ�־λ
//	UART1_TX_IE_SET(0);    //UART1�����ж�ʹ��,1Ϊ�ж�ʹ�ܣ�0Ϊ�жϽ�ֹ
//	UART1_BUF = willSendByte;
//	if(UART1_CON1 & 0x40)
//	{
//		while(TI1 == 0);
//		UART1_STATE = 0x0F;  //��������жϱ�־λ
//	}
//}

//#pragma disable 
//void UART1_Int_Send_Byte(uchar willSendByte)  
//{
//		UART1_BUF = willSendByte;
//		if(UART1_CON1 & 0x40)
//		{
//			while(TI1 == 0);
//		}
//}

//-----------------------------------------------------------------//��
//�������ƣ� void UART1_Init(void)  
//�������ܣ� UART1��ʼ��
//��������� ��
//��������� ��
//�� �� ֵ�� ��
//-----------------------------------------------------------------//
void UART1_Init(void) 
{ 
	EA = 0;                    //�����жϣ�
	UART1_IP_CLR;	//UART1_IP_SET;              //����UART1�ж��ż�Ϊ�ͣ�����ʵ��Ӧ���������ȼ�
	UART1_INT_FLAG_CLR;        //���UART1�жϱ�־
	
	UART1_RX_EN_SET(1);        //������ʹ�� ,1Ϊʹ�ܣ�0Ϊ��ֹ
	UART1_MULTI_SET(0);        //�ദ����ͨ��ʹ��,1Ϊʹ�ܣ�0Ϊ��ֹ
	UART1_SEND_MODE_SET(0);    //��������ģʽbit[3]��0����λģʽ��1��9λģʽģʽ
	UART1_STOP_MODE_SET(0);    //STOPλ ,1Ϊ2λSTOP��0Ϊ1λSTOP
	UART1_OD_EN_SET(0);        //��żУ��ʹ�� ,1Ϊʹ�ܣ�ʹ����żУ��ʱ�迪��9λ����ģʽ����0Ϊ��ʹ��
	UART1_OD_SET(0);           //��żУ��ѡ�� ,1Ϊ��У�飬0ΪżУ��
		
	UART1_RX_FUN_SET(0);       //UART1���Ž��չ���ʹ��,0Ϊʹ�ܣ�1Ϊ��ֹ
	UART1_TX_FUN_SET(0);       //UART1���ŷ��͹���ʹ��,0Ϊʹ�ܣ�1Ϊ��ֹ
		
	UART1_PC_SET(UART1_PAD_CHANGE);   //TX/RX���Ź��ܻ���,1Ϊ���ܻ�����0Ϊ���ܲ�����
	
	UART1_BDL = (uchar)M_HEX_OF_BR(UART1_CFG_BAUD_RATE);    //���ò�����=BUSCLK/(16*(UART_BDH[0:1],UART_BDL))
	UART1_CON2 |= (((((uint)(M_HEX_OF_BR(UART1_CFG_BAUD_RATE)))>>8)&0x03));    //����UART1_BDH[0:1]����λ
		
	UART1_TX_IE_SET(1);        //UART1�����ж�ʹ��,1Ϊ�ж�ʹ�ܣ�0Ϊ�жϽ�ֹ
	UART1_RX_IE_SET(1);        //UART1�����ж�ʹ��,1Ϊ�ж�ʹ�ܣ�0Ϊ�жϽ�ֹ
			
	UART1_PORT_SET(UART1_PORT);//UART1 RX/TXӳ��ѡ��,0:PB5/PB4;1:PB2/PB1
			
	#if(UART1_PORT == UART1_MAP_A) //0
		#if UART1_PAD_CHANGE
			TRISB |=  0x20;        //����TXΪ����
			TRISB &= ~0x10;        //����RXΪ���
		#else
			TRISB &= ~0x20;        //����TXΪ���
			TRISB |=  0x10;         //����RXΪ����
		#endif
	#elif(UART1_PORT == UART1_MAP_B)//1
		#if UART1_PAD_CHANGE
			TRISB |=  0x04;        //����TXΪ����
			TRISB &= ~0x02;        //����RXΪ���
		#else
			TRISB &= ~0x04;        //����TXΪ���
			TRISB |= 0x02;         //����RXΪ����
	#endif
	#else

	#endif
		
	TI1 = 0;                   //��������жϱ�־λ
	RI1 = 0;                   //��������жϱ�־λ

	UART1_IE_SET;              //��UART�ж�ʹ��	
	UART1_MODULE_SET(1);       //UAERT1ģ�鿪��,1Ϊ����0Ϊ��
		
	EA = 1;                    //�����ж�
}
	
//-----------------------------------------------------------------//
//�������ƣ� void UART1_ISR() interrupt 17
//�������ܣ� UART1�ж��Ӻ���
//��������� ��
//��������� ��
//�� �� ֵ�� ��
//-----------------------------------------------------------------//
void UART1_ISR() interrupt 17
{
	unsigned char temp;	
	UART1_INT_FLAG_CLR;      //���UART1�жϱ�־	

	if(RI1 == 1)
	{
		UART1_STATE = 0x17;    //��������жϱ�־λ
		temp=UART1_BUF;

		//ʶ���ͷ
		if(com_rec_cnt==0)
		{
			if(temp==0xff)
			{
				com_rec_data[0]=0xff;
				com_rec_cnt++;
			}
			else
			{
				com_rec_cnt=0;
				com_rec_flag=0;
			}
		}
		else if(com_rec_cnt==1)
		{
			if(temp==0x99)
			{
				com_rec_data[1]=0x99;
				com_rec_cnt++;
			}
			else
			{
				com_rec_cnt=0;
				com_rec_flag=0;
			}
		}
		else //if(com_rec_cnt>1)
		{
			com_rec_data[com_rec_cnt] = temp;
			com_rec_cnt++;
			if(com_rec_cnt>=UP_REC_FRAME_LEN)
			{
				//com_rec_cnt=0;
				com_rec_flag=1;
			}
		}

		com_rec_owertimes=0;//����ͨ������
	}

	if((TI1 == 1)&&((UART1_CON2&0x08) ==0x08))
	{
		UART1_STATE = 0x0F;    //��������жϱ�־λ
		
		com_send_cnt++;
		if(com_send_cnt<UP_FRAME_LEN)
		{
			UART1_BUF = com_send_data[com_send_cnt];
		}
		else
		{
			com_send_cnt=0;
			com_send_flag=0;
		}
		com_send_owertimes=0;
		
	}   
}

#endif

