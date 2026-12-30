s32 randomNext();
void set_current_actor(void);
s32 restore_current_actor(s32);
s32 func_80290320();
extern void *gBody;
extern void *gActor;
typedef struct 
{
  char pad0[0x3B];
  s8 m3B;
  char pad3C[0x8];
  s32 m44;
  s32 m48;
  char pad4C[0x48];
  s16 m94;
  s16 m96;
  char pad98[0x2];
  s16 m9A;
  char pad9C[0x2];
  s16 m9E;
  char padA0[0x10];
  f32 mB0;
  f32 mB4;
  f32 mB8;
  f32 mBC;
  f32 mC0;
  f32 mC4;
  char padC8[0xC];
  f32 mD4;
} Rec_func_802901A4_D_8007AFF8;
typedef struct 
{
  char pad0[0x1C];
  f32 m1C;
  char pad20[0x4];
  f32 m24;
  f32 m28;
  f32 m2C;
} Rec_func_802901A4_D_8006A4FC;
void func_802901A4(void)
{
  void *p8006A4FC;
  f32 temp_f;
  s32 temp_ret;
  s32 temp_ret_2;
  set_current_actor();
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->m9A = 1;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->m44 = (s32) (((Rec_func_802901A4_D_8007AFF8 *) gActor)->m44 | 4);
  p8006A4FC = gBody;
  ((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m28 = (f32) (((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m28 + (*((f32 *) 0x215644)));
  p8006A4FC = gBody;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->mB0 = (f32) ((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m24;
  p8006A4FC = gBody;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->mB4 = (f32) ((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m28;
  p8006A4FC = gBody;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->mB8 = (f32) ((Rec_func_802901A4_D_8006A4FC *) p8006A4FC)->m2C;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->m94 = 0xC8;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->mBC = (f32) ((Rec_func_802901A4_D_8006A4FC *) gBody)->m24;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->mC0 = (f32) ((Rec_func_802901A4_D_8006A4FC *) gBody)->m28;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->mC4 = (f32) ((Rec_func_802901A4_D_8006A4FC *) gBody)->m2C;
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->m9E = 0xC8;
  temp_ret = randomNext(gActor);
  ((Rec_func_802901A4_D_8006A4FC *) gBody)->m1C = (f32) (temp_ret % 360);
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->m44 = (s32) (((Rec_func_802901A4_D_8007AFF8 *) gActor)->m44 & (~2));
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->m48 = (s32) (((Rec_func_802901A4_D_8007AFF8 *) gActor)->m48 & (~0x40));
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->m96 = (s16) ((randomNext() & 0xFF) + 0xFF);
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->m3B = 1;
  func_80290320();
  temp_ret_2 = randomNext();
  ((Rec_func_802901A4_D_8007AFF8 *) gActor)->mD4 = (f32) ((temp_ret_2 % 511) + 0x7F);
  restore_current_actor(temp_ret_2 / 511);
}
