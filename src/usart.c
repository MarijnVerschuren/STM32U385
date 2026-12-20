//
// Created by marijn on 11/10/26.
//

#include "usart.h"



/*!<
 * init / enable / disable
 * */
void disable_USART(USART_t* usart) {
	usart->CR1 &= ~0x1UL;
}
void enable_USART(USART_t* usart) {
	usart->CR1 |= 0x1UL;
}
void reset_USART(USART_t* usart) {
	disable_dev(usart);
}

void fconfig_UART(USART_GPIO_t tx, USART_GPIO_t rx, uint32_t baud, USART_OS_t oversampling) {
	// check / unpack arguments
	if (tx == USART_PIN_DISABLE && rx == USART_PIN_DISABLE) { return; }
	dev_pin_t *tx_pin = (dev_pin_t*)&tx, *rx_pin = (dev_pin_t*)&rx;
	USART_t* usart = id_to_dev(tx);
	if (usart != id_to_dev(rx)) { return; }
	// enable hardware
	if (tx != USART_PIN_DISABLE) {
		fconfig_GPIO(
			int_to_GPIO(tx_pin->port), tx_pin->pin,
			GPIO_alt_func | GPIO_high_speed | GPIO_no_pull | GPIO_push_pull,
			tx_pin->alt
		);
	} if (rx != USART_PIN_DISABLE) {
		fconfig_GPIO(
			int_to_GPIO(rx_pin->port), rx_pin->pin,
			GPIO_alt_func | GPIO_high_speed | GPIO_no_pull | GPIO_push_pull,
			rx_pin->alt
		);
	}
	enable_dev(usart);
	uint16_t usart_div = ((dev_ker_clk_freq(usart) + (baud >> 1)) / baud) << oversampling;
	// initialize the hardware
	usart->CR1 = (
		((rx != USART_PIN_DISABLE) << 2U)	|				/* RE (receiver enable)		*/
		((tx != USART_PIN_DISABLE) << 3U)	|				/* TE (transmitter enable)	*/
		((oversampling == USART_OVERSAMPLING_8) << 15U)		/* OVER8 (oversampling 8)	*/
	);
	usart->CR2 = 0;
	usart->CR3 = 0;
	usart->GTPR = 0;	// TODO: prescaler setting?
	usart->PRESC = 0;	// TODO: prescaler setting?
	usart->BRR = (
		(usart_div & 0xFFF0)				|
		((usart_div & 0x000F) >> oversampling)
	);
}

void config_UART(USART_GPIO_t tx, USART_GPIO_t rx, uint32_t baud) {
	fconfig_UART(tx, rx, baud, USART_OVERSAMPLING_16);
}




/*!<
 * input / output
 * */
uint32_t USART_write(USART_t* usart, const uint8_t* buffer, uint32_t size, uint32_t timeout) {
	uint64_t start = tick;
	for (uint32_t i = 0; i < size; i++) {
		while (!(usart->ISR & 0x00000080UL)) { if ( tick - start > timeout) { return i; } }
		usart->TDR = buffer[i];
	}
	while (!(usart->ISR & 0x00000040UL)) { if (tick - start > timeout) { return -1; } }
	return size;
}
uint32_t USART_read(USART_t* usart, uint8_t* buffer, uint32_t size, uint32_t timeout) {
	uint64_t start = tick;
	for (uint32_t i = 0; i < size; i++) {
		while (!(usart->ISR & 0x00000020UL)) { if ( tick - start > timeout) { return i; } }
		buffer[i] = usart->RDR;
	} return size;
}
uint8_t USART_print(USART_t* usart, const char* str, uint32_t timeout) {
	uint64_t start = tick;
	while (*str) {
		while (!(usart->ISR & 0x00000080UL)) { if (tick - start > timeout) { return -1; } }
		usart->TDR = *str++;
	}
	while (!(usart->ISR & 0x00000040UL)) { if (tick - start > timeout) { return -1; } }
	return 0;
}

