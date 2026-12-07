/*========================================================
File        : TIMERS_INTERFACE
Description : This file contain the declerations of TIMERS functions 
Author      : Kerolos Maged Amin Fekry
Date        : 9/2/2026
Github      : https://github.com/KerolosMaged
========================================================*/

#ifndef TIMERS_INTERFACE_H
#define TIMERS_INTERFACE_H

#include "TIMERS_CONFGR.h"
#include "TIMERS_PRIVATE.h"


/*===============================================================================================*/
/*===================== TIMER initalization for timer name and clock from rcc ===================*/
/*===============================================================================================*/

void TIMERs_VoidInit(TIMX_t TIMx);

/*================== TIMER Break Function from pin ================*/

void TIMERs_Break_Pin(volatile TIMx_n *TIMx,T_Polarity Copy_Polarity);

/*================= TIMER Break Function Software ================*/

void TIMERs_Break_SW(volatile TIMx_n *TIMx);

/*================== TIMER Break INTERRUPT Software ================*/

void TIMERs_Break_IT_Enable(volatile TIMx_n *TIMx); 

/*================== TIMER Break Reload Software ================*/

void TIMERs_Break_AOE_Enable(volatile TIMx_n *TIMx);

/*================== TIMER Clearing signal ================*/

void TIMERs_Clear(volatile TIMx_n *TIMx, TRI_Polarity Copy_Polarity);

/*============================================================================*/
/*========================= Timer counter setting ============================*/
/*============================================================================*/
/*===================== Set counter setting ==================*/
void TIMERs_Set_Counter(volatile TIMx_n *TIMx , DIRx Copy_DIR , CNS_MODE Copy_Mode , uint32_t Copy_PSC , uint32_t Copy_ARR );

/*================== Delay mille seconed ===========*/

void TIMERs_VoidDelay_ms(volatile TIMx_n *TIMx, uint32_t Copy_ms);

/*================== Delay micro seconed ===========*/

void TIMERs_VoidDelay_us(volatile TIMx_n *TIMx, uint32_t Copy_us);

/*============================================================================================================*/
/*======================================== [ compare / Capture Mode ] ========================================*/
/*============================================================================================================*/

/*---------------------------- INPUT MODE Functions ---------------------------------*/

/*========= TIMERs Input Capture mode initialization ========*/
void TIMERs_InputCaptureInit(volatile TIMx_n *TIMx,T_CH Copy_CH,C_PSC Copy_psc,T_Edge Copy_Edge);

/*========= Get TIMERs Input Capture mode value ========*/
uint32_t TIMERs_IC_GetValue(volatile TIMx_n *TIMx,T_CH Copy_CH);

/*--------------------------- OUTPUT MODE Functions ----------------------------*/

/*========= TIMERs Output Compare mode initialization ========*/
void TIMERs_OutputCompareMode(volatile TIMx_n *TIMx,T_CH Copy_CH,OUTPUT_STATUS Copy_Status,T_Polarity Copy_Polarity,T_PR Copy_PRE ,uint32_t Copy_ARR,uint32_t Copy_CCR );



/*==============================================================================================*/
/*======================================== [ PWM Mode ] ========================================*/
/*==============================================================================================*/



/*-----------------------------------------------------------------------------------*/
/*---------------------------- INPUT MODE Functions ---------------------------------*/
/*-----------------------------------------------------------------------------------*/

/*========= TIMERs Input PWM mode  ========*/

/* 
....... There are EQUs for timming in i/p_pwm .....

Period = CCR1
Ton    = CCR2

Frequency = Timer_CLK / Period
Duty      = (Ton * 100.0) / Period

....................................................
*/

void TIMERs_InputPWM(volatile TIMx_n *TIMx,T_CH Copy_CH1,T_CH Copy_CH2,C_PSC Copy_psc);

/*-------------------- Read Input PWM mode values --------------------*/

PWM_RESULTS TIMERs_ReadPWM(volatile TIMx_n *TIMx,C_PSC Copy_psc);

/*------------------------------------------------------------------------------*/
/*--------------------------- OUTPUT MODE Functions ----------------------------*/
/*------------------------------------------------------------------------------*/

/* 
....... There are EQUs for timming in O /p_pwm .....

Frequency = ARR
Duty      = CCR

Duty % = CCR/ARR *100
Tperiod = (ARR+1)*Tclk
Ton = CCR * Tclk
Toff = Tperiod - Ton

....................................................
*/

/*------------------ Advanced Timer Output PWM Setting ------------------*/

void TIMERs_SetPWM_AD(volatile TIMx_n *TIMx,T_CH Copy_CH,OUTPUT_STATUS Copy_Status,T_Polarity Copy_Polarity, DIRx Copy_DIR ,C_PSC Copy_psc,T_PR Copy_PRE ,uint32_t Copy_ARR,uint32_t Copy_CCR);
/*------------------ Set Freq ------------------*/

void TIMERs_PWM_SetFreq(volatile TIMx_n *TIMx,uint32_t Copy_Freq);

/*------------------ Set Duty ------------------*/

void TIMERs_PWM_SetDuty(volatile TIMx_n *TIMx,T_CH Copy_CH,uint32_t Copy_Duty);

/*------------------ defualt Timer Output PWM Setting ------------------*/

/*!!!!!!!!!!!!!!!! u should to know that when u use this u should set duty and freq !!!!!!!!!!!!!!! */

void TIMERs_SetPWM(volatile TIMx_n *TIMx,T_CH Copy_CH,OUTPUT_STATUS Copy_Status);

/*==========================================================================================*/



/*=============================================================*/
/*==================== One pulse mode =========================*/
/*=============================================================*/

/*================ Initialization of OPM mode  ================*/

void TIMERs_OPM_Init(volatile TIMx_n *TIMx, T_CH Copy_CH, M_OPM Copy_mode );

/*================ Setting of OPM mode  ================*/

void TIMERs_OPM_Set(volatile TIMx_n *TIMx,T_CH Copy_CH, T_Polarity Copy_Polarity,DIRx Copy_DIR,uint32_t t_DELAY, uint32_t t_PULSE);


/*=====================================================================================================================*/
/*=============================================== Advanced Timers TIM1 ================================================*/
/*=====================================================================================================================*/


/*==================== Complementry & Dead time =========================*/

void TIMER_1_Com_DT_Set(volatile TIMx_n *TIMx,T_CH Copy_CH,T_Polarity Copy_Polarity,f32 Copy_DT);

/*=========================== Timer 6 step PWM ==========================*/

void TIMER1_6_Step_PWM(f32 Copy_DT1, f32 Copy_DT2, f32 Copy_DT3, uint32_t Copy_Freq); 







#endif
