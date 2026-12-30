typedef struct { u8 bits; u8 pad[3]; u8 *in; u8 *out; u8 *end; u32 buf; u8 t0[0x100]; u8 t1[0x100]; u8 t2[0x100]; } Unp;
void unpack_init(void *, s32, void *);
void unpack_build_table(void *, s32, void *);
s32 unpack_read_bits(s32, void *);
s32 unpack_decode(void *, void *);
/* Decompresses one packed archive entry into the output buffer: initialises the
   bitstream state from the header, then per block rebuilds the three Huffman
   tables (literal run length, match distance, match length), reads how many
   literal/match pairs follow, and emits them until the output is full. */
void unpack_stream(void *header, s32 output, void *state_buffer)
{
  Unp *state = state_buffer;
  u16 pairs_left;
  u16 run_length;
  u8 *match_source;
  u32 t;
  unpack_init(header, output, state);
  unpack_read_bits(2, state);
  while (state->out < state->end)
  {
    unpack_build_table(state->t0, 0x10, state);
    unpack_build_table(state->t1, 0x10, state);
    unpack_build_table(state->t2, 0x10, state);
    pairs_left = unpack_read_bits(0x10, state);
    goto lit;
match:
      match_source = state->out - ((u16)unpack_decode(state->t1, state) + 1);
      run_length = unpack_decode(state->t2, state) + 2;
      do { do { do { while (run_length--)
        *state->out++ = *match_source++; } while (0); } while (0); } while (0);
lit:
      run_length = unpack_decode(state->t0, state);
      while (run_length--)
        *state->out++ = *state->in++;
      state->buf = (((state->in[2] << 16) + (state->in[1] << 8) + state->in[0]) << state->bits) + (state->buf & ((1 << state->bits) - 1));
    if (--pairs_left) goto match;
  }
}
