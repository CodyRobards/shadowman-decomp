typedef struct { char pad[0x24]; f32 x; char pad2[4]; f32 z; } P;
typedef struct { char pad[4]; f32 x; f32 y; f32 z; char pad2[0x34 - 0x10]; } V;
typedef struct { char p0[0xC]; u16 *list; char p1[0x90 - 0x10]; u16 cur; char p2[2]; u16 count; s16 unk96; char p3[0x9E - 0x98]; s16 unk9E; char p4[2]; s16 unkA2; char p5[0xB0 - 0xA4]; f32 bx, by, bz; } S;
extern P D_80075568;
extern V *D_80036944;
extern S *D_8007AFF8;
extern f32 fabsf(f32);
void func_8028DFC0(void)
{
  V *__base_D_80036944;
  S *s;
  u16 *temp;
  V *temp_v1;
  V *temp_v0_2;
  u16 var_a2;
  u16 temp_t2;
  s16 var_a3;
  s16 temp_v0;
  u16 *var_a1;
  f32 var_fv1f;
  f32 temp_fv1;
  P *__base_D_80075568;
  int __repair_literal;
  {
    var_a1 = D_8007AFF8->list;
    D_8007AFF8->unk96 = 0;
    loop_goto_2:
    {
      do { do { do { var_a2 = *var_a1; } while (0); } while (0); } while (0);
      do { var_a3 = 0; } while (0);
    }
    if (0)
    {
      goto loop_goto_2;
    }
  }
  if (var_a1 != NULL)
  {
    var_fv1f = *((f32 *) 0x2154F8);
    temp_t2 = var_a2;
    __repair_literal = 0;
    if (((s32) (D_8007AFF8->count)) >= __repair_literal)
    {
      do { __base_D_80075568 = &D_80075568; } while (0);
      __base_D_80036944 = D_80036944;
      do { do { do { s = D_8007AFF8; } while (0); } while (0); } while (0);
      loop_goto_1:
      {
        temp_v1 = (V *)((((s16) (*(volatile u16 *)var_a1)) * 0x34));
        temp_v1 = (V *)((char *)temp_v1 + (s32)__base_D_80036944);
        temp_fv1 = fabsf(__base_D_80075568->x - temp_v1->x) + fabsf(__base_D_80075568->z - temp_v1->z);
        var_a1 += 1;
        if (temp_fv1 < var_fv1f)
        {
          var_fv1f = temp_fv1;
          var_a2 = temp_t2;
          if (var_a3 <= (s->count - 1))
          {
            do { do { do { var_a2 = *var_a1; } while (0); } while (0); } while (0);
          }
          do { temp_v0_2 = (V *)((((s16) var_a2) * 0x34) + ((s32)__base_D_80036944)); } while (0);
          s->bx = temp_v0_2->x;
          s->by = temp_v0_2->y;
          s->bz = temp_v0_2->z;
        }
        temp_v0 = var_a3 + 1;
        var_a3 = (int) temp_v0;
      }
      if (((s32) temp_v0) <= ((s32) ((s = D_8007AFF8)->count)))
      {
        goto loop_goto_1;
      }
    }
    if (((s16) var_a2) != (D_8007AFF8->cur))
    {
      D_8007AFF8->unkA2 = 0;
      D_8007AFF8->unk9E = 0;
      D_8007AFF8->cur = var_a2;
    }
  }
}
