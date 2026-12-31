s32 __osDisableInt(void);
void __osRestoreInt(s32 state);
extern char gOsEventMessages[];
inline static char *inline_fn(char *base, s32 index)
{
  return base + (index * 8);
}

/**
 * Stores an OS event message with interrupts disabled: writes the two
 * words messageWord0/messageWord1 into the 8-byte slot eventIndex of
 * gOsEventMessages, then restores interrupts.
 */
void set_os_event_message(s32 eventIndex, s32 messageWord0, s32 messageWord1)
{
  s32 savedInterruptState;
  char *eventSlot;
  savedInterruptState = __osDisableInt();
  eventSlot = gOsEventMessages;
  eventSlot = inline_fn(eventSlot, eventIndex);
  *((s32 *) (0 + eventSlot)) = messageWord0;
  *((s32 *) (eventSlot + 4)) = messageWord1;
  __osRestoreInt(savedInterruptState);
}
