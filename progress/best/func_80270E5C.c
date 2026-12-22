typedef struct Entity Entity;
struct Entity
{
  u8 unk00[0x18];
  s16 unk18;
  u8 unk1A[2];
  u16 effect;
  u8 unk1E[4];
  s16 unk22;
  u8 unk24[0x14];
  u8 unk38;
  u8 unk39[2];
  u8 reaction;
  u8 unk3C[4];
  u8 kind;
  u8 unk41[3];
  u32 flags;
  u32 flags48;
  u8 unk4C[3];
  s8 unk4F;
  u8 unk50[4];
  s8 unk54;
  u8 unk55;
  s8 unk56;
  u8 unk57[3];
  s16 health;
  u8 unk5C[0xB0];
  Entity *linked;
};
typedef struct 
{
  u8 unk00[4];
  u16 health;
  u8 unk06[2];
  s16 threshold;
  u8 unk0A[0x1B];
  u8 resistance;
  u8 unk26[0x46];
} EntityType;
extern Entity *D_8007AFF8;
extern EntityType D_212078[];
extern u8 D_8007DB80;
void func_80270090(u8);
void func_80274468(void);
void func_80274574(s32);
void func_80274A3C(Entity *);
void func_802753F0(void);
s32 func_802BA1A0(s32);
void func_80270E5C(void)
{
  Entity *linked;
  EntityType *types;
  EntityType *types_1;
  EntityType *types_2;
  s32 reaction;
  s32 kind;
  u32 flags;
  u32 flags48;
  f32 damage;
  f32 damage_1;
  f32 resistance;
  f32 health;
  s16 healthPercent;
  s32 threshold;
  D_8007AFF8->flags48 &= ~0x10000;
  if (!D_8007AFF8->effect)
  {
    return;
  }
  if (((D_8007AFF8->kind == 0x26) && (D_8007AFF8->unk38 == 2)) && (D_8007AFF8->flags & 0x10000000))
  {
    func_80274A3C(D_8007AFF8);
  }
  if (D_8007AFF8->flags & 0x10000)
  {
    goto clearEffect;
  }
  (void) (&kind);
  kind = D_8007AFF8->kind;
  if ((kind != 8) && (kind != 0x33))
  {
    func_802753F0();
  }
  (void) (&reaction);
  reaction = D_8007AFF8->reaction;
  if (!reaction)
  {
    (void) (&linked);
    linked = D_8007AFF8->linked;
    if (linked != NULL)
    {
      u16 effect = linked->effect & 2;
      linked->effect = effect;
      if (!effect)
      {
        goto clearEffect;
      }
    }
    func_80274574(-1);
    goto clearEffect;
  }
  types = D_212078;
  resistance = (f32) (100 - types[D_8007AFF8->kind].resistance);
  damage_1 = *((f32 *) 0x213F90);
  damage = (((f32) D_8007AFF8->effect) * resistance) * damage_1;
  damage *= *((f32 *) 0x213F94);
  if ((reaction == 0xE) && (!(D_8007AFF8->flags & 0x2000)))
  {
    damage = (f32) D_8007AFF8->health;
  }
  if (D_8007DB80 == 1)
  {
    damage = (f32) D_8007AFF8->health;
  }
  health = ((f32) D_8007AFF8->health) - damage;
  flags48 = D_8007AFF8->flags48 | 0x10000;
  D_8007AFF8->flags48 = flags48;
  *((volatile s16 *) (&D_8007AFF8->health)) = (s16) ((s32) health);
  if (flags48 & 0x800)
  {
    types_1 = D_212078;
    healthPercent = ((s16) types_1[D_8007AFF8->kind].health) / 100;
    if ((healthPercent * 20) >= D_8007AFF8->health)
    {
      D_8007AFF8->flags48 = flags48 & (~0x800);
    }
  }
  if (D_8007AFF8->kind == 0x21)
  {
    D_8007AFF8->unk18 = -1;
    D_8007AFF8->unk22 = -1;
    D_8007AFF8->unk4F = 0;
  }
  if (D_8007AFF8->health > 0)
  {
    (void) (&flags);
    flags = D_8007AFF8->flags;
    if (!(flags & 0x4000))
    {
      u32 thresholdMask = ~0x80000U;
      (void)&thresholdMask;
      {
        s32 andMask = ~1;
        andMask &= flags; flags = andMask;
      }
      types_2 = D_212078;
      threshold = types_2[D_8007AFF8->kind].threshold;
      flags &= thresholdMask;
      D_8007AFF8->flags = flags;
      if (((f32) threshold) <= damage)
      {
        D_8007AFF8->flags = flags | 0x80000;
        D_8007AFF8->flags48 &= ~0x4000;
      }
      {
        Entity *current = *(Entity **)0x8007AFF8;
        (void)&current;
        if (!(current->flags & 0x80000))
        {
          if (current->reaction == 0x13)
          {
            current->effect = 0;
            return;
          }
        }
      }
      if (D_8007AFF8->flags48 & 0x4000)
      {
        *(s16 *)&D_8007AFF8->effect = 0;
        return;
      }
      D_8007AFF8->unk54 = 0;
      func_80270090(0xC);
    }
  }
  else
  {
    if ((func_802BA1A0(D_8007AFF8->kind) == 1) && (D_8007AFF8->unk56 != 2))
    {
      D_8007AFF8->flags |= 0x2000;
    }
    if ((D_8007AFF8->flags & 0x2000) && ((D_8007AFF8->unk56 != 3) || (func_802BA1A0(D_8007AFF8->kind) == 1)))
    {
      D_8007AFF8->flags48 &= ~0x4000;
      D_8007AFF8->flags &= ~1;
      func_80270090(0xE);
    }
    else
    {
      D_8007AFF8->unk54 = 0;
      func_80270090(0);
      D_8007AFF8->flags &= ~2;
      func_80274468();
    }
    D_8007AFF8->health = 0;
  }
  clearEffect:
  D_8007AFF8->effect = 0;

}

