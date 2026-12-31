# Changelog

## 0.6.0 - 2026-12-31
- Deep sleep: 30 seconds after the alert (or after a game, or after power-up with
  no press) the whole chip stops, and any button wakes it with an interrupt
- The press that wakes the card also counts: START begins a game right away
- Games after a deep sleep stay random although the clock was stopped
- A color button held for 30 seconds is turned off, so it cannot drain the battery
- Not tested on hardware yet

## 0.5.0 - 2026-12-31
- After losing, the correct sequence is shown once more, in about 3 seconds
- Not tested on hardware yet

## 0.4.0 - 2026-12-31
- The best score is kept in Flash and survives without a battery
- A new record plays a happy melody after the losing tone
- Holding START for 10 seconds erases the record
- The game now starts when START is released, not when it is pressed
- Not tested on hardware yet

## 0.3.0 - 2026-12-31
- The game: START begins, a new random color is added every round
- The sequence is shown faster from round 6 and again from round 14
- A mistake or 30 seconds without a press ends the game
- Presses made while the sequence is shown do not count
- Between games the color buttons still play freely
- Lights and sound moved from main.c to lights.c, the game is in game.c
- Not tested on hardware yet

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
- 1.0.0 - Full game working on the real card
