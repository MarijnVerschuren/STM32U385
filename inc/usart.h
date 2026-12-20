//
// Created by marijn on 11/10/26.
//

#ifndef STM32U385_USART_H
#define STM32U385_USART_H
#include "periph.h"
#include "GPIO.h"
#include "sys.h"



/*!<
 * types
 * */
//TODO:
// AF |A|B|C|D|E|F|G|H|
// 7  |x|x|x| | | | | |
// 8  | | | | | | | | |
typedef enum {
	USART_PIN_DISABLE =	0x00000000UL,
	// USART1
	USART1_CK_A8 =		0x780000E5UL,	USART1_TX_A9 =		0x790000E5UL,
	USART1_RX_A10 =		0x7A0000E5UL,	USART1_CTS_A11 =	0x7B0000E5UL,
	USART1_NSS_A11 =	0x7B0000E5UL,	USART1_RTS_A12 =	0x7C0000E5UL,
	USART1_DE_A12 =		0x7C0000E5UL,	USART1_RTS_B3 =		0x731000E5UL,
	USART1_DE_B3 =		0x731000E5UL,	USART1_CTS_B4 =		0x741000E5UL,
	USART1_NSS_B4 =		0x741000E5UL,	USART1_CK_B5 =		0x751000E5UL,
	USART1_TX_B6 =		0x761000E5UL,	USART1_RX_B7 =		0x771000E5UL,
	// USART3
	USART3_RX_A5 =		0x75000124UL,	USART3_CTS_A6 =		0x76000124UL,
	USART3_NSS_A6 =		0x76000124UL,	USART3_TX_A7 =		0x77000124UL,
	USART3_RTS_A15 =	0x7F000124UL,	USART3_DE_A15 =		0x7F000124UL,
	USART3_CK_B0 =		0x70100124UL,	USART3_RTS_B1 =		0x71100124UL,
	USART3_DE_B1 =		0x71100124UL,	USART3_TX_B10 =		0x7A100124UL,
	USART3_RX_B11 =		0x7B100124UL,	USART3_CK_B12 =		0x7C100124UL,
	USART3_CTS_B13 =	0x7D100124UL,	USART3_NSS_B13 =	0x7D100124UL,
	USART3_RTS_B14 =	0x7E100124UL,	USART3_DE_B14 =		0x7E100124UL,
	USART3_TX_C4 =		0x74200124UL,	USART3_RX_C5 =		0x75200124UL,
	USART3_TX_C10 =		0x7A200124UL,	USART3_RX_C11 =		0x7B200124UL,
	USART3_CK_C12 =		0x7C200124UL,
} USART_GPIO_t;


typedef enum {
	USART_OVERSAMPLING_16 =	0,
	USART_OVERSAMPLING_8 =	1,
} USART_OS_t;



/*!< init / enable / disable */
void enable_USART(USART_t* usart);
void disable_USART(USART_t* usart);
void reset_USART(USART_t* usart);	// TODO (just disables dev rn)
// UART mode
void fconfig_UART(USART_GPIO_t tx, USART_GPIO_t rx, uint32_t baud, USART_OS_t oversampling);
void config_UART(USART_GPIO_t tx, USART_GPIO_t rx, uint32_t baud);
// IRQ
// TODO
/*!< input / output */
uint32_t USART_write(USART_t* usart, const uint8_t* buffer, uint32_t size, uint32_t timeout);
uint32_t USART_read(USART_t* usart, uint8_t* buffer, uint32_t size, uint32_t timeout);
uint8_t USART_print(USART_t* usart, const char* str, uint32_t timeout);




#endif //STM32U385_USART_H
