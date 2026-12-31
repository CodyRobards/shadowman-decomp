s32 play_sound();
s32 play_sound_at(void *, s32, s32);
s32 stop_sound(s32);
extern s32 D_8002DC40;
extern void *gDefaultListHead;
extern s32 gFrameCounters;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec;
inline static s8 *inline_fn(void *arg0)
{
  return (s8 *) arg0;
}

/**
 * Updates a sliding moving platform: state 0 captures the start position when the tracked target actor
 * is near and starts the loop sound; state 1 slides it to the far end, state 2 slides it back, and
 * state 3 waits until the target moves away. Position is the start plus the offset direction scaled by
 * travel distance and rotated by the object's matrix.
 */
void update_sliding_platform(void *arg0)
{
  f32 sp10[3];
  f32 sp20[3];
  f32 temp_a3;
  f32 temp_ft0;
f32 __repair_phase_temp_ft0;
  f32 temp_ft0f;
  f32 temp_ft1;
  f32 temp_fv0;
  f32 __repair_phase_temp_fv0;
  f32 temp_fv0f;
  f32 temp_fv0f_2;
  f32 var_fv1f;
  s32 temp_a0;
  u8 temp_v0;
  s32 temp_v1;
  void *obj;
  void *temp_s0_2;
  void *temp_s0_3;
  void *state;
  void *temp_s2;
  void *var_a0;
  void *var_v1;
  Vec *vp;
  obj = *((s32 **) (((s8 *) arg0) + 8));
  temp_v0 = ((u32) ((*((u16 *) (inline_fn(arg0) + 0x14))) - 0x12D)) < 2U;
  state = *((s32 **) (inline_fn(obj) + 0x6C));
  temp_s2 = *((s32 **) (inline_fn(arg0) + 0xC));
  if ((*((s32 **) (inline_fn(state) + 0x20))) == NULL)
  {
    var_v1 = gDefaultListHead;
    if (var_v1 != NULL)
    {
      for (;;)
      {
        if ((*((s32 *) (inline_fn(var_v1) + 0x18))) == 2)
        {
          if ((*((s16 *) (inline_fn(var_v1) + 0x14))) == 0x12B)
          {
            *((s32 **) (inline_fn(state) + 0x20)) = var_v1;
          }
          else
          {
            goto block_7;
          }
        }
        else
        {
          block_7:
          var_v1 = *((s32 **) (inline_fn(var_v1) + 0));

          if (var_v1 != NULL)
          {
            continue;
          }
        }
        break;
      }

    }
    var_a0 = NULL;
    if ((*((s32 **) (inline_fn(state) + 0x20))) != NULL)
    {
      var_a0 = *((s32 **) (inline_fn(*((s32 **) (inline_fn(state) + 0x20))) + 8));
    }
  }
  else
  {
    var_a0 = *((s32 **) (inline_fn(*((s32 **) (inline_fn(state) + 0x20))) + 8));
  }
  temp_v1 = *((s32 *) (inline_fn(state) + 0));
  switch (temp_v1)
  {
    case 3:
      if (var_a0 != NULL)
    {
      temp_fv0f = fabsf((*((f32 *) (inline_fn(obj) + 0x2C))) - (*((f32 *) (inline_fn(var_a0) + 8))));
    }
    else
    {
      temp_fv0f = 0.0f;
    }
      if ((*((f32 *) 0x202E44)) < temp_fv0f)
    {
      *((s32 *) (inline_fn(state) + 0)) = 2;
      if (temp_v0 & 0xFF)
      {
        temp_s0_2 = obj + 0x24;
        play_sound(0x19A, temp_s0_2, 0);
        *((s32 *) (inline_fn(state) + 0x1C)) = play_sound_at(temp_s0_2, 0x7F, 0x19B);
      }
    }
      break;

    case 0:
      if (var_a0 != NULL)
    {
      temp_fv0 = fabsf((*((f32 *) (inline_fn(obj) + 0x2C))) - (*((f32 *) (inline_fn(var_a0) + 8))));
    }
    else
    {
      temp_fv0 = *((f32 *) 0x202E48);
    }
      if (temp_fv0 < (*((f32 *) 0x202E4C)))
    {
      *((f32 *) (inline_fn(state) + 0x18)) = 0.0f;
      *((s32 *) (inline_fn(state) + 4)) = (s32) (*((f32 *) (inline_fn(obj) + 0x28)));
      *((s32 *) (inline_fn(state) + 8)) = (s32) (*((f32 *) (inline_fn(obj) + 0x2C)));
      temp_a3 = *((f32 *) (inline_fn(obj) + 0x24));
      vp = (Vec *) (inline_fn(state) + 0xC);
      *vp = *((Vec *) (inline_fn(obj) + 0x24));
      if (temp_v0 & 0xFF)
      {
        temp_s0_3 = obj + 0x24;
        do
        {
          play_sound(0x19A, temp_s0_3, 0);
        }
        while (0);
        *((s32 *) (inline_fn(state) + 0x1C)) = play_sound_at(temp_s0_3, 0x7F, 0x19B);
      }
      *((s32 *) (inline_fn(state) + 0)) = 1;
    }
      break;

    case 2:
      temp_fv0f = (*((f32 *) (inline_fn(state) + 0x18))) - (gFrameDelta * (*((f32 *) 0x202E50)));
      D_8002DC40 = 1;
      *((f32 *) (inline_fn(state) + 0x18)) = temp_fv0f;
      if (temp_fv0f <= 0.0f)
    {
      *((f32 *) (inline_fn(state) + 0x18)) = 0.0f;
      *((s32 *) (inline_fn(state) + 0)) = 0;
      temp_a3 = *((f32 *) (inline_fn(state) + 0xC));
      vp = (Vec *) (inline_fn(obj) + 0x24);
      *vp = *((Vec *) (inline_fn(state) + 0xC));
      if (1)
      {
        if (temp_v0 & 0xFF)
        {
          play_sound(0x199, obj + 0x24, 0);
          temp_a0 = *((s32 *) (inline_fn(state) + 0x1C));
          if (temp_a0 != 0)
          {
            stop_sound(temp_a0);
          }
        }
      }
    }
    else
    {
      f32 var_fv1f_a1;
      f32 temp_ft1_a1;
      f32 temp_ft0f_a1;
      var_fv1f_a1 = temp_fv0f;
      var_fv1f_a1 *= *((f32 *) (inline_fn(temp_s2) + 0xC));
      sp10[0] = var_fv1f_a1;
      sp10[1] = (*((f32 *) (inline_fn(state) + 0x18))) * (*((f32 *) (inline_fn(temp_s2) + 0x10)));
      sp10[2] = (*((f32 *) (inline_fn(state) + 0x18))) * (*((f32 *) (inline_fn(temp_s2) + 0x14)));
      temp_ft1_a1 = *((f32 *) (inline_fn(sp10) + 4));
      temp_ft0f_a1 = *((f32 *) (inline_fn(sp10) + 8));
      temp_ft0 = ((var_fv1f_a1 * (*((f32 *) (inline_fn(obj) + 0x34)))) + (temp_ft1_a1 * (*((f32 *) (inline_fn(obj + 0x34) + 4))))) + (temp_ft0f_a1 * (*((f32 *) (inline_fn(obj + 0x34) + 8))));
      sp20[0] = temp_ft0;
      sp20[1] = ((var_fv1f_a1 * (*((f32 *) (inline_fn(obj + 0x34) + 0xC)))) + (temp_ft1_a1 * (*((f32 *) (inline_fn(obj + 0x34) + 0x10))))) + (temp_ft0f_a1 * (*((f32 *) (inline_fn(obj + 0x34) + 0x14))));
      sp20[2] = ((var_fv1f_a1 * (*((f32 *) (inline_fn(obj + 0x34) + 0x18)))) + (temp_ft1_a1 * (*((f32 *) (inline_fn(obj + 0x34) + 0x1C))))) + (temp_ft0f_a1 * (*((f32 *) (inline_fn(obj + 0x34) + 0x20))));
      *((f32 *) (inline_fn(obj) + 0x24)) = (f32) ((*((f32 *) (inline_fn(state) + 0xC))) + temp_ft0);
      *((f32 *) (inline_fn(obj) + 0x28)) = (f32) ((*((f32 *) (inline_fn(state) + 0x10))) + sp20[1]);
      *((f32 *) (inline_fn(obj) + 0x2C)) = (f32) ((*((f32 *) (inline_fn(state) + 0x14))) + sp20[2]);
      break;
    }
      break;

    case 1:
      temp_fv0 = (f32)*((s32 *)(inline_fn(&gFrameCounters)+4));
      temp_fv0 *= *((f32 *)0x202E54);
      __repair_phase_temp_fv0 = (*((f32 *) (inline_fn(state) + 0x18))) + temp_fv0;
      temp_fv0f_2 = *((f32 *) 0x202E58);
      do
    {
      D_8002DC40 = temp_v1;
    }
    while (0);
      *((f32 *) (inline_fn(state) + 0x18)) = __repair_phase_temp_fv0;
      if (temp_fv0f_2 <= __repair_phase_temp_fv0)
    {
      *((s32 *) (inline_fn(state) + 0)) = 3;
      *((f32 *) (inline_fn(state) + 0x18)) = temp_fv0f_2;
      if (temp_v0 & 0xFF)
      {
        play_sound(0x19C, obj + 0x24, 0);
        temp_a0 = *((s32 *) (inline_fn(state) + 0x1C));
        if (temp_a0 != 0)
        {
          stop_sound(temp_a0);
        }
      }
    }
      var_fv1f = *((f32 *) (inline_fn(state) + 0x18));
      var_fv1f *= *((f32 *) (inline_fn(temp_s2) + 0xC));
      sp10[0] = var_fv1f;
    sp10[1] = (*((f32 *) (inline_fn(state) + 0x18))) * (*((f32 *) (inline_fn(temp_s2) + 0x10)));
      sp10[2] = (*((f32 *) (inline_fn(state) + 0x18))) * (*((f32 *) (inline_fn(temp_s2) + 0x14)));
      temp_ft1 = *((f32 *) (inline_fn(sp10) + 4));
      temp_ft0f = *((f32 *) (inline_fn(sp10) + 8));
      __repair_phase_temp_ft0 = ((var_fv1f * (*((f32 *) (inline_fn(obj) + 0x34)))) + (temp_ft1 * (*((f32 *) (inline_fn(obj + 0x34) + 4))))) + (temp_ft0f * (*((f32 *) (inline_fn(obj + 0x34) + 8))));
      sp20[0] = __repair_phase_temp_ft0;
      sp20[1] = ((var_fv1f * (*((f32 *) (inline_fn(obj + 0x34) + 0xC)))) + (temp_ft1 * (*((f32 *) (inline_fn(obj + 0x34) + 0x10))))) + (temp_ft0f * (*((f32 *) (inline_fn(obj + 0x34) + 0x14))));
      sp20[2] = ((var_fv1f * (*((f32 *) (inline_fn(obj + 0x34) + 0x18)))) + (temp_ft1 * (*((f32 *) (inline_fn(obj + 0x34) + 0x1C))))) + (temp_ft0f * (*((f32 *) (inline_fn(obj + 0x34) + 0x20))));
      *((f32 *) (inline_fn(obj) + 0x24)) = (f32) ((*((f32 *) (inline_fn(state) + 0xC))) + __repair_phase_temp_ft0);
      *((f32 *) (inline_fn(obj) + 0x28)) = (f32) ((*((f32 *) (inline_fn(state) + 0x10))) + sp20[1]);
      *((f32 *) (inline_fn(obj) + 0x2C)) = (f32) ((*((f32 *) (inline_fn(state) + 0x14))) + sp20[2]);
      break;

  }

}



