#include "main.h"
#include "buttons.h"

#define SAMPLE_MS       5    /* check the buttons every 5 ms */
#define STABLE_SAMPLES  6    /* 6 x 5 ms = 30 ms without bouncing */
#define QUEUE_SIZE      16

typedef struct
{
  GPIO_TypeDef *port;
  uint16_t pin;
} ButtonPin;

static const ButtonPin buttonPins[BUTTON_COUNT] =
{
  {SW1_GPIO_Port, SW1_Pin},
  {SW2_GPIO_Port, SW2_Pin},
  {SW3_GPIO_Port, SW3_Pin},
  {SW4_GPIO_Port, SW4_Pin},
  {START_GPIO_Port, START_Pin}
};

static bool isDown[BUTTON_COUNT];            /* the filtered state */
static uint8_t stableCount[BUTTON_COUNT];

static ButtonEvent queue[QUEUE_SIZE];
static volatile uint8_t head = 0;            /* next place to write (interrupt) */
static volatile uint8_t tail = 0;            /* next place to read (main loop) */

static volatile uint32_t msLeft = 0;         /* waiting time left, 0 = no limit */

static void addEvent(uint8_t button, bool pressed)
{
  uint8_t next = (head + 1) % QUEUE_SIZE;

  if (next != tail)                          /* drop the event if the queue is full */
  {
    queue[head].button = button;
    queue[head].pressed = pressed;
    __DMB();                                 /* event first, then the position */
    head = next;
    HAL_PWR_DisableSleepOnExit();            /* wake the main loop */
  }
}

void buttonsTick(void)
{
  static uint8_t ms = 0;

  if (msLeft > 0 && --msLeft == 0)
  {
    HAL_PWR_DisableSleepOnExit();            /* time is up: wake the main loop */
  }

  if (++ms < SAMPLE_MS)
  {
    return;
  }
  ms = 0;

  for (uint8_t i = 0; i < BUTTON_COUNT; i++)
  {
    /* Pull-up: a pressed button connects the pin to GND and reads 0 */
    bool reading = HAL_GPIO_ReadPin(buttonPins[i].port, buttonPins[i].pin) == GPIO_PIN_RESET;

    if (reading == isDown[i])
    {
      stableCount[i] = 0;                    /* no change, or it bounced back */
    }
    else if (++stableCount[i] >= STABLE_SAMPLES)
    {
      isDown[i] = reading;
      stableCount[i] = 0;
      addEvent(i, reading);
    }
  }
}

bool buttonsGetEvent(ButtonEvent *event)
{
  if (tail == head)
  {
    return false;
  }

  *event = queue[tail];
  __DMB();
  tail = (tail + 1) % QUEUE_SIZE;
  return true;
}

/* While we wait, the clock interrupt keeps checking the buttons, but the chip
 * goes back to sleep after each check without returning here (Sleep-on-Exit).
 * A new event or the end of the time turns that off, and only then does the
 * main loop continue. */
bool buttonsWaitEvent(ButtonEvent *event, uint32_t timeoutMs)
{
  msLeft = timeoutMs;

  while (!buttonsGetEvent(event))
  {
    if (timeoutMs != WAIT_FOREVER && msLeft == 0)
    {
      return false;
    }

    /* Nothing may happen between this check and going to sleep, or we would
     * sleep with an event still waiting in the queue */
    __disable_irq();
    if (tail == head && (timeoutMs == WAIT_FOREVER || msLeft > 0))
    {
      HAL_PWR_EnableSleepOnExit();
    }
    __enable_irq();

    __WFI();
  }

  msLeft = 0;
  return true;
}

bool buttonsHeldFor(uint8_t button, uint32_t ms)
{
  uint32_t start = HAL_GetTick();
  uint32_t passed = 0;
  ButtonEvent event;

  while (passed < ms)
  {
    if (!buttonsWaitEvent(&event, ms - passed))
    {
      return true;
    }
    if (event.button == button && !event.pressed)
    {
      return false;
    }
    passed = HAL_GetTick() - start;          /* another button: keep waiting */
  }
  return true;
}

void buttonsClear(void)
{
  tail = head;
}
