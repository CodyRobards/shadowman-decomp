s32 queue_sound(s32, s32, s32);
s32 sound_effect_suppression_active();
s32 random_next();
s32 start_motion(void *, s32, s32, s32, s32, s32);
s32 flag_is_set(s32);
s32 refresh_body_variant(void *);
extern s32 D_80033CE0;
extern s32 D_800458F0;
extern void *gBody;
extern void *D_8007AF84;
extern void *gActor;
typedef struct {
  unsigned char pad_0[24];
  int field_18;
  float field_1C;
  int field_20;
  float field_24;
  float field_28;
  float field_2C;
  unsigned char pad_30[52];
  void *field_64;
} __repair_record_D_8006A4FC;
/**
 * Per-frame/table handler for the current body and actor, dispatched on the effect state word
 * D_800458F0: in state 1 it calls refresh_body_variant on the body; in state 0 it clears the body's
 * sub-object fields if D_80033CE0 is set, resets the body height (and, when flag 0x20 is set, its
 * position from constants and motion 3 via start_motion), otherwise counts down the actor's s16 timer
 * at +0x9C — resetting it to 500 and sending a random effect message (6 or 7) when the actor float at
 * +0x80 is below its threshold and flag 0x1A is set. In other states it sets D_80033CE0 and reloads
 * the timer. It finally c
 */
void update_actor_body_timers(void)
{
  s32 effectId;
  f32 savedBodyHeight;
  s16 timerValue;
  s32 randomPick;
  void *actor;
  if (D_800458F0 == 1)
  {
    refresh_body_variant(gBody);
  }
  if (D_800458F0 == 0)
  {
    if (D_80033CE0 != 0)
    {
      *((s16 *) (((char *) ((__repair_record_D_8006A4FC *) gBody)->field_64) + 0xC)) = 0;
      *((s16 *) (((char *) ((__repair_record_D_8006A4FC *) gBody)->field_64) + 0xE)) = 0;
      D_80033CE0 = 0;
      *((s16 *) (((char *) ((__repair_record_D_8006A4FC *) gBody)->field_64) + 0x10)) = 0;
    }
    ((__repair_record_D_8006A4FC *) gBody)->field_1C = (savedBodyHeight = *((f32 *) 0x214EC0));
    if (flag_is_set(0x20) != 0)
    {
      if ((*((s16 *) (((char *) D_8007AF84) + 4))) != 3)
      {
        start_motion(gBody, *((s32 *) (((char *) gActor) + 0x10C)), 3, 0, 0, 2);
      }
      ((__repair_record_D_8006A4FC *) gBody)->field_24 = *((f32 *) ((f32 *) 0x214EC4));
      ((__repair_record_D_8006A4FC *) gBody)->field_28 = *((f32 *) ((f32 *) 0x214EC8));
      ((__repair_record_D_8006A4FC *) gBody)->field_2C = *((f32 *) ((f32 *) 0x214ECC));
      ((__repair_record_D_8006A4FC *) gBody)->field_18 = 0;
      ((__repair_record_D_8006A4FC *) gBody)->field_1C = savedBodyHeight;
      ((__repair_record_D_8006A4FC *) gBody)->field_20 = 0;
      return;
    }
    actor = gActor;
    if ((*((s16 *) (((char *) actor) + 0x9C))) > 0)
    {
      if (sound_effect_suppression_active() == 0)
      {
        timerValue = ((u16) (*((s16 *) (((char *) gActor) + 0x9C)))) - 1;
        *((s16 *) (((char *) gActor) + 0x9C)) = timerValue;
        goto block_21;
      }
      goto block_21;
    }
    if ((*((f32 *) (((char *) gActor) + 0x80))) < (*((f32 *) 0x214ED0)))
    {
      if (flag_is_set(0x1A) != 0)
      {
        *((s16 *) (((char *) gActor) + 0x9C)) = 0x1F4;
        if (flag_is_set(0x10) == 0)
        {
          (void)&randomPick;
          randomPick = random_next() % 2;
          effectId = 6;
          if (randomPick != 0)
          {
            if (randomPick == 1)
            {
              effectId = 7;
              queue_sound(effectId, 0x3F, 0x7FFF);
            }
          }
          else
          {
            queue_sound(effectId, 0x3F, 0x7FFF);
          }
        }
      }
      else
      {
        goto block_21;
      }
    }
    goto block_22;
  }
  D_80033CE0 = 1;
  timerValue = 0x1F4;
  *((s16 *) (((char *) gActor) + 0x9C)) = timerValue;

  block_21:
  block_22:
  if ((*((u16 *) (((char *) gActor) + 0x1C))) != 0)
  {
    *((u16 *) (((char *) gActor) + 0x1C)) = 0U;
    if (sound_effect_suppression_active() == 0)
    {
      queue_sound(8, 0x3F, 0x7FFF);
    }
  }
}

