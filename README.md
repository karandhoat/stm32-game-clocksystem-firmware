# STM32L5 Bare-Metal Multitasking Firmware

Bare-metal C and ARM Assembly firmware for the **STM32L552ZETxQ** (ARM Cortex-M33) microcontroller. Built without an RTOS, the system runs four concurrent interactive applications—a motion-activated security alarm, a multi-function calculator, a real-time clock, and a memory sequence game—using a deterministic SysTick-synchronized cooperative superloop and non-blocking finite state machines (FSMs).

---

## System Architecture

Instead of blocking delays (`delay()`), every application is structured as a non-blocking state machine that executes one step per SysTick cycle (`WaitForSysTick()`), allowing all four apps and peripheral services to run concurrently:

```text
main()
 ├── ConfigureSysClk() & Peripheral / App Initialization
 └── while (1) Superloop
      ├── Task_Alarm()        # Motion & button FSM (interrupt-driven)
      ├── Task_Calc()         # Multi-function calculator FSM + ASM math
      ├── Task_Game()         # 8-LED Simon-style memory game FSM
      ├── Task_Clock()        # Hardware RTC display & configuration FSM
      ├── Peripheral Services # UpdateIOExpanders, UpdateDisplay, ScanTouchpad, ServiceI2CRequests
      └── WaitForSysTick()    # Deterministic tick synchronization
```

### Key Technical Highlights
* **Non-Blocking Cooperative Scheduling:** All UI updates, LED blinking, button debouncing, and timing intervals rely on `TimeNow()` and `TimePassedSince()` rather than busy-wait loops.
* **Interrupt-Driven I/O:** GPIO rising/falling edge callbacks capture motion sensor triggers and button press durations asynchronously, communicating safely with the main loop via `volatile` state flags.
* **C-to-Assembly Integration:** The calculator offloads core math and array operations (`GCD`, `Fibonacci`, `Factorial`, `Math4`, `Sort`, `Average`) to external ARM Assembly routines.
* **Hardware Peripheral Integration:** Interfaces with on-chip GPIO, SysTick, I2C, and RTC peripherals alongside an external LCD display, capacitive touchpad, and I/O expander.

---

## Applications

| Module | Files | Description |
| :--- | :--- | :--- |
| **Security Alarm** | `alarm.c`, `alarm.h` | 3-state FSM (`DISARMED`, `ARMED`, `TRIGGERED`) using a motion sensor and pushbutton interrupts. Short press (<2s) arms the system; 3s hold disarms it. Drives RGB status LEDs and LCD backlight colors. |
| **Calculator** | `calc.c`, `calc.h` | 8-state FSM supporting Increment, Decrement, 4-function arithmetic (`+`, `-`, `*`, `/`), GCD, Fibonacci, Factorial, Array Sort, and Array Average (up to 10 operands) via capacitive touchpad input. |
| **Real-Time Clock** | `clock.c`, `clock.h`, `rtc.h` | 3-state FSM (`SHOW`, `SETTIME`, `SETDATE`) that reads and formats live `HH:MM:SS` time and `YYYY-MM-DD` date from the hardware RTC, with 6-digit touchpad entry for reconfiguration. |
| **Memory Game** | `game.c`, `game.h` | 4-state FSM (`TITLE`, `SHOW`, `REPEAT`, `END`) running on an 8-LED / 8-button I/O expander. Generates random sequences up to length 255, edge-detects player input, and outputs the final score in binary on the LEDs. |

---

## Repository Structure

```text
.
├── Src/                     # Application state machines, main loop, and Assembly math routines
├── Inc/                     # Module headers (alarm.h, calc.h, clock.h, game.h, rtc.h)
├── Drivers/                 # Low-level peripheral drivers and board support files
├── Startup/                 # ARM Cortex-M33 startup assembly (startup_stm32l552zetxq.s)
├── STM32L552ZETXQ_FLASH.ld  # Flash linker script
└── STM32L552ZETXQ_RAM.ld    # RAM linker script
```

---

## Build & Flash

1. Open **STM32CubeIDE** and select **File > Open Projects from File System...**
2. Choose the root directory of this repository and import the project.
3. Connect an **STM32L552ZETxQ** board (e.g., NUCLEO-L552ZE-Q) via ST-LINK.
4. Build the project (**Project > Build All**) and flash via **Run > Run**.