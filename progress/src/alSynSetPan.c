void *__alloc_param();

/* Queues a pan change for a voice. If the voice has a unit (voice+8) and a
 * parameter block can be allocated, the block gets type 0xC, the pan value
 * (low byte), a time of the synth's time (+0x1C) plus the unit's +0xD8
 * field, and no next link. The unit's owner (unit+0xC) then gets it through
 * its handler (owner+8, msg 3).
 * voiceUnit/offsetOrOwner are reused as scratch for the type constant, the
 * pan value and the handler pointer: that reuse is what the original
 * register allocation does, and spelling it out keeps the match. */
void alSynSetPan(void *synth, void *voice, s32 pan)
{
  s32 (*voiceUnit)(void *, s32, void *);
  s32 startTime;
  s32 panValue;
  void *event;
  void *offsetOrOwner;
  void *voiceArg;
  void *synthArg;

  voiceArg = voice;
  voiceUnit = *((s32 (**)(void *, s32, void *)) (((char *) voiceArg) + 8));
  synthArg = synth;
  panValue = pan;
  if (voiceUnit != NULL)
  {
    event = __alloc_param();
    if (event != NULL)
    {
      voiceUnit = *((s32 (**)(void *, s32, void *)) (((char *) voiceArg) + 8));
      startTime = *((s32 *) (((char *) synthArg) + 0x1C));
      offsetOrOwner = *((void **) (((char *) voiceUnit) + 0xD8));
      *((s16 *) (((char *) event) + 8)) = 0xC;
      voiceUnit = (s32 (*)(void *, s32, void *)) 0xC;
      do
      {
#ifdef PORT
        *((s32 *) (((char *) event) + 0xC)) = panValue & 0xFF;
        *((s32 *) (((char *) event) + 0)) = 0;
        startTime += (s32) (long) offsetOrOwner;
#else
        voiceUnit = (s32 (*)(void *, s32, void *)) (panValue & 0xFF);
        do { *((s32 (**)(void *, s32, void *)) (((char *) event) + 0xC)) = voiceUnit; *((s32 *) (((char *) event) + 0)) = 0; } while (0);
        startTime += offsetOrOwner;
#endif
        *((s32 *) (((char *) event) + 4)) = startTime;
      }
      while (0);
      voiceUnit = *((s32 (**)(void *, s32, void *)) (((char *) voiceArg) + 8));
      offsetOrOwner = *((void **) (((char *) voiceUnit) + 0xC));
      voiceUnit = *((s32 (**)(void *, s32, void *)) (((char *) offsetOrOwner) + 8));
      voiceUnit(offsetOrOwner, 3, event);
    }
  }
}
