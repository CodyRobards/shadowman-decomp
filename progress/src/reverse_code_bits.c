/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/**
 * Reverses the low bitCount bits of code, building the result bit by bit from the low end. Used by
 * assign_canonical_huffman_codes so Huffman codes can be emitted MSB-first.
 */
s32 reverse_code_bits(u32 code, s32 bitCount) {
  s32 temp_a1;
  u16 bitsRemaining;
  s32 reversed;
  u32 remainingCode;
  remainingCode = code;
  bitsRemaining = bitCount - 1;
  reversed = 0;
  if ((bitsRemaining & 0xFF) != 0xFF)
  {
    do
    {
      reversed *= 2;
      if (remainingCode & 1)
      {
        reversed |= 1;
      }
      bitsRemaining = bitsRemaining - 1;
      remainingCode = remainingCode >> 1;
    }
    while ((bitsRemaining & 0xFF) != 0xFF);
  }
  return reversed;
}


