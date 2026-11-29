#ifndef HANDLERS_H
#define HANDLERS_H

#include "../farm/farm.h"

void buy_animal(Farm *farm);
void show_info(const Farm *farm);
void slaughter_animal(Farm *farm);
void sell_products(Farm *farm);
void skip_month(Farm *farm);
void rename_farm(Farm *farm);
char* write_name();

#endif
