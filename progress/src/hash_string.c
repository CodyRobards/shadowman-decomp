extern s32 str_len(u8 *);

/**
 * Hashes a name string for lookups (sounds and spawned objects are resolved by hash): only
 * alphanumeric characters contribute, lowercase is folded to uppercase, and each character rotates the
 * hash left and a length-derived key right by a varying amount.
 */
u32 hash_string(u8 *name) {
    u32 rotKey;
    u32 hash;
    u32 len;
    u32 index;
    u32 ch;
    u32 shiftCount;
    
    u32 hTopBit;
u32 __repair_phase_t;

    len = str_len(name);
    rotKey = (len << 13) | len;
    hash = 0;
    for (index = 0; index < len; index++) {
        ch = name[index];
        if (ch < 0x30) continue;
        if (ch - 0x3A < 7) continue;
        if (ch - 0x5B < 6) continue;
        if (ch >= 0x7B) continue;
        if (ch - 0x61 < 0x1A) {
            ch &= 0xDF;
        }
        hash ^= ch << (index & 7);
        hash ^= rotKey;
        shiftCount = (ch + index) & 7;
        {
            u32 c_1;
            for (c_1 = 0; c_1 < shiftCount; c_1++) {
                hTopBit = hash & 0x80000000;
                hash <<= 1;
                do { if (hTopBit) {
                    hash |= 1;
                } else {
                    hash &= ~1;
                }
                __repair_phase_t = rotKey & 1;
                rotKey >>= 1; } while (0);
                if (__repair_phase_t) {
                    rotKey |= 0x80000000;
                } else {
                    rotKey &= 0x7FFFFFFF;
                }
            }
        }
    }
    return hash;
}
