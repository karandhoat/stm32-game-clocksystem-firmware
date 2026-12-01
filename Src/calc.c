// Calculator app
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "calc.h"
#include "display.h"
#include "touchpad.h"

#define NMAX 10 // Maximum number of operands
static Press_t operation; // Selected operation
static Entry_t operand[NMAX]; // Numeric operands
static bool done; // Operand entry complete
static int count; // Count of operands received
static Entry_t result; // Calculation result
static Press_t subOperation; // this tracks 0:Add, 1:Sub, 2:Mul, 3:Div

static enum {MENU, PROMPT, SUBMENU, ENTRY_SIZE, ENTRY, RUN, SHOW, WAIT} state;
static uint32_t arraySize = 0;

uint32_t Increment(uint32_t n);
uint32_t Decrement(uint32_t n);
uint32_t GCD(uint32_t a, uint32_t b);
uint32_t Fibonacci(uint32_t n);
uint32_t Math4(uint32_t op, uint32_t a, uint32_t b);
void Sort(uint32_t *arr, uint32_t n);
uint32_t Average(uint32_t *arr, uint32_t n);
uint32_t Factorial(uint32_t n);

// Initialization
void Init_Calc (void) {
	DisplayEnable();
	TouchEnable();
}

// Runtime
void Task_Calc (void) {
	switch (state) {
	case MENU:
		// Prepare for a new operation
		operation = NONE;
		subOperation = NONE;
		for (int i = 0; i < NMAX; i++)
			operand[i] = 0;
		count = 0;
		result = 0;
		arraySize = 0;

		// Display menu
		DisplayPrint(CALC, 0, "1INC 2DEC 3OP 4GCD");
		DisplayPrint(CALC, 1, "5FIB 6! 7SRT 8AVG");

		state = PROMPT;
		break;

	case PROMPT:
		if (operation == NONE)
			operation = TouchInput(CALC);
		switch ((int)operation) {
		case 1: // Increment (INC)
		case 2: // Decrement (DEC)
		case 5: // Fibonacci (FIB)
		case 6: // Factorial (!)
			if (count == 1)
				state = RUN;
			else {
				DisplayPrint(CALC, 0, "Enter a number:");
				DisplayPrint(CALC, 1, "");
				state = ENTRY;
			}
			break;
		case 3: // Classic4Function (Add, Sub, Mul, Div) (OP)
			if (subOperation==NONE) {
				DisplayPrint(CALC, 0, "0:+ 1:- 2:* 3:/");
				DisplayPrint(CALC, 1, "");
				state = SUBMENU;
			} else if (count==2) {
				state = RUN;
			} else {
				DisplayPrint(CALC, 0, "Operand %d:", count + 1);
				DisplayPrint(CALC, 1, "");
				state = ENTRY;
			}
			break;
		case 4: // GCD (G)
			if (count==2)
				state=RUN;
			else {
				DisplayPrint(CALC, 0, "Operand %d:", count + 1);
				DisplayPrint(CALC, 1, "");
				state=ENTRY;
			}
			break;
		case 7: // Sort (Array) (SRT)
		case 8: // Average (Array) (AV)
			if (arraySize == 0 && count == 0) {
				DisplayPrint(CALC, 0, "Enter array size:");
				DisplayPrint(CALC, 1, "");
				state = ENTRY_SIZE;
			} else if (count == arraySize && arraySize > 0) {
				state = RUN;
			} else {
				DisplayPrint(CALC, 0, "Item %d of %u:", count + 1, arraySize);
				DisplayPrint(CALC, 1, "");
				state = ENTRY;
			}
			break;
		default:
			operation = NONE;
			break;
		}
		break;

	case SUBMENU:
		subOperation = TouchInput(CALC);
		if (subOperation >= 0 && subOperation <= 3) {
			state = PROMPT;
		} else if (subOperation != NONE) {
			subOperation = NONE;
		}
		break;

	case ENTRY_SIZE:
		done = TouchEntry(CALC, &arraySize);
		DisplayPrint(CALC, 1, "%u", arraySize);
		if (done) {
			if (arraySize > NMAX) arraySize = NMAX;
			if (arraySize == 0) arraySize = 1;
			count = 0;
			state = PROMPT;
		}
		break;

	case ENTRY:
		done = TouchEntry(CALC, &operand[count]);
		DisplayPrint(CALC, 1, "%u", operand[count]);
		if (done) {
			count++;
			state = PROMPT;
		}
		break;

	case RUN:
		DisplayPrint(CALC, 0, "Calculating...");
		DisplayPrint(CALC, 1, "");
		state = SHOW;
		switch ((int)operation) {
		case 1: result = Increment(operand[0]); break;
		case 2: result = Decrement(operand[0]); break;
		case 3: result = Math4((int)subOperation, operand[0], operand[1]); break;
		case 4: result = GCD(operand[0], operand[1]); break;
		case 5: result = Fibonacci(operand[0]); break;
		case 6: result = Factorial(operand[0]); break;
		case 7:
			Sort(operand, arraySize);
			result = operand[0];
			break;
		case 8:
			result = Average(operand, arraySize);
			break;
		default: break;
		}
		break;

	case SHOW:
		if (operation == 8) {
			DisplayPrint(CALC, 0, "Result:");
			DisplayPrint(CALC, 1, "%u.%u", result / 10, result % 10);
		} else if (operation == 7) {
			char buf1[32] = {0};
			char buf2[32] = {0};
			int off1 = 0, off2 = 0;
			for (int i = 0; i < arraySize; i++) {
				if (i < 5) {
					off1 += sprintf(buf1 + off1, "%u ", (unsigned int)operand[i]);
				} else {
					off2 += sprintf(buf2 + off2, "%u ", (unsigned int)operand[i]);
				}
			}

			if (arraySize > 5) {
				DisplayPrint(CALC, 0, "%s", buf1);
				DisplayPrint(CALC, 1, "%s", buf2);
			} else {
				DisplayPrint(CALC, 0, "Result:");
				DisplayPrint(CALC, 1, "%s", buf1);
			}
		} else {
			DisplayPrint(CALC, 0, "Result:");
			DisplayPrint(CALC, 1, "%u", result);
		}
		state = WAIT;
		break;

	case WAIT:
		if (TouchInput(CALC) != NONE)
			state = MENU;
		break;
	}
}
