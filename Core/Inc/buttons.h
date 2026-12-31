#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>
#include <stdbool.h>

/* Buttons 0..3 are the colors (SW1..SW4), button 4 is START */
#define BUTTON_START  4
#define BUTTON_COUNT  5

#define WAIT_FOREVER  0

typedef struct
{
  uint8_t button;   /* which button */
  bool pressed;     /* true = pressed, false = released */
} ButtonEvent;

/* Called by the 1 ms clock interrupt (SysTick_Handler) */
void buttonsTick(void);

/* Main loop: sleep until a button is pressed or released, or the time is up.
 * Returns false if the time is up. */
bool buttonsWaitEvent(ButtonEvent *event, uint32_t timeoutMs);

/* Main loop: call this right after a press. Sleeps until the button is released
 * (returns false) or until it was held for the given time (returns true) */
bool buttonsHeldFor(uint8_t button, uint32_t ms);

/* Main loop: stop the whole chip, the clock too, until any button is pressed.
 * That press then arrives in the queue as usual */
void buttonsDeepSleep(void);

/* Main loop: take the oldest event. Returns false if the queue is empty */
bool buttonsGetEvent(ButtonEvent *event);

/* Main loop: throw away everything that is waiting */
void buttonsClear(void);

#endif /* BUTTONS_H */
