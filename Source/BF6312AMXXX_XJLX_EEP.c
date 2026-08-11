#include "Config.h"

	#if (EEPROM_EN == 1)
		#pragma message "编译,EEPROM功能"

		uint eep_addr_offset = 0;
		void Eeprom_Init(void);
		void Eeprom_Erase_Page(void);	
		bit Eeprom_Block_Write_Word(uint addr,uint write_word);
		bit Eeprom_Sector_Write_Word(uchar sector,uint addr,uint write_word);
		bit Eeprom_Page_Write_Word(uchar page,uint addr,uint write_word);

		//-----------------------------------------------------------------//
		//函数名称： void Eeprom_Init(void)
		//函数功能： Eeprom_Init擦写时间初始化
		//输入参数： 无
		//输出参数： 无
		//返 回 值： 无
		//-----------------------------------------------------------------//
		void Eeprom_Init(void)
		{
			EA = 0;//关总中断
			REG_ADDR = 0x23;
			eep_addr_offset = ((uint)REG_DATA)<<8;
			REG_ADDR = 0x22;
			eep_addr_offset |= REG_DATA;
			EEPROM_ERASE_TIMER_SET(2);//页擦除时间：(0~2:(1+2*x)+0.01(ms)),步进为2ms，建议设置5.01ms
			EEPROM_WRITE_TIMER_SET(0);//写时间 0：113.13us，其他：保留
			EA = 1;//开总中断	
		}

		//-----------------------------------------------------------------//
		//函数名称： void Eeprom_Block_Erase(void)
		//函数功能： Eeprom块擦除
		//输入参数： 无
		//输出参数： 无
		//返 回 值： 无
		//-----------------------------------------------------------------//
		void Eeprom_Block_Erase(void)
		{
			#ifdef IICS_EN
				#if ((IICS_EN == 1)) 
					IICCON &= ~0x01;//IIC工作使能关闭
				#endif
			#endif
			#ifdef TRACEMODE
				#if ((TRACEMODE == 1)) 
					IICCON &= ~0x01;//IIC工作使能关闭
				#endif
			#endif
					
			EA = 0;//关总中断；
			SPROG_ADDR_L = 0x00;
			SPROG_ADDR_H = 0x00;//选择Block地址
			SPROG_CMD = 0x94;
					
			_nop_();
			_nop_();
			_nop_();
			_nop_();
					
			SPROG_CMD = 0x00;
			SPROG_ADDR_L = 0x00;
			SPROG_ADDR_H = 0x00;
			
			#ifdef IICS_EN
				#if ((IICS_EN == 1)) 
					IICCON |= 0x01;//IIC工作使能
				#endif
			#endif
			#ifdef TRACEMODE
				#if ((TRACEMODE == 1)) 
					IICCON |= 0x01;//IIC工作使能
				#endif
			#endif
			
			EA = 1;//开总中断
		}

		//-----------------------------------------------------------------//
		//函数名称： bit Eeprom_Block_Write_Word(uint addr,uint write_word)
		//函数功能： Eeprom Block 写数据
		//输入参数： uint addr:当前Block对应的地址(0~511)；uint write_word：将要写入的数据;
		//输出参数： 无
		//返 回 值： 0:写成功；1：写失败；若返回1写失败，建议再次调用写操作
		//-----------------------------------------------------------------//	
		bit Eeprom_Block_Write_Word(uint addr,uint write_word)
		{	
			bit Write_OK = 0;
					
			#ifdef IICS_EN
				#if ((IICS_EN == 1)) 
					IICCON &= ~0x01;               //IIC工作使能关闭
				#endif
			#endif
			#ifdef TRACEMODE
				#if ((TRACEMODE == 1)) 
					IICCON &= ~0x01;               //IIC工作使能关闭
				#endif
			#endif
					
			EA = 0;                            //关总中断；
			SPROG_ADDR_L = 0x00;
			SPROG_ADDR_H = 0x00; 
			SPROG_ADDR_L = addr<<1;
			SPROG_ADDR_H |= (addr>>7)&0x03;    //选择Block地址
					
			SPROG_DATA = write_word>>8;        //准备写入的数据高八位
			SPROG_DATA = write_word;           //准备写入的数据低八位
					
			SPROG_CMD = 0x69;                  //第一次写命令		
			_nop_();
			_nop_();
			_nop_();
			_nop_();                           //完成第一次写操作
					

		//增加第二次写操作可增加写数据的抗干扰性和稳定性
		//	SPROG_CMD = 0x69;                //第二次写命令
		//	_nop_();
		//	_nop_();
		//	_nop_();
		//	_nop_();                         //完成第二次写操作

			SPROG_CMD = 0x00;

			SPROG_ADDR_L = 0x00;
			SPROG_ADDR_H = 0x00;
			#ifdef IICS_EN
				#if ((IICS_EN == 1)) 
					IICCON |= 0x01;                //IIC工作使能
				#endif
			#endif
			#ifdef TRACEMODE
				#if ((TRACEMODE == 1)) 
					IICCON |= 0x01;                //IIC工作使能
				#endif
			#endif
					
			if(Eeprom_Block_Read_Word(addr)== write_word)
			{
				Write_OK = 0;
			}
			else
			{
				Write_OK = 1;
			}
			
			EA = 1;//开总中断
			return Write_OK;
						
		}
		
		//-----------------------------------------------------------------//
		//函数名称： uint Eeprom_Block_Read_Word(uint addr)
		//函数功能： Eeprom按照block读数据
		//输入参数： uint addr(0~511)：读取block第addr 双字节;
		//输出参数： 无
		//返 回 值： 返回读block第addr双字节的内容；
		//-----------------------------------------------------------------//
		uint Eeprom_Block_Read_Word(uint addr)
		{	
			uint code  * p;
			p = 0x8000 + (addr<<1) - eep_addr_offset;
					
			return *p; 
		}
		
		
		//-----------------------------------------------------------------//
		//函数名称： uint Eeprom_Block_Read_Byte(uint addr)
		//函数功能： Eeprom按照block读数据
		//输入参数： uint addr(0~1023)：读取block第addr 字节;
		//输出参数： 无
		//返 回 值： 返回读block第addr字节的内容；
		//-----------------------------------------------------------------//
		uchar Eeprom_Block_Read_Byte(uint addr)
		{	
			uchar code  * p;
			p = 0x8000 + (addr) - eep_addr_offset;
					
			return	*p; 
		}
		
		//-----------------------------------------------------------------//
		//函数名称： Eeprom_Sector_Erase(uchar sector)
		//函数功能： Eeprom sector擦除
		//输入参数： uchar sector：选择擦除扇区 0~1
		//输出参数： 无
		//返 回 值： 无
		//-----------------------------------------------------------------//
		void Eeprom_Sector_Erase(uchar sector)
		{
			#ifdef IICS_EN
				#if ((IICS_EN == 1)) 
					IICCON &= ~0x01;        //IIC工作使能关闭
				#endif
			#endif
			#ifdef TRACEMODE
				#if ((TRACEMODE == 1)) 
					IICCON &= ~0x01;        //IIC工作使能关闭
				#endif
			#endif
					
			EA = 0;//关总中断；
			SPROG_ADDR_L = 0x00;
			SPROG_ADDR_H = 0x00;
			if(sector == 1)
			{
				SPROG_ADDR_H |= 0x02;     //选择sector地址
			}
			SPROG_CMD = 0x96;
					
			_nop_();
			_nop_();
			_nop_();
			_nop_();
					
			SPROG_CMD = 0x00;
			SPROG_ADDR_L = 0x00;
			SPROG_ADDR_H = 0x00;
			#ifdef IICS_EN
				#if ((IICS_EN == 1)) 
					IICCON |= 0x01;         //IIC工作使能
				#endif
			#endif
			#ifdef TRACEMODE
				#if ((TRACEMODE == 1)) 
					IICCON |= 0x01;         //IIC工作使能
				#endif
			#endif
			
			EA = 1;                     //开总中断
		}
		
	//-----------------------------------------------------------------//
	//函数名称： bit Eeprom_Sector_Write_Word(uchar sector,uint addr,uint write_word)
	//函数功能： Eeprom Sector 写数据
	//输入参数： uchar sector(0~1):选择扇区，uint addr:当前Sector对应的地址(0~255)；uint write_word：将要写入的数据;
	//输出参数： 无
	//返 回 值： 0:写成功；1：写失败；若返回1写失败，建议再次调用写操作
	//-----------------------------------------------------------------//		
	bit Eeprom_Sector_Write_Word(uchar sector,uint addr,uint write_word)
	{	
		bit Write_OK = 0;
				
		#ifdef IICS_EN
			#if ((IICS_EN == 1)) 
				IICCON &= ~0x01;//IIC工作使能关闭
			#endif
		#endif
		#ifdef TRACEMODE
			#if ((TRACEMODE == 1)) 
				IICCON &= ~0x01;            //IIC工作使能关闭
			#endif
		#endif
				
		EA = 0;                         //关总中断；
		SPROG_ADDR_L = 0x00;
		SPROG_ADDR_H = 0x00;
		if(sector == 1)
		{
			SPROG_ADDR_H |= 0x02;         //选择sector地址
		}
				
		SPROG_ADDR_H |= addr>>7&0x01;
		SPROG_ADDR_L = addr<<1&0xFF;    //选择写地址  
				
				
		SPROG_DATA = write_word>>8;	    //准备写入的数据高八位
		SPROG_DATA = write_word;        //准备写入的数据低八位
			
		SPROG_CMD = 0x69;               //第一次写命令		
		_nop_();
		_nop_();
		_nop_();
		_nop_();                        //完成第一次写操作
				

	//增加第二次写操作可增加写数据的抗干扰性和稳定性
	//			SPROG_CMD = 0x69;         //第二次写命令
	//			_nop_();
	//			_nop_();
	//			_nop_();
	//			_nop_();                  //完成第二次写操作
				
		SPROG_CMD = 0x00;

		SPROG_ADDR_L = 0x00;
		SPROG_ADDR_H = 0x00;
		#ifdef IICS_EN
			#if ((IICS_EN == 1)) 
				IICCON |= 0x01;             //IIC工作使能
			#endif
		#endif
		#ifdef TRACEMODE
			#if ((TRACEMODE == 1)) 
				IICCON |= 0x01;             //IIC工作使能
			#endif
		#endif
			
		if(Eeprom_Sector_Read_Word(sector,addr)== write_word)
		{
			Write_OK = 0;
		}
		else
		{
			Write_OK = 1;
		}
		
		EA = 1;                         //开总中断
		return Write_OK;
					
	}
		
	//-----------------------------------------------------------------//
	//函数名称： uint Eeprom_Sector_Read_Word(uchar sector,uint addr)
	//函数功能： Eeprom按照sector读数据
	//输入参数： uchar sector:0~1,选择sector0~secor1;uint addr(0~255)：读取sector第addr 双字节;
	//输出参数： 无
	//返 回 值： 返回读sector第addr 双字节 的内容；
	//-----------------------------------------------------------------//
	uint Eeprom_Sector_Read_Word(uchar sector,uint addr)
	{	
		uint code  * p;
		p = 0x8000+(sector*512 + (addr<<1)) - eep_addr_offset;
		return *p;
	}
		
	//-----------------------------------------------------------------//
	//函数名称： uint Eeprom_Sector_Read_Byte(uchar sector,uint addr)
	//函数功能： Eeprom按照sector读数据
	//输入参数： uchar sector:0~1,选择sector0~secor1;uint addr(0~511)：读取sector第addr个字节;
	//输出参数： 无
	//返 回 值： 返回读sector第addr个字节的内容；
	//-----------------------------------------------------------------//
	uchar Eeprom_Sector_Read_Byte(uchar sector,uint addr)
	{	
		uchar code  * p;
		p = 0x8000+(sector*512 + (addr)) - eep_addr_offset;
		return *p;
	}
		
	//-----------------------------------------------------------------//
	//函数名称： Eeprom_Page_Erase(uchar page)
	//函数功能： Eeprom page擦除
	//输入参数： uchar page 0~7
	//输出参数： 无
	//返 回 值： 无
	//-----------------------------------------------------------------//
	void Eeprom_Page_Erase(uchar page)
	{
		#ifdef IICS_EN
			#if ((IICS_EN == 1)) 
				IICCON &= ~0x01;               //IIC工作使能关闭
			#endif
		#endif
		#ifdef TRACEMODE
			#if ((TRACEMODE == 1)) 
				IICCON &= ~0x01;               //IIC工作使能关闭
			#endif
		#endif
				
		EA = 0;                            //关总中断；
		SPROG_ADDR_L = 0x00;
		SPROG_ADDR_H = 0x00;
				
		SPROG_ADDR_L = (page<<7)&0x80;
		SPROG_ADDR_H |= (page>>1)&0x03;    //选择page地址
				
		SPROG_CMD = 0x95;
				
		_nop_();
		_nop_();
		_nop_();
		_nop_();
				
		SPROG_CMD = 0x00;
		SPROG_ADDR_L = 0x00;
		SPROG_ADDR_H = 0x00;
		
		#ifdef IICS_EN
			#if ((IICS_EN == 1)) 
				IICCON |= 0x01;                //IIC工作使能
			#endif
		#endif
		#ifdef TRACEMODE
			#if ((TRACEMODE == 1)) 
				IICCON |= 0x01;                //IIC工作使能
			#endif
		#endif
		
		EA = 1;                            //开总中断
	}
		
	//-----------------------------------------------------------------//
	//函数名称： bit Eeprom_Page_Write_Word(uchar page,uint addr,uint write_word)
	//函数功能： Eeprom Page 写数据
	//输入参数： uchar page(0~7):选择页，uint addr:(0~63)；uint write_word：将要写入的数据;
	//输出参数： 无
	//返 回 值： 0:写成功；1：写失败；若返回1写失败，建议再次调用写操作
	//-----------------------------------------------------------------//	
	bit Eeprom_Page_Write_Word(uchar page,uint addr,uint write_word)
	{	
		bit Write_OK = 0;
				
		#ifdef IICS_EN
			#if ((IICS_EN == 1)) 
				IICCON &= ~0x01;               //IIC工作使能关闭
			#endif
		#endif
		#ifdef TRACEMODE
			#if ((TRACEMODE == 1)) 
				IICCON &= ~0x01;               //IIC工作使能关闭
			#endif
		#endif
				
		EA = 0;                            //关总中断；
		SPROG_ADDR_L = 0x00;
		SPROG_ADDR_H = 0x00;
				
		SPROG_ADDR_L = (page<<7)&0x80;
		SPROG_ADDR_H |= (page>>1)&0x03;    //选择page地址
					
		SPROG_ADDR_L |= (addr<<1)&0x7F;    //选择写地址
				
		SPROG_DATA = write_word>>8;        //准备写入的数据高八位
		SPROG_DATA = write_word;           //准备写入的数据低八位
				
		SPROG_CMD = 0x69;                  //第一次写命令		
		_nop_();
		_nop_();
		_nop_();
		_nop_();                           //完成第一次写操作
				

	//增加第二次写操作可增加写数据的抗干扰性和稳定性
	//	SPROG_CMD = 0x69;                //第二次写命令
	//	_nop_();
	//	_nop_();
	//	_nop_();
	//	_nop_();                         //完成第二次写操作
				
		SPROG_CMD = 0x00;

		SPROG_ADDR_L = 0x00;
		SPROG_ADDR_H = 0x00;
			
		#ifdef IICS_EN
			#if ((IICS_EN == 1)) 
				IICCON |= 0x01;                //IIC工作使能
			#endif
		#endif
		#ifdef TRACEMODE
			#if ((TRACEMODE == 1)) 
				IICCON |= 0x01;                //IIC工作使能
			#endif
		#endif
				
		if(Eeprom_Page_Read_Word(page,addr)== write_word)
		{
			Write_OK = 0;
		}
		else
		{
			Write_OK = 1;
		}
		
		EA = 1;                            //开总中断
		return Write_OK;
	}
		
	//-----------------------------------------------------------------//
	//函数名称： uint Eeprom_Page_Read_Word(uchar page,uint addr)
	//函数功能： Eeprom按照page读数据
	//输入参数： uchar page:0~7,选择page0~page7;uint addr(0~63)：读取page第addr 双字节;
	//输出参数： 无
	//返 回 值： 返回读page第addr 双字节 的内容；
	//-----------------------------------------------------------------//
	uint Eeprom_Page_Read_Word(uchar page,uint addr)
	{	
		uint code  * p;
		p = 0x8000 + (page*128 + (addr<<1)) - eep_addr_offset;
		return *p;
	}
			
	//-----------------------------------------------------------------//
	//函数名称： uint Eeprom_Page_Read_Byte(uchar page,uint addr)
	//函数功能： Eeprom按照page读数据
	//输入参数： uchar page:0~7,选择page0~page7;uint addr(0~127)：读取page第addr个字节;
	//输出参数： 无
	//返 回 值： 返回读page第addr个字节的内容；
	//-----------------------------------------------------------------//
	uchar Eeprom_Page_Read_Byte(uchar page,uint addr)
	{	
		uchar code  * p;
		p = 0x8000 + (page*128 + (addr)) - eep_addr_offset;
		return *p;
	}

#endif