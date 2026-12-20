#define HOST_TEST
#include "../src/nostalgia.c"
#include <assert.h>
#include <stdlib.h>
int main(void) {
  uint32_t *p = calloc(960 * 544, 4);
  int count = 0;
  menu_input(0x410);
  menu_input(0);
  assert(menu_active());
  menu_input(0x200);
  menu_input(0);
  assert(row == 6);
  menu_input(0x100);
  menu_input(0);
  assert(row == 0);
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < tabs[i].count; j++) {
      menu_draw(p);
      menu_input(0x4000);
      menu_input(0x4000);
      assert(menu_command() == &tabs[i].items[j]);
      assert(!menu_command());
      for (int poll = 0; poll < 100; poll++)
        menu_input(0);
      assert(notice);
      menu_draw(p);
      menu_input(0);
      menu_input(64);
      assert(!notice);
      menu_input(0);
      count++;
    }
    menu_input(32);
    menu_input(0);
  }
  // All draws share a zeroed frame so even a single stray pixel is visible.
  for (int y = 0; y < SCREEN_H; y++)
    for (int x = 0; x < SCREEN_W; x++)
      assert((p[y * SCREEN_W + x] != 0) == (x >= 612 && x < 944 && y >= 164 && y < 496));
  menu_input(0x2000);
  menu_input(0);
  assert(!menu_active());
  fprintf(stderr, "%d actions passed\n", count);
  free(p);
}
