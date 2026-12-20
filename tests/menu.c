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
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < tabs[i].count; j++) {
      menu_draw(p);
      menu_input(0x4000);
      menu_input(0x4000);
      assert(!strcmp(menu_command(), tabs[i].items[j].code));
      assert(!menu_command());
      menu_input(0);
      menu_input(64);
      menu_input(0);
      count++;
    }
    menu_input(32);
    menu_input(0);
  }
  menu_input(0x2000);
  menu_input(0);
  assert(!menu_active());
  fprintf(stderr, "%d actions passed\n", count);
  free(p);
}
