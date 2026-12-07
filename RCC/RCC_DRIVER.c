/*========================================================
File        : RCC_INTERFACE
Description : This file contain the definetions of RCC functions and source file of GPIO
Author      : Kerolos Maged Amin Fekry
Date        : 9/2/2026
Github      : https://github.com/KerolosMaged
========================================================*/

/********** Include STD_TYPES_MATH file ***********/
#include "../LIB/STD_TYPES_MATH.h"
/*********** Include of RCC files  **********/
#include "RCC_CONFGR.h"
#include "RCC_INTERFACE.h"
#include "RCC_PRIVATE.h"







static uint32_t SYS_CLOCK = 0;      // reset state is HSI 16MHz

uint32_t SYS_CLOCK_Value (void){
    return SYS_CLOCK;
}

void RCC_VoidSysInit( RCC_CLK Copy_Clk){

    uint32_t Local_Timeout = 0;

    switch  (Copy_Clk){
        case RCC_HSE :            // HSE selection

            CLEAR_BIT(RCC_CR, HSEBYP);
            SET_BIT(RCC_CR, HSEON);

            /*------ Wait for HSE (with timeout) ------*/
            Local_Timeout = RCC_TIMEOUT;
            while((GET_BIT(RCC_CR,HSERDY)==0) && (Local_Timeout != 0)){ Local_Timeout--; }

            if(GET_BIT(RCC_CR,HSERDY)==0){
                CLEAR_BIT(RCC_CR, HSEON);          // HSE failed, stay on HSI
                break;
            }

            /*------ Select HSE as SYSCLK ------*/
            SET_BIT(RCC_CFGR,SW_0);
            CLEAR_BIT(RCC_CFGR, SW_1);

            /*------ Wait until HSE selected ------*/
            Local_Timeout = RCC_TIMEOUT;
            while(((RCC_CFGR & (0b11 << 2)) != (0b01 << 2)) && (Local_Timeout != 0)){ Local_Timeout--; }

            if((RCC_CFGR & (0b11 << 2)) != (0b01 << 2)){
                break;                              // switch failed
            }

            /*------ 25MHz : prescalers /1 , 0 wait state ------*/
            RCC_CFGR &= ~((0b1111 << 4) | (0b111 << 10) | (0b111 << 13));
            FLASH_ACR &= ~(0b111 << 0);

            SYS_CLOCK = 25000000UL;

        break;
        case RCC_HSI:            // HSI Selection

            SET_BIT(RCC_CR, HSION);

            /*------ Wait for HSI (with timeout) ------*/
            Local_Timeout = RCC_TIMEOUT;
            while((GET_BIT(RCC_CR,HSIRDY)==0) && (Local_Timeout != 0)){ Local_Timeout--; }

            if(GET_BIT(RCC_CR,HSIRDY)==0){
                break;
            }

            /*------ Select HSI as SYSCLK ------*/
            CLEAR_BIT(RCC_CFGR,SW_0);
            CLEAR_BIT(RCC_CFGR, SW_1);

            /*------ Wait until HSI selected ------*/
            Local_Timeout = RCC_TIMEOUT;
            while(((RCC_CFGR & (0b11 << 2)) != (0b00 << 2)) && (Local_Timeout != 0)){ Local_Timeout--; }

            if((RCC_CFGR & (0b11 << 2)) != (0b00 << 2)){
                break;
            }

            /*------ 16MHz : prescalers /1 , 0 wait state ------*/
            RCC_CFGR &= ~((0b1111 << 4) | (0b111 << 10) | (0b111 << 13));
            FLASH_ACR &= ~(0b111 << 0);

            SYS_CLOCK = 16000000UL;

        break;
        case RCC_PLL:             // PLL Selection

            /*------ If PLL is already SYSCLK, go back to HSI first ------*/
            if((RCC_CFGR & (0b11 << 2)) == (0b10 << 2)){
                SET_BIT(RCC_CR, HSION);
                while(GET_BIT(RCC_CR, HSIRDY)==0);
                CLEAR_BIT(RCC_CFGR,SW_0);
                CLEAR_BIT(RCC_CFGR, SW_1);
                while((RCC_CFGR & (0b11 << 2)) != (0b00 << 2));
            }

            /*------ Disable PLL (PLLCFGR is writable only when PLL is off) ------*/
            CLEAR_BIT(RCC_CR, PLL_ON);
            Local_Timeout = RCC_TIMEOUT;
            while((GET_BIT(RCC_CR , PLL_RDY)==1) && (Local_Timeout != 0)){ Local_Timeout--; }

            if(GET_BIT(RCC_CR , PLL_RDY)==1){
                break;
            }

            /*------ Enable HSE ------*/
            CLEAR_BIT(RCC_CR, HSEBYP);
            SET_BIT(RCC_CR , HSEON);

            Local_Timeout = RCC_TIMEOUT;
            while((GET_BIT(RCC_CR , HSERDY)==0) && (Local_Timeout != 0)){ Local_Timeout--; }

            if(GET_BIT(RCC_CR , HSERDY)==0){
                CLEAR_BIT(RCC_CR, HSEON);
                break;
            }

            /*------ Flash : 2 wait states + prefetch + caches (BEFORE 84MHz) ------*/
            FLASH_ACR &= ~(0b111 << 0);
            FLASH_ACR |=  (0b010 << 0);
            FLASH_ACR |=  (0b111 << 8);              // PRFTEN , ICEN , DCEN

            Local_Timeout = RCC_TIMEOUT;
            while(((FLASH_ACR & (0b111 << 0)) != 0b010) && (Local_Timeout != 0)){ Local_Timeout--; }

            if((FLASH_ACR & (0b111 << 0)) != 0b010){
                break;
            }

            /*------ Prescalers (BEFORE switching) : AHB /1 , APB1 /2 , APB2 /1 ------*/
            RCC_CFGR &= ~(0b1111 << 4);              // HPRE  = /1
            RCC_CFGR &= ~(0b111  << 10);
            RCC_CFGR |=  (0b100  << 10);             // PPRE1 = /2  -> 42MHz
            RCC_CFGR &= ~(0b111  << 13);             // PPRE2 = /1  -> 84MHz

            /*------ Configure PLL (read-modify-write) ------*/
            RCC_PLLCFGR &= ~(0b111111   << 0);       // clear PLLM
            RCC_PLLCFGR &= ~(0b111111111 << 6);      // clear PLLN
            RCC_PLLCFGR &= ~(0b11       << 16);      // clear PLLP
            RCC_PLLCFGR &= ~(0b1111     << 24);      // clear PLLQ

            RCC_PLLCFGR |= (PLLM << 0);
            RCC_PLLCFGR |= (PLLN << 6);

            /* PLLP = 4  ->  01 */
            RCC_PLLCFGR |= (0b01 << 16);

            /* HSE as PLL source */
            SET_BIT(RCC_PLLCFGR , PLLSRC);

            RCC_PLLCFGR |= (PLLQ << 24);

            /*------ Enable PLL ------*/
            SET_BIT(RCC_CR, PLL_ON);

            Local_Timeout = RCC_TIMEOUT;
            while((GET_BIT(RCC_CR , PLL_RDY)==0) && (Local_Timeout != 0)){ Local_Timeout--; }

            if(GET_BIT(RCC_CR , PLL_RDY)==0){
                CLEAR_BIT(RCC_CR, PLL_ON);
                break;
            }

            /*------ Select PLL as SYSCLK ------*/
            CLEAR_BIT(RCC_CFGR,SW_0);
            SET_BIT(RCC_CFGR, SW_1);

            /*------ Wait until PLL selected ------*/
            Local_Timeout = RCC_TIMEOUT;
            while(((RCC_CFGR & (0b11 << 2)) != (0b10 << 2)) && (Local_Timeout != 0)){ Local_Timeout--; }

            if((RCC_CFGR & (0b11 << 2)) != (0b10 << 2)){
                break;                              // switch failed
            }

            SYS_CLOCK = 84000000UL;

        break;

        default:
        break;



    }

}


void RCC_VoidStatusPeripheral_CLK(uint8_t BUS ,uint8_t Peripheral ,uint8_t Status){

    switch (Status)
    {
        case ENABLE :
                        switch(BUS)
                        {
                            case RCC_AHB1 :     SET_BIT(RCC_AHB1ENR,Peripheral);    break;
                            case RCC_AHB2 :     SET_BIT(RCC_AHB2ENR,Peripheral);    break;
                            case RCC_APB1 :     SET_BIT(RCC_APB1ENR,Peripheral);    break;
                            case RCC_APB2 :     SET_BIT(RCC_APB2ENR,Peripheral);    break;
                            default       :                                         break;
                        }
                                                                                    break;
        case DISABLE :
                        switch(BUS)
                        {
                            case RCC_AHB1 :     CLEAR_BIT(RCC_AHB1ENR,Peripheral);    break;
                            case RCC_AHB2 :     CLEAR_BIT(RCC_AHB2ENR,Peripheral);    break;
                            case RCC_APB1 :     CLEAR_BIT(RCC_APB1ENR,Peripheral);    break;
                            case RCC_APB2 :     CLEAR_BIT(RCC_APB2ENR,Peripheral);    break;
                            default       :                                           break;
                        }
                                                                                      break;
        default     :                                                                 break;
    }


}


void RCC_VoidStatusPeripheral_LPCLK(uint8_t BUS ,uint8_t Peripheral ,uint8_t Status){

    switch (Status)
    {
        case ENABLE :
                        switch(BUS)
                        {
                            case RCC_AHB1 :     SET_BIT(RCC_AHB1LPENR,Peripheral);    break;
                            case RCC_AHB2 :     SET_BIT(RCC_AHB2LPENR,Peripheral);    break;
                            case RCC_APB1 :     SET_BIT(RCC_APB1LPENR,Peripheral);    break;
                            case RCC_APB2 :     SET_BIT(RCC_APB2LPENR,Peripheral);    break;
                            default       :                                           break;
                        }
                                                                                      break;
        case DISABLE :
                        switch(BUS)
                        {
                            case RCC_AHB1 :     CLEAR_BIT(RCC_AHB1LPENR,Peripheral);    break;
                            case RCC_AHB2 :     CLEAR_BIT(RCC_AHB2LPENR,Peripheral);    break;
                            case RCC_APB1 :     CLEAR_BIT(RCC_APB1LPENR,Peripheral);    break;
                            case RCC_APB2 :     CLEAR_BIT(RCC_APB2LPENR,Peripheral);    break;
                            default       :                                             break;
                        }
                                                                                        break;

        default     :                                                                   break;
    }



}


void RCC_Void_Peripheral_RESET(uint8_t BUS ,uint8_t Peripheral ){

    switch(BUS)
    {
        case RCC_AHB1 :     SET_BIT(RCC_AHB1RSTR,Peripheral);   CLEAR_BIT(RCC_AHB1RSTR, Peripheral);    break;
        case RCC_AHB2 :     SET_BIT(RCC_AHB2RSTR,Peripheral);   CLEAR_BIT(RCC_AHB2RSTR, Peripheral);    break;
        case RCC_APB1 :     SET_BIT(RCC_APB1RSTR,Peripheral);   CLEAR_BIT(RCC_APB1RSTR, Peripheral);    break;
        case RCC_APB2 :     SET_BIT(RCC_APB2RSTR,Peripheral);   CLEAR_BIT(RCC_APB2RSTR, Peripheral);    break;
        default       :                                                                                 break;
    }

}