typedef struct {
    f32 x, y, z;
} MotionVec;

typedef struct {
    u8 pad00[0xC];
    MotionVec motion;
    u8 pad18[0xC];
    f32 factor;
    u8 pad28[0x10];
} MotionEntry;

typedef struct {
    u8 pad00[4];
    s16 index;
    u8 pad06[0x16];
    u16 mode;
    u8 pad1E[0x10];
    s16 threshold;
    MotionEntry *entries;
} MotionPlayer;

typedef struct {
    u8 pad00[0xC];
    MotionVec velocity;
    u8 pad18[0x1C];
    f32 matrix[9];
} MotionObject;

typedef struct {
    s32 ticks;
    MotionVec motion;
} MotionAccumulator;

typedef struct {
    u8 pad00[0x1C];
    MotionVec velocity;
} MotionOutput;

typedef struct {
    u8 pad00[8];
    s16 enabled;
    u8 pad0A[0x2A];
} MotionMap;

extern MotionPlayer D_80075518;
extern u16 D_80075534, D_8004541C;
extern s32 D_80052774, D_80074BB0;
extern f32 D_80045418;
extern MotionAccumulator D_80030E40;
extern MotionVec D_8007BE08, D_8007BE68, D_8007BEB8;
extern MotionOutput D_800453D8;
extern MotionMap D_00209890[];

f32 func_8011BA50(f32, f32);
void func_8023A0DC(f32, f32, f32, MotionVec *, f32 *);

void func_80266F18(MotionObject *obj)
{
    MotionOutput *__base_D_800453D8;
    u16 mode_1;
    s32 mode_2;
  MotionVec first;
  MotionVec second;
  s32 index;
  MotionEntry *entries;
  f32 x;
  f32 y;
  f32 z;
  f32 factor;
  f32 amount;
  f32 base;
  f32 len;
  f32 step;
  f32 scale;
  s32 adjustY;
  s32 adjustAll;
  s32 adjustXZ;
  s32 external;
  s32 ticks;
s32 __repair_phase_ticks;
  s32 i;
  s32 flags;
  x = obj->velocity.x;
  y = obj->velocity.y;
  {
    MotionPlayer *player = &D_80075518;
    index = player->index;
    entries = player->entries;
  }
  external = (s32)((u32)index << 3);
  external -= index;
  external = (s32)((u32)external << 3);
  external += (s32)entries;
  z = obj->velocity.z;
  adjustY = 0;
  factor = func_8011BA50(((MotionEntry *)external)->factor, D_80074BC0);
  func_8023A0DC(((MotionEntry *)external)->motion.x, ((MotionEntry *)external)->motion.y, ((MotionEntry *)external)->motion.z, &first, obj->matrix);
  len = D_8007BE08.x * D_8007BE08.x + D_8007BE08.y * D_8007BE08.y + D_8007BE08.z * D_8007BE08.z;
  adjustAll = adjustY;
  adjustXZ = adjustY;
  external = adjustY;
  if (D_8004541C || *(f32 *)0x20DF0C < len)
  {
    external = 1;
  }
  if (!external)
  {
    
    mode_1 = D_80075534;
    if (((u16) mode_1) & 0x10)
    {
      f32 zero = 0.0f;
      first.z = zero;
      first.x = zero;
    }
    ticks = D_80030E40.ticks + D_80052774;
    mode_1 &= 0x20;
    adjustAll = mode_1 != 0;
    D_80030E40.ticks = ticks;
  }
  else
  {
    MotionPlayer *player;
    
    player = &D_80075518;
    flags = player->threshold;
    D_80030E40.ticks = 0;
    if (D_80052774 >= flags)
    {
      mode_2 = player->mode & 1;
      do { do { do { do { do { do { adjustAll = mode_2 == 0; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    }
    else if (!(player->mode & 1))
    {
      adjustAll = 1;
    }
    else
    {
      adjustXZ = 1;
    }
  }
  if (!(D_80075534 & 0x40))
  {
    adjustY = 1;
  }
  if (adjustY)
  {
    f32 initialY = first.y;
    step = *(f32 *)0x20DF10;
    len = initialY + step;
    first.y = len;
    if (external)
    {
      if (D_80045418 < *(f32 *)0x20DF14 && *(f32 *)0x20DF18 < D_80045418)
      {
        first.y = (len + step) - D_80045418;
      }
    }
  }
  func_8023A0DC(D_80030E40.motion.x, D_80030E40.motion.y, D_80030E40.motion.z, &second, obj->matrix);
  {
    u32 displacement = (u32)index * 56U;
    f32 sumX = first.x + second.x;
    f32 sumY = first.y + second.y;
    f32 firstZ = first.z;
    f32 sumZ = firstZ + second.z;
    f32 limit;
    first.x = sumX;
    first.y = sumY;
    first.z = sumZ;
    base = ((MotionEntry *)(displacement + (u32)entries))->factor;
    limit = *(f32 *)0x20DF1C;
    if (base == limit)
    {
      amount = limit;
    }
    else
    {
      amount = base * (limit - factor) / (limit - base);
    }
  }
  if (adjustAll)
  {
    x = x * factor + amount * first.x;
    y = y * factor + amount * first.y;
    z = z * factor + amount * first.z;
  }
  else if (adjustXZ)
  {
    x = x * factor + amount * first.x;
    z = z * factor + amount * first.z;
    y += D_80074BC0 * first.y;
  }
  else
  {
    x += D_80074BC0 * first.x;
    y += D_80074BC0 * first.y;
    z += D_80074BC0 * first.z;
  }
  if (D_80074BB0 != 12 && D_00209890[D_80074BB0].enabled == 1)
  {
    if (y < (*(f32 *)0x20DF20))
    {
      y = (*(f32 *)0x20DF20);
    }
  }
  scale = D_80074BC0;
  obj->velocity.x = x;
  obj->velocity.y = y;
  obj->velocity.z = z;
  __base_D_800453D8 = &D_800453D8;
  (*__base_D_800453D8).velocity.x = obj->velocity.x * scale;
  (*__base_D_800453D8).velocity.y = obj->velocity.y * scale;
  (*__base_D_800453D8).velocity.z = obj->velocity.z * scale;
  (*__base_D_800453D8).velocity.x += D_8007BE68.x * scale;
  (*__base_D_800453D8).velocity.y += D_8007BE68.y * scale;
  (*__base_D_800453D8).velocity.z += D_8007BE68.z * scale;
  __repair_phase_ticks = D_80052774;
  i = 0;
  if (__repair_phase_ticks > 0)
  {
    MotionVec *decaying = &D_8007BE68;
    f32 decay = *(f32 *)0x20DF24;
    mode_1 = __repair_phase_ticks;
    do
    {
      D_8007BE68.x *= decay;
      decaying->y *= decay;
      decaying->z *= decay;
      i++;
    }
    while (i < __repair_phase_ticks);
  }
  {
    f32 dx = D_8007BEB8.x;
    f32 outX;
    f32 outY;
    f32 outZ;
    D_8007BEB8.x = 0.0f;
    outX = D_800453D8.velocity.x + dx;
    outY = D_800453D8.velocity.y + D_8007BEB8.y;
    outZ = D_800453D8.velocity.z + D_8007BEB8.z;
    D_8007BEB8.y = 0.0f;
    D_8007BEB8.z = 0.0f;
    D_800453D8.velocity.x = outX;
    D_800453D8.velocity.y = outY;
    D_800453D8.velocity.z = outZ;
  }
}

