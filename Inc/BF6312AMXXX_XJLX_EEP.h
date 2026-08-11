#ifndef __BF6312AMXXX_XJLX_EEP_H__
#define __BF6312AMXXX_XJLX_EEP_H__

#define EEPROM_EN    0    // 1:使能编译，0:不使能编译

#if EEPROM_EN
	
#define EEPROM_ERASE_TIMER_SET(x)  		{SPROG_TIM &= (~0x1F);SPROG_TIM |= (0x1F&(x<<0));}//页擦除时间：(0~2:(1+2*x)+0.01(ms)),步进为2ms，建议设置5.01ms
#define EEPROM_WRITE_TIMER_SET(x)  		{SPROG_TIM &= (~0xE0);SPROG_TIM |= (0xE0&(x<<5));}//写时间 0：113.13us，其他：保留

extern void Eeprom_Init(void);

extern void Eeprom_Block_Erase(void);
extern bit 	Eeprom_Block_Write_Word(uint addr,uint write_word);
extern uint Eeprom_Block_Read_Word(uint addr);
extern uchar Eeprom_Block_Read_Byte(uint addr);

extern void Eeprom_Sector_Erase(uchar sector);
extern bit 	Eeprom_Sector_Write_Word(uchar sector,uint addr,uint write_word);
extern uint Eeprom_Sector_Read_Word(uchar sector,uint addr);
extern uchar Eeprom_Sector_Read_Byte(uchar sector,uint addr);

extern void Eeprom_Page_Erase(uchar);
extern bit 	Eeprom_Page_Write_Word(uchar page,uint addr,uint write_word);
extern uint Eeprom_Page_Read_Word(uchar page,uint addr);
extern uchar Eeprom_Page_Read_Byte(uchar page,uint addr);

#endif

#endif