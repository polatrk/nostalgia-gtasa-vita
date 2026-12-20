#pragma once
// Called only by the game thread. The UI sends immutable entries through pending.
#define FIELD(base, off, type) (*(type volatile *)((uintptr_t)(base) + (off)))
#define GLOBAL(off, type) FIELD(BASE, off, type)
#define FRAME GLOBAL(0x96b510, uint32_t)
#define GAME_TIME GLOBAL(0x96b4d8, uint32_t)
#define TIME_SCALE GLOBAL(0x96b4f8, float)
#define AREA GLOBAL(0x95957c, unsigned char)
#define HEALTH(p) FIELD(p, 0x544, float)
#define PROOFS(p) FIELD(p, 0x46, unsigned char)
#define PENDING_WEAPON(p) FIELD(p, 0x714, int)
enum { DAMAGE_MASK = 0xfc, WEAPON_IDLE = 55 };
static const unsigned char kits[][13] = {{1, 5, 22, 25, 28, 30, 33, 37, 18, 41},
                                         {1, 4, 23, 26, 32, 31, 34, 35, 16, 42},
                                         {1, 9, 24, 27, 29, 31, 34, 36, 39, 42},
                                         {1, 8, 24, 27, 29, 31, 34, 38, 16, 43},
                                         {23, 29, 26},
                                         {8, 23, 17, 44}};
static const unsigned char *kit;
static unsigned kit_start;
static int model;
static unsigned model_start;
static int release_requested;
static void *owner;
static unsigned char old_proofs;
static atomic_int running;
static unsigned rush_until;
static float previous_speed;

typedef struct {
  unsigned char *objects, *flags;
  int count;
} VehiclePool;
static VehiclePool *vehicles(void) {
  VehiclePool *pool = GLOBAL(0x95ac48, VehiclePool *);
  if (!pool || !pool->objects || !pool->flags || pool->count <= 0 || pool->count > 1024)
    return NULL;
  return pool;
}
static int has_space(void) {
  VehiclePool *pool = vehicles();
  if (!pool)
    return 0;
  int free_slots = 0;
  for (int i = 0; i < pool->count; i++)
    if (pool->flags[i] & 128)
      free_slots++;
  return free_slots >= 4;
}
static void paint(int color) {
  VehiclePool *pool = vehicles();
  if (!pool)
    return;
  for (int i = 0; i < pool->count; i++) {
    if (pool->flags[i] & 128)
      continue;
    unsigned char *v = pool->objects + i * 2604;
    if (v[0x4a8] != 1)
      continue; // Random traffic only
    v[0x438] = v[0x439] = color;
  }
}
static void finish_request(void) {
  if (model && release_requested)
    release_model(model);
  model = release_requested = 0;
}
static void start_car(int id) {
  if (AREA) {
    report("Go outside first");
    return;
  }
  if (model) {
    report("Still loading a vehicle");
    return;
  }
  if (!has_space()) {
    report("Vehicle pool busy");
    return;
  }
  model = id;
  model_start = FRAME;
  // Only release streaming ownership if the model was not already pinned.
  release_requested = !(GLOBAL(0x712330 + 20 * id + 6, unsigned char) & 2);
  request_model(id, 2);
  report("Loading vehicle");
}
static void update_car(void *ped) {
  if (!model || FRAME == model_start)
    return;
  if (AREA || FRAME - model_start > 300 || !has_space()) {
    finish_request();
    report("Vehicle unavailable");
    return;
  }
  if (GLOBAL(0x712330 + 20 * model + 16, unsigned char) != 1)
    return;
  Vec pos = player_pos(-1);
  void *entity = player_vehicle(-1, 0);
  if (!entity)
    entity = ped;
  float *matrix = (float *)(uintptr_t)FIELD(entity, 0x14, uint32_t);
  float dx = 0, dy = 1;
  if (matrix) {
    dx = matrix[4];
    dy = matrix[5];
  }
  float offset =
      (model == 520 || model == 425 || model == 553 || model == 577 || model == 548 || model == 519)
          ? 12.f
          : 5.5f;
  pos.x += dx * offset;
  pos.y += dy * offset;
  pos.z -= 0.5f;
  void *car = create_vehicle(model, pos, 0);
  if (car)
    set_creator(car, 3, 0); // Parked vehicle, no mission ownership
  finish_request();
  report(car ? "Vehicle spawned" : "Spawn failed");
}
static void weapon(void *p, int id) {
  give_weapon(p, id,
              id == 37 || id == 38   ? 5000
              : id >= 16 && id <= 18 ? 25
              : id >= 22 && id <= 43 ? 500
                                     : 1);
}
static void refill(void *p, void *info) {
  unsigned max = FIELD(info, 0x14f, unsigned char);
  if (HEALTH(p) > 0 && HEALTH(p) < max)
    HEALTH(p) = (float)max;
}
static void jetpack(void *p) {
  void *ai = (void *)(uintptr_t)FIELD(p, 0x440, uint32_t);
  if (!ai || player_vehicle(-1, 0) || current_jet(ai)) {
    report("Stand on foot first");
    return;
  }
  void *task = task_alloc(0x70);
  if (!task) {
    report("Task pool busy");
    return;
  }
  init_jet(task, NULL, 0.f, 0, NULL);
  queue_task(ai, task, 0);
}
static void toggle_effect(void *p, enum Action a) {
  if (a == GOD) {
    if (enabled(GOD))
      PROOFS(p) = (PROOFS(p) & ~DAMAGE_MASK) | old_proofs;
    else
      old_proofs = PROOFS(p) & DAMAGE_MASK;
  }
  atomic_fetch_xor(&toggles, 1u << a);
  report(enabled(a) ? "Enabled" : "Disabled");
}
static void apply_action(void *p, void *info, const Entry *e) {
  int id = e->id;
  report("Applied");
  switch (e->action) {
  case GOD:
  case HEAL:
  case BREATH:
  case NEVER:
    toggle_effect(p, e->action);
    break;
  case RESET:
    if (enabled(GOD))
      toggle_effect(p, GOD);
    atomic_store(&toggles, 0);
    kit = NULL;
    if (rush_until) {
      TIME_SCALE = previous_speed;
      rush_until = 0;
    }
    report("Player effects off");
    break;
  case SUPPLIES: {
    refill(p, info);
    FIELD(p, 0x54c, float) = (float)FIELD(info, 0x150, unsigned char);
    int money = FIELD(info, 0xb8, int);
    FIELD(info, 0xb8, int) = money > 999749999 ? 999999999 : money + 250000;
    break;
  }
  case CLEAR:
    set_wanted(p, 0);
    break;
  case STARS:
    atomic_fetch_and(&toggles, ~(1u << NEVER));
    set_wanted(p, 6);
    break;
  case JUMP:
    if (!player_vehicle(-1, 0))
      FIELD(p, 0x50, float) = 0.62f;
    else
      report("Get out first");
    break;
  case JET:
    jetpack(p);
    break;
  case STAMINA:
    set_stat(22, 1000.f);
    break;
  case MUSCLE:
    set_stat(23, 1000.f);
    break;
  case DRIVING:
    set_stat(160, 1000.f);
    set_stat(223, 1000.f);
    set_stat(229, 1000.f);
    set_stat(230, 1000.f);
    break;
  case SKILLS:
    for (int i = 69; i <= 79; i++)
      set_stat(i, 1000.f);
    break;
  case WEAPON:
    if (PENDING_WEAPON(p) == WEAPON_IDLE) {
      kit = NULL;
      weapon(p, id);
    } else
      report("Weapon still loading");
    break;
  case PACK:
    kit = kits[id];
    kit_start = FRAME;
    report("Loading kit");
    break;
  case VEHICLE:
    start_car(id);
    break;
  case WEATHER:
    if (id < 0)
      release_weather();
    else
      set_weather(id);
    break;
  case CLOCK:
    set_clock(id, 0, GLOBAL(0x953146, unsigned char));
    break;
  case SPEED:
    rush_until = 0;
    TIME_SCALE = id * .01f;
    break;
  case STYLE: {
    static const unsigned short rides[] = {424, 0, 536, 451, 404, 0, 0, 478, 571};
    if (id == 1) {
      kit = kits[5];
      kit_start = FRAME;
    } else
      start_car(rides[id]);
    break;
  }
  case PAINT:
    paint(id);
    break;
  case RUSH:
    if (!rush_until)
      previous_speed = TIME_SCALE;
    TIME_SCALE = .35f;
    rush_until = GAME_TIME + 5000;
    break;
  }
}
static void tick(void) {
  const Entry *e = menu_command();
  void *p = player_ped(-1);
  void *info = p ? player_info(p) : NULL;
  if (p != owner) {
    atomic_store(&toggles, 0);
    kit = NULL;
    model = 0;
    owner = p;
    rush_until = 0;
  }
  if (!info || !FIELD(p, 0x444, uint32_t) || HEALTH(p) <= 0.f || GLOBAL(0x9421c5, unsigned char) ||
      GLOBAL(0x96b514, unsigned char) || GLOBAL(0x96b515, unsigned char)) {
    if (e)
      report("Wait for gameplay");
    return;
  }
  if (e)
    apply_action(p, info, e);
  if (enabled(GOD))
    PROOFS(p) |= DAMAGE_MASK;
  if (enabled(HEAL) || enabled(GOD))
    refill(p, info);
  if (enabled(BREATH) || enabled(GOD))
    refill_breath(p);
  if (enabled(NEVER) && FRAME % 8 == 0)
    set_wanted(p, 0);
  if (kit) {
    if (FRAME - kit_start > 300) {
      kit = NULL;
      report("Weapon loading timed out");
    } else if (PENDING_WEAPON(p) == WEAPON_IDLE) {
      if (*kit)
        weapon(p, *kit++);
      else {
        kit = NULL;
        report("Kit ready");
      }
    }
  }
  update_car(p);
  if (rush_until && (int32_t)(GAME_TIME - rush_until) >= 0) {
    TIME_SCALE = previous_speed;
    rush_until = 0;
  }
  atomic_store(&running, model || kit || atomic_load(&toggles) || rush_until);
}
