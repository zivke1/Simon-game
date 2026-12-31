/* Log over SWD, using the SEGGER RTT memory layout.
 *
 * We only write text into RAM. OpenOCD on the Raspberry Pi searches the RAM
 * for the text "SEGGER RTT", finds the buffer and copies out what is new.
 */
#include "main.h"
#include "log.h"

#if LOG_ENABLED

#include <stdarg.h>
#include <stdio.h>

#define LOG_BUFFER_SIZE  1024   /* RAM that holds text waiting to be read */
#define LOG_LINE_MAX     80     /* longest single message */

typedef struct
{
  const char *name;
  char *buffer;
  uint32_t size;
  volatile uint32_t writePos;   /* moved by us */
  volatile uint32_t readPos;    /* moved by OpenOCD */
  uint32_t flags;
} LogChannel;

typedef struct
{
  char id[16];
  int32_t upChannels;           /* chip -> computer */
  int32_t downChannels;         /* computer -> chip, not used */
  LogChannel up;
} LogControl;

static char logBuffer[LOG_BUFFER_SIZE];

static LogControl logControl =
{
  .id = "SEGGER RTT",
  .upChannels = 1,
  .downChannels = 0,
  .up = {"Log", logBuffer, LOG_BUFFER_SIZE, 0, 0, 0}
};

void logMessage(const char *format, ...)
{
  char line[LOG_LINE_MAX];
  va_list args;

  va_start(args, format);
  int length = vsnprintf(line, sizeof(line), format, args);
  va_end(args);

  if (length < 0)
  {
    return;
  }
  if (length > LOG_LINE_MAX - 1)
  {
    length = LOG_LINE_MAX - 1;  /* the message was cut */
  }

  uint32_t write = logControl.up.writePos;
  uint32_t read = logControl.up.readPos;
  uint32_t used = (write + LOG_BUFFER_SIZE - read) % LOG_BUFFER_SIZE;
  uint32_t space = LOG_BUFFER_SIZE - 1 - used;

  if ((uint32_t)length > space)
  {
    return;                     /* full: drop the message, never block the game */
  }

  for (int i = 0; i < length; i++)
  {
    logBuffer[write] = line[i];
    write = (write + 1) % LOG_BUFFER_SIZE;
  }

  __DMB();                      /* text must be in RAM before the position moves */
  logControl.up.writePos = write;
}

#endif /* LOG_ENABLED */
