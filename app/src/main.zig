const mcu = @import("mcu");
const std = @import("std");

pub const panic = std.debug.no_panic;



/// key_scan_state:
/// - holds IO configuration of key grid
/// - implements the keyscan algorithm and statemachine
///
/// ODR: GPIO port connecting to the columns (grid input)
/// IDR: GPIO port connecting to the rows (grid output)
/// xsize: pin count  for (x = {i: IDR, o: ODR})
/// xoffs: pin offset for (x = {i: IDR, o: ODR})
/// callback: a function taking (column: u4, row_activation_msk: u16), returning void
///
/// NOTE: pins do need to be contiguous in the port registers
const key_scan_callback: type = *const fn(u4, u16) void;
const key_scan_state: type = struct {
	state: u5,	// state: (bits [5:1] output select, bit 0 active)
	IDR: *u32,	ODR: *u32,
	isize: u4,	ioffs: u5,
	osize: u4,	ooffs: u5,
	callback: key_scan_callback,

	pub fn init(
		IDR: *u32, ODR: *u32,
		@"isize": u4, osize: u4,
		ioffs: u5, ooffs: u5,
		callback: key_scan_callback
	) key_scan_state {
		return key_scan_state{
			.state = 0,
			.IDR = IDR,		.ODR = ODR,
			.isize = @"isize",	.ioffs = ioffs,
			.osize = osize,	.ooffs = ooffs,
			.callback = callback
		};
	}

	pub fn update(self: *key_scan_state) bool {
		const one: u32 = 0x1;
		const imsk: u32 = ((one << self.isize) - 1);
		const omsk: u32 = ((one << self.osize) - 1);

		if (self.state & 0x1 == 0x1) {	// currently active (input stabilized)
			const active: u32 = ((self.IDR.*) >> self.ioffs) & imsk;			// read input port
			(self.ODR.*) &= ~(omsk << self.ooffs);								// reset output port
			self.callback(@truncate(self.state >> 1), @truncate(active));		// process the mask
			self.state = ((self.state + 1) % (self.osize << 1));
			return self.state == 0;	// full cycle complete when 0 => return true
		}
		(self.ODR.*) |= one << (self.ooffs + (self.state >> 1));
		self.state += 1;
		return false;
	}
};




///////
// variables
//
const key_map: [4][3]u8 = .{
	[3]u8{'1', '2', '3'},
	[3]u8{'q', 'w', 'e'},
	[3]u8{'a', 's', 'd'},
	[3]u8{'z', 'x', 'c'}
};


fn process_bitmask(column: u4, activation_mask: u16) void {
	var amsk: u16 = activation_mask;
	var i: u4 = 0;

	while (amsk != 0) : (i += 1) {
		const active: bool = amsk & 0x1 == 0x1;
		amsk >>= 1;
		if (!active) { continue; }

		const key: u8 = key_map[i][column];
		//_ = key;
  		_ = mcu.USART_write(mcu.USART3, &key, 1, 10);
		// TODO
	}
}

var key_scan: key_scan_state = .init(
	&mcu.GPIOE.*.IDR, &mcu.GPIOD.*.ODR,
	4, 3, 1, 5, process_bitmask
);



///////
// IRQ
//
export fn EXTI0_handler() void {
    mcu.EXTI.*.FPR |= 0b1;
    asm volatile ("nop");
}

export fn TIM1_UP_handler() void {
	mcu.TIM1.*.SR &= 0xFFFFFFFE;
	_ = key_scan.update();
}



///////
// app
//
export fn main() noreturn {
    mcu.sys_init();
	// config LED
	mcu.config_GPIO(mcu.GPIOA, 15, mcu.GPIO_output | mcu.GPIO_open_drain);
	// config rotary SW
	mcu.config_EXTI_GPIO(mcu.GPIOA, 0, mcu.GPIO_pull_up, mcu.EXTI_FALLING | mcu.EXTI_IRQ);
	mcu.NVIC_set_IRQ_priority(mcu.EXTI0_IRQn, 0);
	mcu.NVIC_enable_IRQ(mcu.EXTI0_IRQn);
	// config grid GPIO
 	var i: u4 = 0;	while (i < 4) : (i += 1) { mcu.config_GPIO(mcu.GPIOE, i + 1, mcu.GPIO_input | mcu.GPIO_pull_down); }
 	i = 0; 			while (i < 3) : (i += 1) { mcu.config_GPIO(mcu.GPIOD, i + 5, mcu.GPIO_output | mcu.GPIO_no_pull); }
	// config TIM1
	mcu.config_TIM(mcu.TIM1, 0, 96*100);	// 1/100 MHz, 10KHz
	mcu.start_TIM_update_irq(mcu.TIM1);
	mcu.NVIC_set_IRQ_priority(mcu.TIM1_UP_IRQn, 1);
	mcu.NVIC_enable_IRQ(mcu.TIM1_UP_IRQn);
	// config uart
	mcu.config_UART(mcu.USART3_TX_B10, mcu.USART3_RX_C5, 115200);

	// start TIM1
	mcu.start_TIM(mcu.TIM1);
	mcu.enable_USART(mcu.USART3);

    while(true) {
		mcu.delay_ms(20);
		mcu.GPIO_toggle(mcu.GPIOA, 15);
		//_ = mcu.USART_print(mcu.USART3, "hello world!\n", 100);
	}
}