/*========================================================
File        : RCC_INTERFACE
Description : This file contain the declerations of RCC functions 
Author      : Kerolos Maged Amin Fekry
Date        : 9/2/2026
Github      : https://github.com/KerolosMaged
========================================================*/
#ifndef RCC_INTERFACE_H
#define RCC_INTERFACE_H

#include "../LIB/STD_TYPES_MATH.h"
#include "RCC_CONFGR.h"

uint32_t SYS_CLOCK_Value (void);

void RCC_VoidSysInit( RCC_CLK Copy_Clk);

void RCC_VoidStatusPeripheral_CLK(uint8_t BUS ,uint8_t Peripheral ,uint8_t Status);

void RCC_VoidStatusPeripheral_LPCLK(uint8_t BUS ,uint8_t Peripheral ,uint8_t Status);

void RCC_Void_Peripheral_RESET(uint8_t BUS ,uint8_t Peripheral );


#endif
