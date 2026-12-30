typedef struct Slot
{
  char pad[0x1C];
  void *user;
  s16 prio;
  char pad2[2];
  f32 vol;
  s32 zero28;
  s16 pan;
  s8 flag2e;
  s8 flag2f;
} Slot;
inline static Slot *inline_fn(char *arg0)
{
  return (Slot *) arg0;
}

/**
 * Finds the first free slot in the sndp player's slot array (base pointer at sndp+0x40, count at
 * sndp+0x44, slots 0x30 bytes each) and allocates it to the given sound: stores the sound pointer,
 * sets priority 5, zeroes the word at +0x28, sets volume to the constant at 0x1020F0, flag +0x2E to
 * 0x40 and +0x2F to 0, and computes pan by scaling the sound's byte at +0xD (0..127) by 0x7FFF/127.
 * Returns the slot index, or -1 if the pool is empty or every slot is in use. Called by update_music
 * and start_sound_in_slot_and_find_next_free.
 */
s32 sndp_alloc_sound(void *arg0, void *arg1)
{
  s16 slotIndex;
  Slot *slots;
  s32 slotCount;
  Slot *slot;
  f32 fullVolume;
  s32 priority;
  slotCount = *((s32 *) (((char *) arg0) + 0x44));
  slots = *((Slot **) (((char *) arg0) + 0x40));
  slotIndex = 0;
  if (slotCount <= 0)
  {
    goto no_slot;
  }
  priority = 5;
  fullVolume = *((f32 *) 0x1020F0);
  do
  {
    slot = inline_fn(((char *) slots) + (((s32) slotIndex) * 0x30));
    if (slot->user == NULL)
    {
      slot->user = arg1;
      slot->prio = priority;
      slot->zero28 = 0;
      slot->vol = fullVolume;
      slot->flag2e = 0x40;
      slot->flag2f = 0;
      slot->pan = (s16) (((*((u8 *) (((char *) arg1) + 0xD))) * 0x7FFF) / 127);
      return slotIndex;
    }
    slotIndex++;
  }
  while (slotIndex < (*((s32 *) (((char *) arg0) + 0x44))));
  no_slot:
  return -1;

}

