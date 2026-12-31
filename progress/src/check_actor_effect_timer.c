s32 forward_actor_sound_command(s32, s32, s32);
extern void *gEffectNodeList;
inline static f32 inline_fn(f32 arg0)
{
  return arg0;
}

/**
 * Searches the active effect-node list for the node belonging to
 * target_id. For effect kinds 6-8 it returns 1 while the node's timer
 * value is at or above the threshold constant, triggers the sound-node
 * manager and returns 2 once the timer drops below it, and returns 0
 * when no eligible node is found.
 */
s32 check_actor_effect_timer(s32 target_id, u32 effect_kind)
{
  f32 *timer_ptr;
  s32 result;
  void *node;
  node = gEffectNodeList;
  if (node != NULL)
  {
    loop_1:
    if ((*((s32 *) (((char *) node) + 0))) != target_id)
    {
      node = *((void **) (((char *) node) + 0x28));
      if (node != NULL)
      {
        goto loop_1;
      }
    }

    if ((node != NULL) && (effect_kind < 9U))
    {
      result = 0;
      if (effect_kind >= 6U)
      {
        timer_ptr = *((f32 **) (((char *) node) + 0x24));
 do { if (timer_ptr != NULL) { result = 1; if (!((*((f32 *) 0x217F28)) <= inline_fn(*timer_ptr))) { forward_actor_sound_command(4, *((s32 *) (((char *) node) + 0)), *((s32 *) (((char *) node) + 8))); return 2; } return 1; } } while (0);
        goto block_9;
      }
      return result;
    }
    goto block_9;
  }
  block_9:
  result = 0;

  return result;
}
