typedef struct { char p[0x34]; f32 f; char q[0x6C-0x38]; } Rec;
s32 play_sound_at(void *a, s32 b, s32 c);
void set_current_actor(void);
void restore_current_actor(void);
extern Rec gWeaponInfo[];
typedef struct { char pad[0x24]; f32 x, y; } Position;
typedef struct {
  char pad[0x40];
  u8 index;
  char pad41[3];
  u32 flags44, flags48;
  char pad4C[0x54];
  s16 value;
  char padA2[0x66];
  s32 result;
} State;
extern Position *gBody;
extern State *gActor;
void func_8028160C(void)
{
  set_current_actor();
  gBody->y -= *(f32 *)0x214B04;
  gActor->flags44 |= 0x4080;
  gActor->value = (s16)gWeaponInfo[gActor->index].f;
  gActor->flags48 &= ~0x40;
  gActor->result = play_sound_at(&gBody->x, 0x7F, 0xE1);
  restore_current_actor();
}

