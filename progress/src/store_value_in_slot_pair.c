/* One slot-pair entry (4 bytes): two halfwords, filled left to right.
 * Tables D_8004ECB4 / D_8004ED0C are only referenced here and in
 * reset_area_entry_slot_state, which zeroes their first entry at level
 * load, so their wider purpose is not proven from the code alone. */
typedef struct
{
  s16 first;
  u16 second;
} SlotPair;
extern SlotPair D_8004ECB4[];
extern SlotPair D_8004ED0C[];

/**
 * Record a value in a slot-pair table: mode 3 selects D_8004ED0C and
 * mode 4 selects D_8004ECB4, both indexed by source[6]. The value
 * (the u16 pointed to by source[0]) goes into the entry's first half
 * if it is still zero, otherwise into its second half. Returns 1 for
 * modes 3/4 and 0 for any other mode. Reached through a pointer/table
 * rather than a direct call.
 */
s32 store_value_in_slot_pair(s32 *source, s32 mode)
{
  SlotPair *slot;
  switch (mode)
  {
    case 3:
      slot = &D_8004ED0C[source[6]];
      break;

    case 4:
      slot = &D_8004ECB4[source[6]];
      break;

    default:
      return 0;

  }
  if (slot->first == 0)
  {
    slot->first = *(*((u16 **) source));
  }
  else
  {
    slot->second = *(*((u16 **) source));
  }
  return 1;
}
