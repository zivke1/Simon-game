#ifndef RECORD_H
#define RECORD_H

#include <stdint.h>
#include <stdbool.h>

/* The best score. It is kept in Flash, so it survives without a battery */
uint8_t recordGet(void);                /* 0 if there is no record yet */
bool recordSave(uint8_t score);         /* returns false if writing failed */

#endif /* RECORD_H */
