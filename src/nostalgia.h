#pragma once
#include <stdint.h>
int menu_active(void);
int menu_input(uint32_t buttons);
const char *menu_command(void);
void menu_draw(void *frame);
void menu_preview(void);
void menu_god(int mode);
