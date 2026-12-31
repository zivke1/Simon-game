# Changelog

## 0.2.0 - 2026-12-31
- Buttons with a 30 ms debounce: hold a color to light it and hear its tone
- Buttons are checked every 5 ms from the clock interrupt and sent to the main loop
  through a queue, so a press is not lost while the loop is busy
- The chip sleeps until a button is pressed or released (Sleep-on-Exit)
- 30 seconds after the last press: one "time is up" alert, then it waits quietly
- START runs the light and tone test, which also runs once at power-up
- Log over SWD (RTT): firmware version and every button press and release
- Not tested on hardware yet

## 0.1.0 - 2026-12-31
- CubeIDE project for the STM32G031F8P6
- Pins: 4 LEDs, 5 buttons with internal pull-up, buzzer on TIM14, SWD
- Light and tone test: each LED turns on with its own tone
- Not tested on hardware yet

## Planned
- 0.3.0 - Random sequence and the game itself
- 0.4.0 - Score and game-over sound
- 0.5.0 - Sleep mode to save the battery
- 1.0.0 - Full game working on the real card
