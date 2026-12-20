#include <vitasdk.h>
#include <taihen.h>
#include "game.h"
#include <stdio.h>
#include <string.h>
#define snprintf sceClibSnprintf
#include "nostalgia.c"
static tai_hook_ref_t disp, ctrl;
static SceUID hd = -1, hc = -1;
static int show(const SceDisplayFrameBuf *fb, int sync) {
  if (fb && fb->base && fb->pitch == 960 && fb->height == 544 && fb->width == 960 &&
      fb->pixelformat == SCE_DISPLAY_PIXELFORMAT_A8B8G8R8)
    menu_draw(fb->base);
  return TAI_CONTINUE(int, disp, fb, sync);
}
#define FN(s) ((void *)SYM##s)
static void (*const sets[])(void) = {FN(_ZN6CCheat12WeaponCheat1Ev), FN(_ZN6CCheat12WeaponCheat2Ev),
                                     FN(_ZN6CCheat12WeaponCheat3Ev),
                                     FN(_ZN6CCheat12WeaponCheat4Ev)};
static int number(const char *s) {
  int v = 0;
  while (*s)
    v = 10 * v + *s++ - '0';
  return v;
}
static void action(const char *cmd) {
  void *(*pedfn)(int) = FN(_Z13FindPlayerPedi);
  void *ped = pedfn(-1);
  if (!ped)
    return;
  void (*give)(void *, int, unsigned) = FN(_ZN4CPed17GiveDelayedWeaponE11eWeaponTypej);
  void (*car)(int) = FN(_ZN6CCheat12VehicleCheatEi);
  void (*toggle)(void) = FN(_ZN6CCheat25TogglePlayerInvincibilityEv);
  void (*add)(char) = FN(_ZN6CCheat16AddToCheatStringEc);
  if (cmd == player[0].code)
    toggle();
  else if (*cmd == '@') {
    int id = number(cmd + 1);
    give(ped, id, id == 38 || id == 37 ? 5000 : 500);
  } else if (*cmd == '#')
    car(number(cmd + 1));
  else {
    for (int i = 0; i < 4; i++)
      if (cmd == guns[i].code) {
        sets[i]();
        return;
      }
    while (*cmd) {
      char c = *cmd++;
      add(c >= 'a' && c <= 'z' ? c - 32 : c);
    }
  }
}
static tai_hook_ref_t clock_ref;
static SceUID clock_id = -1;
static atomic_int main_id = 0;
// Apply pending commands on the game thread. Loading models from the input thread can crash the
// renderer.
static int clock_tick(SceKernelTimeval *tv, SceKernelTimezone *tz) {
  if (atomic_load(&pending)) {
    int id = sceKernelGetThreadId();
    if (!main_id) {
      SceKernelThreadInfo info;
      info.size = sizeof(info);
      if (sceKernelGetThreadInfo(id, &info) >= 0 && !sceClibStrncmp(info.name, "MainThread", 11))
        main_id = id;
    }
    if (id == main_id) {
      const char *cmd = menu_command();
      if (cmd)
        action(cmd);
    }
  }
  return TAI_CONTINUE(int, clock_ref, tv, tz);
}
static int readpad(int port, SceCtrlData *p, int n) {
  int ret = TAI_CONTINUE(int, ctrl, port, p, n);
  if (!port && p && n == 1 && ret > 0 && hd >= 0) {
    if (menu_input(p->buttons)) {
      p->buttons = 0;
      p->lx = p->ly = p->rx = p->ry = 128;
      menu_god(*(volatile unsigned char *)SYM_ZN10CPlayerPed22bDebugPlayerInvincibleE);
    }
  }
  return ret;
}
int _start(SceSize size, void *args) __attribute__((weak, alias("module_start")));
int module_start(SceSize size, void *args) {
  hd = taiHookFunctionImport(&disp, TAI_MAIN_MODULE, 0x4FAACD11, 0x7A410B64, show);
  if (hd >= 0)
    hc = taiHookFunctionImport(&ctrl, TAI_MAIN_MODULE, 0xD197E3C7, 0x860BF292, readpad);
  clock_id = taiHookFunctionImport(&clock_ref, TAI_MAIN_MODULE, 0x2DD91812, 0x4B879059, clock_tick);
  char s[80];
  int n = sceClibSnprintf(s, sizeof s, "Nostalgia plugin 9 display %x ctrl %x clock %x\n", hd, hc,
                          clock_id);
  int fd = sceIoOpen("ux0:data/nostalgia.log", SCE_O_WRONLY | SCE_O_CREAT | SCE_O_APPEND, 0777);
  if (fd >= 0) {
    sceIoWrite(fd, s, n);
    sceIoClose(fd);
  }
  return SCE_KERNEL_START_SUCCESS;
}
int module_stop(SceSize size, void *args) {
  if (clock_id >= 0)
    taiHookRelease(clock_id, clock_ref);
  if (hc >= 0)
    taiHookRelease(hc, ctrl);
  if (hd >= 0)
    taiHookRelease(hd, disp);
  return SCE_KERNEL_STOP_SUCCESS;
}
