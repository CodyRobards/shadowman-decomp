inline static int stack_entry_byte_offset(s32 index)
{
  return index * 4;
}

/**
 * Pops one value from the script interpreter's value stack in the state block at scriptState: the
 * stack-top index lives at +0x3C, entries (s32) start at +0x14, and the popped entry is returned
 * after decrementing the top.
 */
s32 pop_script_stack_value(void *scriptState)
{
  s32 stackTopIndex;
  s32 poppedValue;
  stackTopIndex = *((s32 *) (((char *) scriptState) + 0x3C));
  poppedValue = *((s32 *) ((((char *) scriptState) + stack_entry_byte_offset(stackTopIndex)) + 0x14));
  *((s32 *) (((char *) scriptState) + 0x3C)) = stackTopIndex - 1;
  return poppedValue;
}
