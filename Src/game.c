#include <stdlib.h>
#include "game.h"
#include "gpio.h"
#include "systick.h"

#define ON_TIME 800
#define OFF_TIME 200
#define MAX_LEN 255

static const Pin_t StartButton = {GPIOX, 11}; //start button is SW4

typedef enum {TITLE, SHOW, REPEAT, END} State_t;

static State_t state = TITLE;
static Time_t timer;
static int seq[MAX_LEN];

static int length; //flashes in round
static int shown; //flash that is being shown
static int position; //player flash position
static int ledOn;
static int pressed;
static int armed;
static int score;
static uint16_t lastButtons;

static uint16_t Buttons(void) { //read buttons
	return (GPIO_PortInput(GPIOX) >> 8) & 0xFF;
}

static void StartGame(void) { //start new game
	srand((unsigned)TimeNow()); //random
	for (int i = 0; i < MAX_LEN; i++)
		seq[i] = rand() % 8; //choose random LED
	length = 1; //round 1 only 1 flash
	shown = -1; //nothing shown
	ledOn = 0;
	GPIO_PortOutput(GPIOX, 0);
	timer = TimeNow();
	state = SHOW; //show sequence
}

void Init_Game (void) {
	GPIO_PortEnable(GPIOX); //I/O expander on
	timer = TimeNow(); //start timer
}

void Task_Game (void) {
	uint16_t buttons = Buttons(); //button state
	uint16_t newPress; //button just pressed

	switch (state) {
	case TITLE:

		if (ledOn && TimePassedSince(timer) >= ON_TIME) { //LED ON, then oFF
			GPIO_PortOutput(GPIOX, 0);
			ledOn = 0;
			timer = TimeNow();
		}

		else if (!ledOn && TimePassedSince(timer) >= OFF_TIME) { //LED OFF, then random LED
			GPIO_PortOutput(GPIOX, 1 << (rand() % 8));
			ledOn = 1;
			timer = TimeNow();
		}

		if (GPIO_Input(StartButton) == HIGH) //SW1 pressed
			pressed = 1;
		else if (pressed) { //SW4 released
			pressed = 0;
			StartGame();
		}
		break;

	case SHOW:
		if (ledOn && TimePassedSince(timer) >= ON_TIME) { //turn off LED after some time
			GPIO_PortOutput(GPIOX, 0);
			ledOn = 0;
			timer = TimeNow();
		}
		else if (!ledOn && TimePassedSince(timer) >= OFF_TIME) { //otherwise next flash
			shown++;
			timer = TimeNow();
			if (shown >= length) { //players turn
				position = 0;
				lastButtons = buttons;
				state = REPEAT;
			}
			else { //next LED
				GPIO_PortOutput(GPIOX, 1 << seq[shown]);
				ledOn = 1;
			}
		}
		break;

	case REPEAT:
		GPIO_PortOutput(GPIOX, buttons); //LED lights up after button pressed
		newPress = buttons & ~lastButtons;
		lastButtons = buttons;
		if (newPress) {
			if (newPress == (1 << seq[position])) {
				position++; //next flash
				if (position == length) { //sequence is complete
					if (length == MAX_LEN) { //max reached, game is over
						score = length;
						armed = 0;
						pressed = 0;
						state = END;
					}
					else { //next round
						length++;
						shown = -1;
						ledOn = 0;
						GPIO_PortOutput(GPIOX, 0);
						timer = TimeNow();
						state = SHOW;
					}
				}
			}
			else { //wrong, game is over
				score = length - 1;
				armed = 0;
				pressed = 0;
				state = END;
			}
		}
		break;

	case END:
		GPIO_PortOutput(GPIOX, score); //game score in binary
		if (!buttons) {
			if (pressed) {
				pressed = 0;
				ledOn = 0;
				timer = TimeNow();
				state = TITLE;
			}
			armed = 1; //can accept new button press
		}
		else if (armed)
			pressed = 1;
		break;
	}
}
