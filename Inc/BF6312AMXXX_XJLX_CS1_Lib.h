#ifndef __BF6312AMXXX_XJLX_CS1_LIB_H__
#define __BF6312AMXXX_XJLX_CS1_LIB_H__

/*[----------------------XXXX_TK.c-------------------------*/

extern unsigned char  code 	SNS[];
extern unsigned int  	xdata raw_data[];
extern unsigned int  	xdata base_line[];
extern unsigned int  	xdata pull_i_value[];


/*[----------------------XXXX_TK_Lib.c-------------------------*/
extern unsigned char xdata vth;
extern unsigned char xdata rb;
extern unsigned char xdata sns_index;
extern bit scan_one_wait;
extern bit ctk_adjust_done;
extern unsigned int  raw_data_tem;
extern bit prs_sw;
extern unsigned char xdata prs_init;
extern unsigned char code  ref_table[];
extern unsigned int scan_pull;
extern bit scan_one_done;
extern bit cs_scan_one_done ;

extern int xdata DiffCmp[][3];
extern unsigned char xdata base_line_reno_count;



void CTK_Set_Addr(unsigned char addr,unsigned char prs_sw,unsigned char prs,unsigned int i_rank);

/*[----------------------XXXX_CS_Lib.c-------------------------*/

extern unsigned char cs_num;

/**
* @fn void CTK_Scan_CS()
* @brief CS算法扫描设置
* @param 无
* @retval 无
*/
void CTK_Scan_CS();

/**
* @fn void CTK_CS_Deal(void)
* @brief CTK按键滤波处理
* @param 无
* @retval 无
*/
void CTK_CS_Deal(void);

/**
* @fn void CTK_Scan_CS()
* @brief CS算法扫描设置
* @param 无
* @retval 无
*/
void CTK_Scan_CS1();

/**
* @fn void CTK_CS_Deal(void)
* @brief CTK按键滤波处理
* @param 无
* @retval 无
*/
void CTK_CS_Deal1(void);

/*----------------------XXXX_CS_Lib.c-------------------------]*/


#endif

