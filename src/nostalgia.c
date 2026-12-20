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

typedef struct {
  const char *label, *code;
} Entry;
static const Entry player[] = {{"God mode", "GONPXWR"},
                               {"Vie infinie", "NoOneCanHurtMe"},
                               {"Vie, armure et 250 000 $", "INeedSomeHelp"},
                               {"Effacer les etoiles", "TurnDownTheHeat"},
                               {"Jamais recherche", "IDoAsIPlease"},
                               {"Oxygene infini", "ManFromAtlantis"},
                               {"Super saut", "Kangaroo"},
                               {"Jetpack", "Rocketman"},
                               {"Parachute", "LetsGoBaseJumping"},
                               {"Endurance maximale", "ICanGoAllNight"},
                               {"Muscles au maximum", "BuffMeUp"},
                               {"Conduite au maximum", "NaturalTalent"},
                               {"Six etoiles", "BringItOn"}};
static const Entry guns[] = {{"Pack 1    /    Rue", "ThugsArmoury"},
                             {"Pack 2    /    Pro", "ProfessionalsKit"},
                             {"Pack 3    /    Lourd", "NuttersToys"},
                             {"Pack 4    /    Minigun", "BIEUHQY"},
                             {"Maitrise de toutes les armes", "ProfessionalKiller"},
                             {"Visee en voiture", "IWannaDriveBy"},
                             {"Poing americain", "@1"},
                             {"Club de golf", "@2"},
                             {"Matraque", "@3"},
                             {"Couteau", "@4"},
                             {"Batte", "@5"},
                             {"Pelle", "@6"},
                             {"Queue de billard", "@7"},
                             {"Katana", "@8"},
                             {"Tronconneuse", "@9"},
                             {"Gode violet", "@10"},
                             {"Gode blanc", "@11"},
                             {"Vibromasseur", "@12"},
                             {"Vibromasseur argent", "@13"},
                             {"Bouquet", "@14"},
                             {"Canne", "@15"},
                             {"Grenades", "@16"},
                             {"Gaz lacrymogene", "@17"},
                             {"Molotov", "@18"},
                             {"Pistolet", "@22"},
                             {"Pistolet silencieux", "@23"},
                             {"Desert Eagle", "@24"},
                             {"Fusil a pompe", "@25"},
                             {"Canon scie", "@26"},
                             {"Fusil de combat", "@27"},
                             {"Micro Uzi", "@28"},
                             {"MP5", "@29"},
                             {"AK-47", "@30"},
                             {"M4", "@31"},
                             {"Tec-9", "@32"},
                             {"Carabine", "@33"},
                             {"Fusil de precision", "@34"},
                             {"Lance-roquettes", "@35"},
                             {"Lance-missiles", "@36"},
                             {"Lance-flammes", "@37"},
                             {"Minigun", "@38"},
                             {"Charges explosives", "@39"},
                             {"Detonateur", "@40"},
                             {"Bombe de peinture", "@41"},
                             {"Extincteur", "@42"},
                             {"Appareil photo", "@43"},
                             {"Vision nocturne", "@44"},
                             {"Vision thermique", "@45"},
                             {"Parachute", "@46"}};
static const Entry cars[] = {{"Rhino", "TimeToKickAss"},
                             {"Hydra", "JumpJet"},
                             {"Hunter", "OhDude"},
                             {"Quad", "FourWheelFun"},
                             {"Monster Truck", "MonsterMash"},
                             {"Avion de voltige", "FlyingToStunt"},
                             {"Vortex", "IWantToHover"},
                             {"Hotring Racer A", "NotForPublicRoads"},
                             {"Hotring Racer B", "JustTryAndStopMe"},
                             {"Bloodring Banger", "OldSpeedDemon"},
                             {"Limousine", "CelebrityStatus"},
                             {"Caddy", "18Holes"},
                             {"Bulldozer", "ItsAllBull"},
                             {"Camion citerne", "HitTheRoadJack"},
                             {"Romero", "WheresTheFuneral"},
                             {"Trashmaster", "TrueGrime"},
                             {"Infernus", "#411"},
                             {"Turismo", "#451"},
                             {"Bullet", "#541"},
                             {"Cheetah", "#415"},
                             {"Banshee", "#429"},
                             {"Buffalo", "#402"},
                             {"Elegy", "#562"},
                             {"Sultan", "#560"},
                             {"Jester", "#559"},
                             {"Stratum", "#561"},
                             {"Flash", "#565"},
                             {"Uranus", "#558"},
                             {"Savanna", "#567"},
                             {"Slamvan", "#535"},
                             {"Blade", "#536"},
                             {"Voodoo", "#412"},
                             {"Sabre", "#475"},
                             {"Patriot", "#470"},
                             {"Hotring", "#494"},
                             {"Police LS", "#596"},
                             {"Police SF", "#597"},
                             {"Police LV", "#598"},
                             {"Ranger", "#599"},
                             {"FBI Rancher", "#490"},
                             {"Fourgon SWAT", "#427"},
                             {"SWAT", "#601"},
                             {"Ambulance", "#416"},
                             {"Pompiers", "#407"},
                             {"NRG-500", "#522"},
                             {"PCJ-600", "#461"},
                             {"FCR-900", "#521"},
                             {"Sanchez", "#468"},
                             {"Freeway", "#463"},
                             {"Wayfarer", "#586"},
                             {"BMX", "#481"},
                             {"VTT", "#510"},
                             {"Faggio", "#462"},
                             {"Maverick", "#487"},
                             {"Cargobob", "#548"},
                             {"Seasparrow", "#447"},
                             {"Cropduster", "#512"},
                             {"Shamal", "#519"},
                             {"Nevada", "#553"},
                             {"Rustler", "#476"},
                             {"Skimmer", "#460"},
                             {"Jetmax", "#493"},
                             {"Speeder", "#452"},
                             {"Tropic", "#454"},
                             {"Predator", "#430"}};
static const Entry world[] = {{"Soleil", "PleasantlyWarm"},
                              {"Canicule", "TooDamnHot"},
                              {"Nuages", "DullDullDay"},
                              {"Pluie", "StayInAndWatchTV"},
                              {"Orage", "ScottishSummer"},
                              {"Brouillard", "CantSeeWhereImGoing"},
                              {"Tempete de sable", "SandInMyEars"},
                              {"Minuit permanent", "NightProwler"},
                              {"Ciel orange", "DontBringOnTheNight"},
                              {"Ralenti", "SlowItDown"},
                              {"Accelerer", "SpeedItUp"}};
static const Entry chaos[] = {{"Ambiance plage", "LifesABeach"},
                              {"Village ninja", "NinjaTown"},
                              {"Invasion Elvis", "BlueSuedeShoes"},
                              {"Voitures de luxe", "EveryoneIsRich"},
                              {"Voitures modestes", "EveryoneIsPoor"},
                              {"Trafic rose", "PinkIsTheNewCool"},
                              {"Trafic noir", "SoLongAsItsBlack"},
                              {"Campagne", "HicksVille"},
                              {"Carnaval", "CrazyTown"},
                              {"Adrenaline", "TakeAChillPill"}};
#define GROUP(s, a) {s, a, sizeof(a) / sizeof(a[0])}
static const struct {
  const char *name;
  const Entry *items;
  int count;
} tabs[] = {GROUP("JOUEUR", player), GROUP("ARMES", guns), GROUP("VEHICULES", cars),
            GROUP("MONDE", world), GROUP("FUN", chaos)};
enum { N = sizeof(tabs) / sizeof(tabs[0]), ROWS = 6 };
static atomic_uint god;
void menu_god(int mode) { atomic_store(&god, mode ? 1 : 0); }
static atomic_uint state; // visibility, tab, row and feedback in one consistent snapshot
static _Atomic(const char *) pending;
static unsigned prev, block, tab, row, notice;
static int opened, preview;
int menu_active(void) { return atomic_load(&state) != 0 || block; }
const char *menu_command(void) { return atomic_exchange(&pending, NULL); }
int menu_input(uint32_t b) {
  unsigned down = b & ~prev;
  int chord = (b & (0x100 | 0x400)) && (b & 16);
  int old = (prev & (0x100 | 0x400)) && (prev & 16);
  prev = b;
  block &= b;
  if (notice)
    notice--;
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
      if (!preview)
        atomic_store(&pending, tabs[tab].items[row].code);
      notice = 48;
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
  label(p, small, 239, 17, PEACH, preview ? "DEMO" : "SA   /   01");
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
    if (!t && !idx && !preview)
      label(p, small, 250, y + 7, sel ? INK : SEA, atomic_load(&god) ? "ON" : "OFF");
    else if (sel)
      label(p, body, 295, y + 4, INK, ">");
  }
  box(p, 11, FOOT, 310, 1, PANEL);
  label(p, small, 16, FOOT + 6, PEACH,
        (s >> 16) ? (preview ? "Test uniquement" : "Commande envoyee")
                  : (t == 1   ? "L / R    Page      Une arme par slot"
                     : t == 2 ? "L / R    Page      Zone degagee"
                              : "Gauche / droite    Changer de rubrique"));
  label(p, small, 16, FOOT + 27, DIM, "X   Valider       O   Fermer       L + Haut   Menu");
}
