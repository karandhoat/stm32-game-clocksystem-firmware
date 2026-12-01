#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include "clock.h"
#include "rtc.h"
#include "display.h"
#include "touchpad.h"

static char time[9] = "HH:MM:SS";
static char date[11] = "YYYY-MM-DD";
static uint32_t entry; //this is the touchpad entry`
static enum {SHOW, SETDATE, SETTIME} state;

//number entry of time and date
bool TimeDateEntry (char *td) {
	bool done;
	DisplayPrint(CLOCK, 1, entry ? "%u" : "", entry);
	done = TouchEntry(CLOCK, &entry);

	if (entry > 999999)
		entry /= 10;

	else if (done) {
		//converting to ASCIII
		td[7] = '0' + entry % 10; entry /= 10;
		td[6] = '0' + entry % 10; entry /= 10;
		td[4] = '0' + entry % 10; entry /= 10;
		td[3] = '0' + entry % 10; entry /= 10;
		td[1] = '0' + entry % 10; entry /= 10;
		td[0] = '0' + entry % 10;
		return true;
	}

	return false;
}

void Init_Clock (void) {
	RTC_Enable();
}

void Task_Clock (void) {
	switch (state) {

	case SHOW:
		//display
		RTC_GetTime(time);
		RTC_GetDate(date);
		DisplayPrint(CLOCK, 0, time);
		DisplayPrint(CLOCK, 1, date);
		switch (TouchInput(CLOCK)) {
		case 1: state = SETTIME; entry = 0; break;
		case 2: state = SETDATE; entry = 0; break;
		default: break;
		}

		break;
		case SETTIME:
			DisplayPrint(CLOCK, 0, "Set time: HHMMSS");
			if (TimeDateEntry(&time[0])) {
				RTC_SetTime(time);
				state = SHOW;
			}

			break;
		case SETDATE:
			DisplayPrint(CLOCK, 0, "Set date: YYMMDD");
			if (TimeDateEntry(&date[2])) {
				RTC_SetDate(date);
				state = SHOW;
			}
			break;
	}
}
