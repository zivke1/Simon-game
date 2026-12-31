#include "main.h"
#include "record.h"

/* The last 2 KB page of the Flash, far away from the program (which is at the
 * beginning). Flash can only be erased a whole page at a time, and each page
 * survives about 10,000 erases. So we do not erase for every new record: each
 * one goes into the next free slot, and the last valid slot is the record. */
#define RECORD_PAGE      31
#define RECORD_ADDRESS   (FLASH_BASE + RECORD_PAGE * FLASH_PAGE_SIZE)
#define SLOT_SIZE        8                       /* Flash is written 8 bytes at a time */
#define SLOT_COUNT       (FLASH_PAGE_SIZE / SLOT_SIZE)
#define EMPTY_SLOT       0xFFFFFFFFFFFFFFFFull   /* erased Flash is all ones */
#define RECORD_MARK      0x53494D00u             /* "SIM" and room for the score */

static uint64_t readSlot(uint32_t slot)
{
  return *(volatile uint64_t *)(RECORD_ADDRESS + slot * SLOT_SIZE);
}

/* The second half is the first half inverted. If the power fails in the middle
 * of a write, the halves do not match and the slot is ignored. */
static uint64_t makeSlot(uint8_t score)
{
  uint32_t half = RECORD_MARK | score;

  return ((uint64_t)~half << 32) | half;
}

static bool isValid(uint64_t data)
{
  return data == makeSlot((uint8_t)data);
}

uint8_t recordGet(void)
{
  for (uint32_t slot = SLOT_COUNT; slot > 0; slot--)
  {
    uint64_t data = readSlot(slot - 1);

    if (isValid(data))
    {
      return (uint8_t)data;
    }
  }
  return 0;
}

static bool erasePage(void)
{
  FLASH_EraseInitTypeDef erase = {0};
  uint32_t badPage;

  erase.TypeErase = FLASH_TYPEERASE_PAGES;
  erase.Banks = FLASH_BANK_1;
  erase.Page = RECORD_PAGE;
  erase.NbPages = 1;

  return HAL_FLASHEx_Erase(&erase, &badPage) == HAL_OK;
}

static bool writeSlot(uint32_t slot, uint64_t data)
{
  HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, RECORD_ADDRESS + slot * SLOT_SIZE, data);

  return readSlot(slot) == data;               /* believe only what we read back */
}

bool recordSave(uint8_t score)
{
  uint64_t data = makeSlot(score);
  uint32_t slot = SLOT_COUNT;
  bool saved = false;

  /* The first free slot is the one after the last used slot */
  while (slot > 0 && readSlot(slot - 1) == EMPTY_SLOT)
  {
    slot--;
  }

  HAL_FLASH_Unlock();
  FLASH->SR = FLASH_SR_CLEAR;                  /* forget errors from before */

  while (!saved && slot < SLOT_COUNT)
  {
    saved = writeSlot(slot, data);
    slot++;
  }

  if (!saved && erasePage())                   /* the page is full: start again */
  {
    saved = writeSlot(0, data);
  }

  HAL_FLASH_Lock();
  return saved;
}
