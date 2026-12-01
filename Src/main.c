#include <stdio.h>
#include "systick.h"
#include "i2c.h"
#include "display.h"
#include "touchpad.h"
#include "alarm.h"
#include "calc.h"
#include "gpio.h"
#include "game.h"
#include "clock.h"

int main(void)
{
	ConfigureSysClk();

	Init_Alarm();
	Init_Calc();
	Init_Game();
	Init_Clock();

	StartSysTick();

	while(1) {
		Task_Alarm();
		Task_Calc();
		Task_Game();
		Task_Clock();

		UpdateIOExpanders();
		UpdateDisplay();
		ScanTouchpad();
		ServiceI2CRequests();

		WaitForSysTick();
	}
}
