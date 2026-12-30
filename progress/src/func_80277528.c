typedef struct 
{
  u8 pad0[0xC];
  s32 unkC;
  u8 pad10[6];
  s16 unk16;
  s16 unk18;
  s16 unk1A;
  u8 pad1C[6];
  s16 unk22;
  s16 unk24;
  u8 pad26[0x16];
  u8 unk3C;
  u8 pad3D[3];
  u8 unk40;
  u8 pad41[3];
  s32 flags;
  u8 pad48[7];
  s8 unk4F;
  u8 pad50[0x1C];
  f32 unk6C;
  f32 unk70;
  f32 unk74;
  f32 unk78;
} S277528;
typedef struct 
{
  s32 unk0;
  f32 unk4;
  f32 unk8;
  f32 unkC;
  u8 pad[0x24];
} E277528;
void actor_enter_state_3(void);
s16 find_visible_node_within_range(s32, f32);
void commit_actor_attack(s32);
extern E277528 *gNodes;
extern s32 *gNodeGoalDistances;
extern s32 gBody;
extern S277528 *gActor;
void func_80277528(s32 arg0)
{
  s16 idx;
  s32 temp;
  s32 temp2;
  idx = find_visible_node_within_range(gBody + 0x24, 2000.0f);
  if (idx >= 0)
  {
    if (gActor->unk24 < 0)
    {
      gActor->unk24 = idx;
    }
    gActor->unk70 = gNodes[idx].unk4;
    gActor->unk74 = gNodes[idx].unk8;
    gActor->unk78 = gNodes[idx].unkC;
    gActor->unk16 = idx;
    gActor->unk1A = idx;
    if ((gActor->unkC == 0) && (gNodeGoalDistances[idx] == (-1)))
    {
      if (gActor->unk40 != 0x21)
      {
        S277528 *obj = gActor;
        s32 t = obj->flags;
        f32 speed = *((f32 *) 0x2142C0);
        obj->unk22 = -1;
        obj->unk16 = -1;
        obj->unk1A = -1;
        obj->unk18 = -1;
        obj->unk4F = 0;
        t &= ~0x800;
        t &= ~0x400;
        do
        {
          do
          {
            obj->flags = t;
          }
          while (0);
        }
        while (0);
        obj->unk6C = speed;
        actor_enter_state_3();
        return;
      }
      gActor->unk22 = (gActor->unk18 = gActor->unk24);
      gActor->unk4F = 6;
    }
    {
      f32 speed;
      do {
        S277528 *obj = gActor;
        speed = *((f32 *) 0x2142C4);
        obj->unk3C = 3;
      } while (0);
      gActor->unk6C = speed;
    }
    temp = gActor->flags & (~0x800);
    temp &= ~0x400;
    *(volatile s32 *) &gActor->flags = temp;
    gActor->flags = temp | 0x40;
    commit_actor_attack(arg0 & 0xFF);
  }
  else
  {
    gActor->unk22 = -1;
    gActor->unk6C = *((f32 *) 0x2142C8);
    temp2 = gActor->flags & (~0x800);
    gActor->flags = temp2 & (~0x400);
    gActor->unk4F = 0;
    actor_enter_state_3();
  }
}


