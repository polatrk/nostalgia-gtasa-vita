#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdatomic.h>
#include "nostalgia.h"
#include "glyphs.h"
#ifndef HOST_TEST
#include <vitasdk.h>
#define SCREEN_W 960
#define SCREEN_H 544
#else
int SCREEN_W = 960, SCREEN_H = 544;
#endif

enum Action {
  GOD,
  HEAL,
  SUPPLIES,
  CLEAR,
  NEVER,
  BREATH,
  JUMP,
  JET,
  WEAPON,
  STAMINA,
  MUSCLE,
  DRIVING,
  STARS,
  PACK,
  SKILLS,
  VEHICLE,
  WEATHER,
  CLOCK,
  SPEED,
  STYLE,
  PAINT,
  RUSH,
  RESET
};
struct Entry {
  const char *label;
  enum Action action;
  int id;
};
static const Entry player[] = {
    {"God mode", GOD, 0},
    {"Infinite health", HEAL, 0},
    {"Health, armor and $250,000", SUPPLIES, 0},
    {"Clear wanted level", CLEAR, 0},
    {"Never wanted", NEVER, 0},
    {"Infinite oxygen", BREATH, 0},
    {"High jump", JUMP, 0},
    {"Jetpack", JET, 0},
    {"Parachute", WEAPON, 46},
    {"Max stamina", STAMINA, 0},
    {"Max muscle", MUSCLE, 0},
    {"Max driving skills", DRIVING, 0},
    {"Six wanted stars", STARS, 0},
    {"Reset player effects", RESET, 0},
};
static const Entry guns[] = {
    {"Pack 1    /    Street", PACK, 0},
    {"Pack 2    /    Pro", PACK, 1},
    {"Pack 3    /    Heavy", PACK, 2},
    {"Pack 4    /    Minigun", PACK, 3},
    {"Max weapon skills", SKILLS, 0},
    {"Drive-by kit", PACK, 4},
    {"Brass knuckles", WEAPON, 1},
    {"Golf club", WEAPON, 2},
    {"Nightstick", WEAPON, 3},
    {"Knife", WEAPON, 4},
    {"Baseball bat", WEAPON, 5},
    {"Shovel", WEAPON, 6},
    {"Pool cue", WEAPON, 7},
    {"Katana", WEAPON, 8},
    {"Chainsaw", WEAPON, 9},
    {"Purple dildo", WEAPON, 10},
    {"White dildo", WEAPON, 11},
    {"Vibrator", WEAPON, 12},
    {"Silver vibrator", WEAPON, 13},
    {"Flowers", WEAPON, 14},
    {"Cane", WEAPON, 15},
    {"Grenades", WEAPON, 16},
    {"Tear gas", WEAPON, 17},
    {"Molotov cocktail", WEAPON, 18},
    {"Pistol", WEAPON, 22},
    {"Silenced pistol", WEAPON, 23},
    {"Desert Eagle", WEAPON, 24},
    {"Shotgun", WEAPON, 25},
    {"Sawed-off shotgun", WEAPON, 26},
    {"Combat shotgun", WEAPON, 27},
    {"Micro Uzi", WEAPON, 28},
    {"MP5", WEAPON, 29},
    {"AK-47", WEAPON, 30},
    {"M4", WEAPON, 31},
    {"Tec-9", WEAPON, 32},
    {"Rifle", WEAPON, 33},
    {"Sniper rifle", WEAPON, 34},
    {"Rocket launcher", WEAPON, 35},
    {"Heat-seeking launcher", WEAPON, 36},
    {"Flamethrower", WEAPON, 37},
    {"Minigun", WEAPON, 38},
    {"Satchel charges", WEAPON, 39},
    {"Detonator", WEAPON, 40},
    {"Spray can", WEAPON, 41},
    {"Fire extinguisher", WEAPON, 42},
    {"Camera", WEAPON, 43},
    {"Night vision", WEAPON, 44},
    {"Thermal vision", WEAPON, 45},
    {"Parachute", WEAPON, 46},
};
static const Entry cars[] = {
    {"Rhino", VEHICLE, 432},
    {"Hydra", VEHICLE, 520},
    {"Hunter", VEHICLE, 425},
    {"Quad", VEHICLE, 471},
    {"Monster Truck", VEHICLE, 556},
    {"Stunt plane", VEHICLE, 513},
    {"Vortex", VEHICLE, 539},
    {"Hotring Racer A", VEHICLE, 502},
    {"Hotring Racer B", VEHICLE, 503},
    {"Bloodring Banger", VEHICLE, 504},
    {"Limousine", VEHICLE, 409},
    {"Caddy", VEHICLE, 457},
    {"Bulldozer", VEHICLE, 486},
    {"Tanker", VEHICLE, 514},
    {"Romero", VEHICLE, 442},
    {"Trashmaster", VEHICLE, 408},
    {"Infernus", VEHICLE, 411},
    {"Turismo", VEHICLE, 451},
    {"Bullet", VEHICLE, 541},
    {"Cheetah", VEHICLE, 415},
    {"Banshee", VEHICLE, 429},
    {"Buffalo", VEHICLE, 402},
    {"Elegy", VEHICLE, 562},
    {"Sultan", VEHICLE, 560},
    {"Jester", VEHICLE, 559},
    {"Stratum", VEHICLE, 561},
    {"Flash", VEHICLE, 565},
    {"Uranus", VEHICLE, 558},
    {"Savanna", VEHICLE, 567},
    {"Slamvan", VEHICLE, 535},
    {"Blade", VEHICLE, 536},
    {"Voodoo", VEHICLE, 412},
    {"Sabre", VEHICLE, 475},
    {"Patriot", VEHICLE, 470},
    {"Hotring", VEHICLE, 494},
    {"LS Police", VEHICLE, 596},
    {"SF Police", VEHICLE, 597},
    {"LV Police", VEHICLE, 598},
    {"Ranger", VEHICLE, 599},
    {"FBI Rancher", VEHICLE, 490},
    {"SWAT van", VEHICLE, 427},
    {"SWAT", VEHICLE, 601},
    {"Ambulance", VEHICLE, 416},
    {"Fire truck", VEHICLE, 407},
    {"NRG-500", VEHICLE, 522},
    {"PCJ-600", VEHICLE, 461},
    {"FCR-900", VEHICLE, 521},
    {"Sanchez", VEHICLE, 468},
    {"Freeway", VEHICLE, 463},
    {"Wayfarer", VEHICLE, 586},
    {"BMX", VEHICLE, 481},
    {"Mountain bike", VEHICLE, 510},
    {"Faggio", VEHICLE, 462},
    {"Maverick", VEHICLE, 487},
    {"Cargobob", VEHICLE, 548},
    {"Seasparrow", VEHICLE, 447},
    {"Cropduster", VEHICLE, 512},
    {"Shamal", VEHICLE, 519},
    {"Nevada", VEHICLE, 553},
    {"Rustler", VEHICLE, 476},
    {"Skimmer", VEHICLE, 460},
    {"Jetmax", VEHICLE, 493},
    {"Speeder", VEHICLE, 452},
    {"Tropic", VEHICLE, 454},
    {"Predator", VEHICLE, 430},
};
static const Entry world[] = {
    {"Sunny", WEATHER, 1},        {"Heat wave", WEATHER, 0},     {"Cloudy", WEATHER, 4},
    {"Rain", WEATHER, 8},         {"Thunderstorm", WEATHER, 16}, {"Fog", WEATHER, 9},
    {"Sandstorm", WEATHER, 19},   {"Midnight", CLOCK, 0},        {"Sunset", CLOCK, 20},
    {"Slow motion", SPEED, 50},   {"Speed up", SPEED, 150},      {"Normal weather", WEATHER, -1},
    {"Normal speed", SPEED, 100}, {"Noon", CLOCK, 12},
};
static const Entry chaos[] = {
    {"Beach ride", STYLE, 0},    {"Ninja kit", STYLE, 1},    {"Rock star ride", STYLE, 2},
    {"Luxury ride", STYLE, 3},   {"Budget ride", STYLE, 4},  {"Pink traffic", PAINT, 126},
    {"Black traffic", PAINT, 0}, {"Country ride", STYLE, 7}, {"Carnival ride", STYLE, 8},
    {"Adrenaline", RUSH, 9},
};
#define GROUP(s, a) {s, a, sizeof(a) / sizeof(a[0])}
static const struct {
  const char *name;
  const Entry *items;
  int count;
} tabs[] = {GROUP("PLAYER", player), GROUP("WEAPONS", guns), GROUP("VEHICLES", cars),
            GROUP("WORLD", world), GROUP("FUN", chaos)};
enum { N = sizeof(tabs) / sizeof(tabs[0]), ROWS = 6 };
static atomic_uint toggles;
static _Atomic(const char *) feedback;
static int is_toggle(enum Action a) { return a == GOD || a == HEAL || a == NEVER || a == BREATH; }
static int enabled(enum Action a) { return (atomic_load(&toggles) & (1u << a)) != 0; }
static void report(const char *msg) { atomic_store(&feedback, msg); }
static atomic_uint state; // visibility, tab, row and feedback in one consistent snapshot
static _Atomic(const Entry *) pending;
static unsigned prev, block, tab, row, notice;
static int opened, preview;
int menu_active(void) { return atomic_load(&state) != 0 || block; }
const Entry *menu_command(void) { return atomic_exchange(&pending, NULL); }
int menu_input(uint32_t b) {
  unsigned down = b & ~prev;
  int chord = (b & (0x100 | 0x400)) && (b & 16);
  int old = (prev & (0x100 | 0x400)) && (prev & 16);
  prev = b;
  block &= b;
  if (chord && !old) {
    opened = !opened;
    notice = 0;
    block = b;
  } else if (opened) {
    int n = tabs[tab].count;
    if (down & 0x2000) {
      opened = 0;
      block = b;
    } else if (down & (32 | 128)) {
      tab = (tab + (down & 32 ? 1 : N - 1)) % N;
      row = notice = 0;
    } else if (down & (0x100 | 0x200 | 0x400 | 0x800)) {
      row = (row + (down & (0x200 | 0x800) ? ROWS : n - ROWS)) % n;
      notice = 0;
    } else if (down & (16 | 64)) {
      row = (row + (down & 16 ? n - 1 : 1)) % n;
      notice = 0;
    } else if (down & 0x4000) {
      if (!preview && !atomic_load(&pending)) {
        report("Queued");
        atomic_store(&pending, &tabs[tab].items[row]);
      }
      notice = 1;
    }
  }
  atomic_store(&state, opened ? 1 | (tab << 4) | (row << 8) | ((notice > 0) << 16) : 0);
  return opened || block;
}
#define RGB(r, g, b) (0xff000000u | ((b) << 16) | ((g) << 8) | (r))
#define INK RGB(14, 19, 30)
#define PANEL RGB(24, 30, 44)
#define SEA RGB(89, 239, 197)
#define PEACH RGB(255, 155, 105)
#define WHITE RGB(244, 247, 252)
#define DIM RGB(169, 184, 203)
typedef const unsigned char (*Font)[1601];
static void box(uint32_t *p, int x, int y, int w, int h, uint32_t color) {
  for (int j = 0; j < h; j++)
    for (int i = 0; i < w; i++)
      p[(y + j) * SCREEN_W + x + i] = color;
}
static void label(uint32_t *p, Font font, int x, int y, uint32_t c, const char *s) {
  for (; *s; s++) {
    const unsigned char *g = font[*s - 32];
    for (int j = 0; j < 40; j++)
      for (int i = 0; i < 40; i++) {
        unsigned a = g[1 + 40 * j + i];
        if (!a)
          continue;
        uint32_t *dst = p + (y + j) * SCREEN_W + x + i, bg = *dst;
        unsigned rb = (((c & 0xff00ff) * a + (bg & 0xff00ff) * (256 - a)) >> 8) & 0xff00ff;
        unsigned green = (((c & 0xff00) * a + (bg & 0xff00) * (256 - a)) >> 8) & 0xff00;
        *dst = 0xff000000 | rb | green;
      }
    x += g[0];
  }
}
void menu_draw(void *fb) {
  unsigned s = atomic_load(&state);
  if (!s || SCREEN_W < 960 || SCREEN_H < 544 || SCREEN_W % 64)
    return;
  unsigned t = (s >> 4) & 15, r = (s >> 8) & 255;
  int n = tabs[t].count, first = r >= ROWS ? r - ROWS + 1 : 0;
  // Reserve the HUD above the panel and the vehicle/location text below it.
  enum { WIDTH = 332, LIST = 84, STEP = 32, FOOT = LIST + ROWS * STEP + 4, HEIGHT = FOOT + 52 };
  uint32_t *p = (uint32_t *)fb + (SCREEN_H - HEIGHT - 48) * SCREEN_W + SCREEN_W - WIDTH - 16;
  box(p, 0, 0, WIDTH, HEIGHT, INK);
  box(p, 0, 0, WIDTH, 3, SEA);
  label(p, title, 13, 5, WHITE, "Nostalgia");
#ifdef VERIFY_STATE
  // Local QA only. Read the game's session flag without ever modifying it.
  label(p, small, 239, 17, PEACH,
        *(const volatile unsigned char *)(BASE + 0x796863) ? "FLAG 1" : "FLAG 0");
#else
  label(p, small, 239, 17, PEACH, preview ? "DEMO" : "SA   /   01");
#endif
  box(p, 0, 44, WIDTH, 32, PANEL);
  label(p, body, 16, 49, SEA, "<");
  label(p, body, 43, 49, WHITE, tabs[t].name);
  char pos[20];
  snprintf(pos, sizeof pos, "%02u / %02d", r + 1, n);
  label(p, small, 220, 52, DIM, pos);
  label(p, body, 301, 49, SEA, ">");
  for (int k = 0; k < N; k++)
    box(p, 13 + k * 62, 76, 58, 2, k == t ? SEA : PANEL);
  for (int j = 0; j < ROWS && first + j < n; j++) {
    int idx = first + j, y = LIST + j * STEP, sel = idx == r;
    if (sel)
      box(p, 11, y, 310, STEP - 2, SEA);
    label(p, body, 20, y + 4, sel ? INK : WHITE, tabs[t].items[idx].label);
    enum Action action = tabs[t].items[idx].action;
    if (is_toggle(action) && !preview)
      label(p, small, 250, y + 7, sel ? INK : SEA, enabled(action) ? "ON" : "OFF");
    else if (sel)
      label(p, body, 295, y + 4, INK, ">");
  }
  box(p, 11, FOOT, 310, 1, PANEL);
  label(p, small, 16, FOOT + 6, PEACH,
        (s >> 16) ? (preview ? "Preview only" : atomic_load(&feedback))
                  : (t == 1   ? "L / R    Page      One weapon per slot"
                     : t == 2 ? "L / R    Page      Use an open area"
                              : "Left / Right    Switch tabs"));
  label(p, small, 16, FOOT + 27, DIM, "X   Select       O   Close       L + Up   Menu");
}
