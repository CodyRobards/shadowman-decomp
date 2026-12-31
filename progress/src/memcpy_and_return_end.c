/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
u8 * memcpy(u8 *, u8 *, s32); /* matched callee */
/**
 * Copies num_bytes from src to dst with memcpy and returns the pointer just past the last copied byte
 * (dst + num_bytes), so callers can chain writes into a buffer.
 */
s32 memcpy_and_return_end(u8 *dst, u8 *src, s32 num_bytes) {
    return memcpy(dst, src, num_bytes) + num_bytes;
}
