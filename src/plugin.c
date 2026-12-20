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
#include "effects.h"
static tai_hook_ref_t clock_ref;
static SceUID clock_id = -1;
static atomic_int main_id = 0;
// Apply pending commands on the game thread. Loading models from the input thread can crash the
// renderer.
static int clock_tick(SceKernelTimeval *tv, SceKernelTimezone *tz) {
  if (atomic_load(&pending) || atomic_load(&running)) {
    int id = sceKernelGetThreadId();
    if (!main_id) {
      SceKernelThreadInfo info;
      info.size = sizeof(info);
      if (sceKernelGetThreadInfo(id, &info) >= 0 && !sceClibStrncmp(info.name, "MainThread", 11))
        main_id = id;
    }
    if (id == main_id) {
      static unsigned last_frame;
      static int busy;
      if (!busy && FRAME != last_frame) {
        busy = 1;
        last_frame = FRAME;
        tick();
        busy = 0;
      }
    }
  }
  return TAI_CONTINUE(int, clock_ref, tv, tz);
}
static int readpad(int port, SceCtrlData *p, int n) {
  int ret = TAI_CONTINUE(int, ctrl, port, p, n);
  if (!port && p && n == 1 && ret > 0 && hd >= 0 && clock_id >= 0) {
    if (menu_input(p->buttons)) {
      p->buttons = 0;
      p->lx = p->ly = p->rx = p->ry = 128;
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
