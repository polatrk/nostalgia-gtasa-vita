#pragma once
#include <stdint.h>
int menu_active(void);
int menu_input(uint32_t buttons);
typedef struct Entry Entry;
const Entry *menu_command(void);
void menu_draw(void *frame);
void menu_preview(void);
