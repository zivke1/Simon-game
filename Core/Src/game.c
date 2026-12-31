#include "main.h"
#include "game.h"
#include "buttons.h"
#include "lights.h"
#include "log.h"

#define MAX_ROUNDS      100
#define ANSWER_TIME_MS  30000   /* no press for this long: the game is lost */

static uint8_t sequence[MAX_ROUNDS];

/* ---- Random colors ---- */

static uint32_t randomState;

/* The moment the player released START is different every time. The clock stops
 * in deep sleep, so the state of the last game is mixed in as well */
static void randomStart(void)
{
  randomState = (randomState + HAL_GetTick()) * 2654435761u;

  if (randomState == 0)
  {
    randomState = 1;            /* xorshift gets stuck on 0 */
  }
}

/* xorshift: a tiny and fast random number generator */
static uint8_t randomColor(void)
{
  randomState ^= randomState << 13;
  randomState ^= randomState >> 17;
  randomState ^= randomState << 5;

  return (randomState >> 16) % COLOR_COUNT;
}

/* ---- One round ---- */

/* The longer the sequence, the faster it is shown */
static uint32_t colorTime(uint8_t length)
{
  if (length <= 5)
  {
    return 420;
  }
  if (length <= 13)
  {
    return 320;
  }
  return 220;
}

static void showSequence(uint8_t length, uint32_t onMs, uint32_t offMs)
{
  for (uint8_t i = 0; i < length; i++)
  {
    showColor(sequence[i], onMs);
    HAL_Delay(offMs);
  }
}

/* After losing: the correct order, quickly. The whole show takes about
 * 3 seconds, but a color never gets less than 130 ms or more than 400 ms */
static void showCorrectOrder(uint8_t length)
{
  uint32_t stepMs = 3000 / length;

  if (stepMs > 400)
  {
    stepMs = 400;
  }
  if (stepMs < 130)
  {
    stepMs = 130;
  }
  showSequence(length, stepMs * 3 / 4, stepMs / 4);
}

/* The player repeats the sequence. Returns false on a mistake or no answer */
static bool playerTurn(uint8_t length)
{
  uint8_t held = NO_COLOR;      /* the color that is lit right now */
  uint8_t step = 0;             /* how many correct presses so far */
  ButtonEvent event;

  /* Go on until all colors are correct and the last button is released */
  while (step < length || held != NO_COLOR)
  {
    if (!buttonsWaitEvent(&event, ANSWER_TIME_MS))
    {
      if (held != NO_COLOR)
      {
        colorOff(held);
      }
      logMessage("Time is up\n");
      timeUpAlert();
      return false;
    }

    if (event.button == BUTTON_START)
    {
      continue;                 /* START does nothing during a game */
    }

    if (!event.pressed)
    {
      if (event.button == held)
      {
        colorOff(held);
        held = NO_COLOR;
      }
      continue;
    }

    if (step == length)
    {
      continue;                 /* extra press after the last color */
    }

    /* A fast player may press the next color before releasing the last one */
    if (held != NO_COLOR)
    {
      colorOff(held);
      held = NO_COLOR;
    }

    if (event.button != sequence[step])
    {
      logMessage("Button %d  WRONG, expected %d\n", event.button + 1, sequence[step] + 1);
      errorSignal();
      return false;
    }

    logMessage("Button %d  OK\n", event.button + 1);
    colorOn(event.button);
    held = event.button;
    step++;
  }

  return true;
}

/* ---- The game ---- */

uint8_t gamePlay(void)
{
  uint8_t score = 0;

  randomStart();
  logMessage("Game start\n");

  while (score < MAX_ROUNDS)
  {
    uint8_t length = score + 1;

    sequence[score] = randomColor();
    logMessage("Round %d, new color %d\n", length, sequence[score] + 1);

    HAL_Delay(700);
    showSequence(length, colorTime(length), 100);

    buttonsClear();             /* presses made during the show do not count */

    if (!playerTurn(length))
    {
      HAL_Delay(700);
      showCorrectOrder(length);
      break;
    }
    score = length;
  }

  logMessage("Game over, score %d\n", score);
  return score;
}
