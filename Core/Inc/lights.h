#ifndef LIGHTS_H
#define LIGHTS_H

#include <stdint.h>

/* Colors are 0..3. Each one is an LED with its own tone */
#define COLOR_COUNT  4
#define NO_COLOR     255

void colorOn(uint8_t color);
void colorOff(uint8_t color);
void showColor(uint8_t color, uint32_t ms);   /* on, wait, off */


void lightShow(void);     /* all colors in order, a test of the card */
void timeUpAlert(void);   /* two short blinks */
void errorSignal(void);   /* one long low tone */
void recordSignal(void);  /* a happy melody: new record */
void resetSignal(void);   /* tones going down: the record was erased */

#endif /* LIGHTS_H */
