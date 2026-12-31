s32 handle_sound_event(void *, s32);
s32 alEvtqNextEvent(void *, void *);
s32 queue_timed_event(void *, s16 *, s32);
/**
 * Pumps the sound player's event queue at player+0x14: handles the current event at player+0x28
 * (type-5 frame events are instead re-queued after the delay at player+0x48), then pulls the next
 * event with alEvtqNextEvent. That call returns the head timed event's delay (0 when empty); once
 * nonzero it is stored at player+0x4C, added to the total at player+0x50 and returned, telling the
 * caller how long until the next timed event is due. Called through a pointer, with no direct callers.
 */
s32 process_sound_event_queue(void *player)
{
  struct { s16 frame; volatile s32 pad[3]; } a;
  s32 nextEventDelay;
  s16 *currentEventType;
  for (;;)
  {
    u8 *playerBytes = (u8 *) player;
    currentEventType = (s16 *) (playerBytes + 0x28);
    if ((*currentEventType) == 5)
    {
      a.frame = 5;
      queue_timed_event(playerBytes + 0x14, &a.frame, *((s32 *) (playerBytes + 0x48)));
    }
    else
    {
      handle_sound_event(player, (s32) (playerBytes + 0x28));
    }
    nextEventDelay = alEvtqNextEvent(playerBytes + 0x14, playerBytes + 0x28);
    *((s32 *) (playerBytes + 0x4C)) = nextEventDelay;
    if (*((s32 *) (playerBytes + 0x4C)) != 0)
    {
      *((s32 *) (playerBytes + 0x50)) += *((s32 *) (playerBytes + 0x4C));
      return *((s32 *) (playerBytes + 0x4C));
    }
  }
}

