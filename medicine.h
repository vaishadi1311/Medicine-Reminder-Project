#ifndef _MEDICINE_H
#define _MEDICINE_H

#include "types.h"

extern u8 M_hour[];
extern u8 M_min[];
extern u8 cnt;
extern u8 medicine_ACK;

void MedicineAlert(void);
void CFG_Medicine(void);

#endif
