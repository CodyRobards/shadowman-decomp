typedef struct { f32 x; f32 y; f32 z; } Vec3_793C;
typedef struct {
  u8 pad0[0x24];
  f32 radius;
  u8 pad28[8];
  f32 active;
  u8 pad34[0x20];
  Vec3_793C pos;
} Src793C;
typedef struct {
  s8 type;
  u8 pad1[0xB];
  Vec3_793C pos;
  s32 owner;
  s32 unk1C;
  s32 unk20;
} Elem793C;
typedef struct { u8 pad0[0x24]; Vec3_793C pos; } Obj793C;
extern u32 gEffectContactCount;
extern Elem793C gEffectContacts[];
extern s32 gEffectContactIndex;
extern Vec3_793C gEffectContactPos;
extern Src793C *gCurEffectOwner;

/**
 * If the current effect owner is active and an object's position is within its radius, records the
 * owner's position as the latest effect contact and appends a type-2 contact entry (owner id supplied
 * by the caller) to gEffectContacts, up to 10 entries. Called through a pointer/table during effect
 * collision sweeps.
 */
void record_effect_contact_in_radius(s32 arg0, Obj793C *arg1)
{
  Src793C *src;
  f32 dx;
  f32 dy;
  f32 dz;
  src = gCurEffectOwner;
  if (src->active != 0.0f)
  {
    dx = arg1->pos.x - src->pos.x;
    dy = arg1->pos.y - src->pos.y;
    dz = arg1->pos.z - src->pos.z;
    if (dx * dx + dy * dy + dz * dz < src->radius * src->radius)
    {
      gEffectContactPos = src->pos;
      gEffectContactIndex = 0;
      if (gEffectContactCount < 10)
      {
        gEffectContacts[gEffectContactCount].type = 2;
        gEffectContacts[gEffectContactCount].pos = src->pos;
        gEffectContacts[gEffectContactCount].unk1C = 0;
        gEffectContacts[gEffectContactCount].owner = arg0;
        gEffectContactCount++;
      }
    }
  }
}

