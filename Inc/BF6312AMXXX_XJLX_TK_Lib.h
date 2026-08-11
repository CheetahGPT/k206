#ifndef __BF6312AMXXX_XJLX_TK_LIB_H__
#define __BF6312AMXXX_XJLX_TK_LIB_H__

/*[----------------------XXXX_TK.c-------------------------*/

extern unsigned int   code 	FTH[];
extern unsigned char  code 	SNS[];
extern unsigned int  	xdata raw_data[];
extern unsigned int  	xdata base_line[];
extern unsigned int  	xdata pre_raw_rawdata[];
extern unsigned int  	xdata pull_i_value[];

extern unsigned char 	xdata touch_confirm_count[];
extern unsigned char 	xdata touch_left_count[];

extern unsigned char xdata noise_reno_count[];
extern unsigned char xdata noise_class[];  //标记不同的噪声类型

extern unsigned int  	xdata wp_base_line[];
extern unsigned char 	xdata wp_p_nth_reno_count[];
extern unsigned char ctk_rb_adj;

/*----------------------XXXX_TK.c-------------------------]*/



/*[----------------------MCU_Init.c-------------------------*/
extern unsigned char xdata CFG_Rb;
/*----------------------MCU_Init.c-------------------------]*/


/*[----------------------XXXX_Timer.c-------------------------*/
	
/*----------------------XXXX_Timer.c-------------------------]*/


/*[----------------------XXXX_TK_Lib.c-------------------------*/

extern unsigned char xdata mode;								
extern unsigned char xdata sns_sum;
extern unsigned char xdata sns_index;
extern unsigned long xdata keys_flag;//bit0~bit31与SCAN_XX对应,bit0对应SCAN_00	
extern unsigned int  xdata ctk_soft_reset_count;
extern unsigned int  tk_longkey_count_max;
extern unsigned int  xdata long_key_clear_count;
extern unsigned char tk_comfirm_count_max;
extern unsigned char tk_left_count_max;
extern unsigned char p_noise_count_max;
extern unsigned char n_noise_count_max;
extern unsigned char p0_noise_count_max;
extern unsigned char n0_noise_count_max;


extern unsigned char  tk_eot;
extern unsigned char  fth_rate;
extern unsigned char  nth_rate;
extern unsigned char  fth_hy_rate;
extern unsigned char  n_nth_rate ;
extern unsigned char  under_nn_noise_count_max;

extern bit tk_reno_sw;

extern unsigned char  trace_sel;
extern bit scan_one_done;
extern bit scan_one_wait;	
extern bit ctk_adjust_sw;
extern bit ctk_adjust_done;	
															
extern unsigned int  raw_data_tem;

extern bit prs_sw;
extern unsigned char xdata prs_init;
extern unsigned char code  ref_table[];
extern unsigned char code  rb_table[];
extern unsigned char xdata reso;
extern unsigned char xdata vth;
extern unsigned char xdata rb;


extern unsigned char xdata multi_key_clr_num;
extern unsigned char xdata multi_key_count;
extern unsigned char xdata multi_key_rst_count;

extern bit cs_sw;
extern bit wp_flag;
extern unsigned char 	xdata wp_confirm_count_max;
extern unsigned char 	xdata wp_left_count_max;
extern unsigned char 	xdata wp_key_num;
extern unsigned char 	xdata wp_key_num_max;
extern unsigned char 	xdata wp_nth_rate;
extern unsigned int 	xdata wp_nth_count_max;
extern unsigned char 	xdata wp_rate;
extern unsigned char 	xdata wp_fth_rate;
extern unsigned long 	xdata wp_keyflag;

extern bit cs_scan_one_done ;
extern unsigned char xdata base_line_reno_count;
extern unsigned int scan_pull;

/**
* @fn void CTK_Scan_One(void)
* @brief CTK按键扫描一次
* @param 无
* @retval 无
*/
void CTK_Scan_One(void);

/**
* @fn void CTK_Trace_Mode(void)
* @brief 调试数据选择
* @param 无
* @retval 无
*/
void CTK_Trace_Mode(void);

/**
* @fn void CTK_RawData_Set()
* @brief 设置raw_data值和base_line的值
* @param 无
* @retval 无
*/
void CTK_RawData_Set();


void CTK_Set_Addr(unsigned char addr,unsigned char prs_sw,unsigned char prs,unsigned int i_rank);

/**
* @fn void CTK_Adjust(unsigned int adj_line)
* @brief PUIV自适应
* @param unsigned int adj_line：自适应目标线
* @retval 无
*/
void CTK_Adjust(unsigned int adj_line);

/**
* @fn void CTK_MultiKey_Deal(void)
* @brief CTK多按键处理
* @param 无
* @retval 无
*/
void CTK_MultiKey_Deal(void);

/**
* @fn void CTK_WP_Deal(void)
* @brief CTK按键防水处理
* @param 无
* @retval 无
*/
void CTK_WP_Deal(void);

/**
* @fn void CTK_TK_Deal(void)
* @brief CTK按键标记处理
* @param 无
* @retval 无
*/
void CTK_TK_Deal(void);


/**
* @fn void CTK_ANTI_Interference(void)
* @brief CTK抗干扰使能
* @param 无
* @retval 无
*/
void CTK_EN_ANTI_Interference(unsigned int select);

/**
* @fn void CTK_SMOOTH_ALG(void)
* @brief CTK平滑算法
* @param 无
* @retval 无
*/
void CTK_SMOOTH_ALG(unsigned int raw_pro);
/*----------------------XXXX_TK_Lib.c-------------------------]*/

#endif  