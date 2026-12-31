extern void *gActor;

/**
 * Reports whether the current actor's wait condition is met: for entry mode 1 it tests the byte at
 * actor+0x64, otherwise flag bit 1 on the control block at gActor+0x10C (indexed entry at its +0x30
 * table). Script command 18 and actor state 22 poll this to advance.
 */
s32 is_actor_wait_condition_met(void *actor) {
    s32 ret;
  s32 conditionTrue;
  void *currentControl;
  currentControl = *(void **)((char *)gActor + 0x10C);
  switch (*(s16 *)(((char *)(*(void **)((char *)currentControl + 0x30) + (*(s16 *)((char *)currentControl + 4) * 0x38))) + 0x2E)) {
    case 1:
      if (*(s8 *)((char *)actor + 0x64) == 0)
        goto zero;
      return 1;
    default:
      conditionTrue = 1;
      if (*(u16 *)((char *)currentControl + 0x1C) & 2)
        return conditionTrue;
  }
zero:
  return 0;
}
