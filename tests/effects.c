#define HOST_TEST
#include "../src/nostalgia.c"
#include <assert.h>

typedef struct {
  float x, y, z;
} Vec;
_Alignas(8) static unsigned char world_state[0x980000], actor[2048], info_data[512],
    traffic[5 * 2604], flags[5];
#define BASE ((uintptr_t)world_state)
static unsigned requested, released, spawned, last_weapon, grants, wanted, weather;
static void *player_ped(int id) { return actor; }
static void *player_info(void *p) { return info_data; }
static Vec player_pos(int id) { return (Vec){1, 2, 3}; }
static void *player_vehicle(int id, int remote) { return NULL; }
static void request_model(int id, int flag) { requested = id; }
static void release_model(int id) { released = id; }
static void *create_vehicle(int id, Vec v, int mission) {
  assert(!mission && v.y > 2 && id == requested);
  spawned = id;
  return traffic;
}
static void set_creator(void *p, int type, int skip) { assert(type == 3 && !skip); }
static void give_weapon(void *p, int id, unsigned count) {
  assert(count > 0);
  last_weapon = id;
  grants++;
}
static void set_wanted(void *p, int level) { wanted = level; }
static void set_weather(short id) { weather = id; }
static void release_weather(void) { weather = 100; }
static void refill_breath(void *p) {}
static void set_clock(unsigned char h, unsigned char m, unsigned char d) {}
static void set_stat(unsigned short id, float amount) {}
static void *task_alloc(unsigned n) { return NULL; }
static void *current_jet(void *ai) { return NULL; }
static void init_jet(void *t, void *v, float a, int b, void *c) {}
static void queue_task(void *ai, void *t, int replace) {}
#include "../src/effects.h"

static void run(const Entry *e) {
  atomic_store(&pending, e);
  FRAME++;
  tick();
}
int main(void) {
  VehiclePool pool = {traffic, flags, 5};
  memset(flags, 128, sizeof flags);
  GLOBAL(0x95ac48, VehiclePool *) = &pool;
  FIELD(actor, 0x444, uint32_t) = 1;
  FIELD(actor, 0x14, uint32_t) = 0;
  FIELD(info_data, 0x14f, unsigned char) = 150;
  FIELD(info_data, 0x150, unsigned char) = 100;
  HEALTH(actor) = 50;
  PROOFS(actor) = 5;
  PENDING_WEAPON(actor) = WEAPON_IDLE;
  run(player);
  assert(enabled(GOD) && PROOFS(actor) == 253 && HEALTH(actor) == 150);
  run(player);
  assert(!enabled(GOD) && PROOFS(actor) == 5);
  run(player + 2);
  assert(FIELD(info_data, 0xb8, int) == 250000);
  run(guns);
  assert(last_weapon == 1);
  PENDING_WEAPON(actor) = 1;
  run(NULL);
  assert(grants == 1);
  PENDING_WEAPON(actor) = WEAPON_IDLE;
  for (int i = 0; i < 12; i++)
    run(NULL);
  assert(grants == 10 && !kit);
  for (int i = 0; i < tabs[2].count; i++) {
    const Entry *e = &cars[i];
    int id = e->id;
    assert(id >= 400 && id <= 611);
    spawned = released = 0;
    run(e);
    assert(requested == id && !spawned);
    GLOBAL(0x712330 + 20 * id + 16, unsigned char) = 1;
    run(NULL);
    assert(spawned == id && released == id && !model);
  }
  AREA = 1;
  run(cars);
  assert(!model);
  AREA = 0;
  run(world);
  assert(weather == 1);
  run(player + 12);
  assert(wanted == 6);
  run(player + 3);
  assert(!wanted);
  assert(!world_state[0x796863]);
  // A pre-existing session flag must also be left alone.
  for (int initial = 0; initial <= 1; initial++) {
    world_state[0x796863] = initial;
    for (int t = 0; t < N; t++)
      for (int i = 0; i < tabs[t].count; i++) {
        run(&tabs[t].items[i]);
        if (model)
          GLOBAL(0x712330 + 20 * model + 16, unsigned char) = 1;
        for (int f = 0; f < 15; f++)
          run(NULL);
        assert(!model && !kit && world_state[0x796863] == initial);
      }
  }
  puts("Effect tests passed");
}
