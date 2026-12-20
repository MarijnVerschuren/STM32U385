from re import finditer

text = """
typedef enum {
	USART_PIN_DISABLE =	0x00000000UL,
	// USART1
	USART1_CK_A8 =		0x78000045UL,	USART1_TX_A9 =		0x79000045UL,
	USART1_RX_A10 =		0x7A000045UL,	USART1_CTS_A11 =	0x7B000045UL,
	USART1_NSS_A11 =	0x7B000045UL,	USART1_RTS_A12 =	0x7C000045UL,
	USART1_DE_A12 =		0x7C000045UL,	USART1_RTS_B3 =		0x73100045UL,
	USART1_DE_B3 =		0x73100045UL,	USART1_CTS_B4 =		0x74100045UL,
	USART1_NSS_B4 =		0x74100045UL,	USART1_CK_B5 =		0x75100045UL,
	USART1_TX_B6 =		0x76100045UL,	USART1_RX_B7 =		0x77100045UL,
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
"""

translate = {
	"clk": {
		0: 0,
		1: 1,
		2: 2,
		3: 3,
		4: 4,
		5: 5,
		6: 6,
	},
	"dev": {
		4: 14,
		18:18
	}
}

def ifunc(id: str) -> tuple:
	id = int(id[2:-2], 16)
	return (
		((id >> 0) & 0xF),
		((id >> 4) & 0xFF),
		((id >> 12) & 0xFF),
		((id >> 20) & 0xF),
		((id >> 24) & 0xF),
		((id >> 28) & 0xF)
	)

def ofunc(data: tuple) -> str:
	if data == (0, 0, 0, 0, 0, 0): return "0x00000000UL"
	res = (
		((translate["clk"][data[0]] & 0xF) << 0)	|
		((translate["dev"][data[1]] & 0xFF) << 4)	|
		((data[2] & 0xFF) << 12)					|
		((data[3] & 0xF) << 20)						|
		((data[4] & 0xF) << 24)						|
		((data[5] & 0xF) << 28)
	)
	return f"{res:#0{10}x}UL".upper().replace("X", "x")


if __name__ == "__main__":
	tokens = [(i.start(), i.end()) for i in finditer("0x........UL", text)]
	for ts, te in tokens:
		text = text[:ts] + ofunc(ifunc(text[ts:te])) + text[te:]
	print(text)
