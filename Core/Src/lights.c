#include "main.h"
#include "lights.h"

#define ALERT_TONE  600   /* Hz */
#define ERROR_TONE  400
#define FINAL_TONE  2637
#define ALL_LEDS    (LED1_Pin | LED2_Pin | LED3_Pin | LED4_Pin)

extern TIM_HandleTypeDef htim14;   /* the buzzer timer, set up in main.c */

/* One entry per color: index 0 = LED1 ... index 3 = LED4 */
static const uint16_t ledPins[COLOR_COUNT] = {LED1_Pin, LED2_Pin, LED3_Pin, LED4_Pin};
static const uint16_t tones[COLOR_COUNT]   = {1047, 1319, 1568, 2093};   /* Hz */

/* Start a tone. TIM14 counts 1,000,000 ticks per second,
   so one sound cycle lasts 1,000,000 / freq ticks. */
static void playTone(uint16_t freq)
{
  uint32_t period = 1000000 / freq;

  __HAL_TIM_SET_AUTORELOAD(&htim14, period - 1);
  __HAL_TIM_SET_COMPARE(&htim14, TIM_CHANNEL_1, period / 2);
  __HAL_TIM_SET_COUNTER(&htim14, 0);
  HAL_TIM_PWM_Start(&htim14, TIM_CHANNEL_1);
}

static void stopTone(void)
{
  HAL_TIM_PWM_Stop(&htim14, TIM_CHANNEL_1);
}

void colorOn(uint8_t color)
{
  HAL_GPIO_WritePin(GPIOA, ledPins[color], GPIO_PIN_SET);
  playTone(tones[color]);
}

void colorOff(uint8_t color)
{
  stopTone();
  HAL_GPIO_WritePin(GPIOA, ledPins[color], GPIO_PIN_RESET);
}

/* Light one color and play its tone for the given time */
void showColor(uint8_t color, uint32_t ms)
{
  colorOn(color);
  HAL_Delay(ms);
  colorOff(color);
}

/* All four colors, one after the other: a quick test of the card */
void lightShow(void)
{
  for (uint8_t i = 0; i < COLOR_COUNT; i++)
  {
    showColor(i, 400);
    HAL_Delay(100);
  }
}

/* All LEDs blink twice with a low tone: the time is up */
void timeUpAlert(void)
{
  for (uint8_t i = 0; i < 2; i++)
  {
    HAL_GPIO_WritePin(GPIOA, ALL_LEDS, GPIO_PIN_SET);
    playTone(ALERT_TONE);
    HAL_Delay(250);
    stopTone();
    HAL_GPIO_WritePin(GPIOA, ALL_LEDS, GPIO_PIN_RESET);
    HAL_Delay(150);
  }
}

/* All LEDs on with one long low tone: a mistake */
void errorSignal(void)
{
  HAL_GPIO_WritePin(GPIOA, ALL_LEDS, GPIO_PIN_SET);
  playTone(ERROR_TONE);
  HAL_Delay(900);
  stopTone();
  HAL_GPIO_WritePin(GPIOA, ALL_LEDS, GPIO_PIN_RESET);
}

/* A happy melody: the colors run up twice and end together on a high tone */
void recordSignal(void)
{
  for (uint8_t i = 0; i < 2 * COLOR_COUNT; i++)
  {
    showColor(i % COLOR_COUNT, 110);
    HAL_Delay(20);
  }

  HAL_GPIO_WritePin(GPIOA, ALL_LEDS, GPIO_PIN_SET);
  playTone(FINAL_TONE);
  HAL_Delay(700);
  stopTone();
  HAL_GPIO_WritePin(GPIOA, ALL_LEDS, GPIO_PIN_RESET);
}

/* The tones go down from the last color to the first */
void resetSignal(void)
{
  for (uint8_t i = COLOR_COUNT; i > 0; i--)
  {
    showColor(i - 1, 250);
  }
}
