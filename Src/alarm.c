#include <stdio.h>
#include "alarm.h"
#include "systick.h"
#include "gpio.h"
#include "display.h"
#include "touchpad.h"

static enum {DISARMED, ARMED, TRIGGERED} state;

static void CallbackMotionDetect(void);
static void CallbackButtonPress(void);
static void CallbackButtonRelease(void);

static volatile Time_t buttonPressTime;
static volatile int motionDetected = 0;
static volatile int shortPressDetected = 0;

static Time_t lastToggle = 0;

static const Pin_t RedLED   = {GPIOA, 9};
static const Pin_t BlueLED  = {GPIOB, 7};
static const Pin_t GreenLED = {GPIOC, 7};
static const Pin_t Motion   = {GPIOB, 9};
static const Pin_t Button   = {GPIOB, 2};

void Init_Alarm (void) {
	GPIO_Enable(RedLED);
	GPIO_Mode(RedLED, OUTPUT);
	GPIO_Enable(BlueLED);
	GPIO_Mode(BlueLED, OUTPUT);
	GPIO_Enable(GreenLED);
	GPIO_Mode(GreenLED, OUTPUT);

	GPIO_Enable(Motion);
	GPIO_Mode(Motion, INPUT);
	GPIO_Callback(Motion, CallbackMotionDetect, RISE);

	GPIO_Enable(Button);
	GPIO_Mode(Button, INPUT);
	GPIO_Callback(Button, CallbackButtonPress, RISE);  // FIXED: Changed to RISE
	GPIO_Callback(Button, CallbackButtonRelease, FALL); // FIXED: Changed to FALL

	TouchEnable();
	DisplayEnable();
	DisplayColor(ALARM, WHITE);
	DisplayPrint(ALARM, 0, "DISARMED");

	state = DISARMED;
}

void Task_Alarm (void) {
	switch (state) {

	case DISARMED:

		GPIO_Output(RedLED, LOW);
		GPIO_Output(BlueLED, LOW);
		GPIO_Output(GreenLED, LOW);
		motionDetected = 0;

		if (shortPressDetected) {
			shortPressDetected = 0;

			GPIO_Output(BlueLED, HIGH);
			GPIO_Output(GreenLED, LOW);
			lastToggle = TimeNow();

			state = ARMED;
			printf("ARMED at time %u\n", TimeNow());

			DisplayColor(ALARM, YELLOW);
			DisplayPrint(ALARM, 0, "ARMED");
		}
		break;

	case ARMED:

		GPIO_Output(RedLED, LOW);
		shortPressDetected = 0;

		if (TimePassedSince(lastToggle) >= 1000) {
			GPIO_Toggle(BlueLED);
			GPIO_Toggle(GreenLED);
			lastToggle = TimeNow();
		}

		if (motionDetected) {
			motionDetected = 0;
			state = TRIGGERED;
			printf("TRIGGERED at time %u\n", TimeNow());

			DisplayColor(ALARM, RED);
			DisplayPrint(ALARM, 0, "TRIGGERED");
		}

		if (GPIO_Input(Button) && TimePassedSince(buttonPressTime) >= 3000) {
			shortPressDetected = 0;
			state = DISARMED;
			printf("DISARMED at time %u\n", TimeNow());

			DisplayColor(ALARM, WHITE);
			DisplayPrint(ALARM, 0, "DISARMED");
		}

		break;

	case TRIGGERED:

		GPIO_Output(RedLED, HIGH);
		GPIO_Output(BlueLED, LOW);
		GPIO_Output(GreenLED, LOW);
		motionDetected = 0;

		if (shortPressDetected) {
			shortPressDetected = 0;

			GPIO_Output(BlueLED, HIGH);
			GPIO_Output(GreenLED, LOW);
			lastToggle = TimeNow();

			state = ARMED;
			printf("ARMED at time %u\n", TimeNow());

			DisplayColor(ALARM, YELLOW);
			DisplayPrint(ALARM, 0, "ARMED");
		}

		if (GPIO_Input(Button) && TimePassedSince(buttonPressTime) >= 3000) {
			shortPressDetected = 0;
			state = DISARMED;
			printf("DISARMED at time %u\n", TimeNow());

			DisplayColor(ALARM, WHITE);
			DisplayPrint(ALARM, 0, "DISARMED");
		}
		break;
	}
}

void CallbackMotionDetect (void) {
	motionDetected = 1;
}

void CallbackButtonPress (void) {
	buttonPressTime = TimeNow();
}

void CallbackButtonRelease (void) {

	Time_t pressDuration = TimePassedSince(buttonPressTime);

	if (pressDuration < 2000) {
		shortPressDetected = 1;
	}

}
