typedef struct { u32 hi, lo; } SerialHalf;
typedef struct {
    u32 repaired;
    u32 random;
    SerialHalf serial_mid;
    SerialHalf serial_low;
    u16 deviceid;
    u8 banks;
    u8 version;
    u16 checksum;
    u16 inverted_checksum;
} PfsId;
typedef struct {
    s32 status;
    void *queue;
    s32 channel;
    u8 pad[0x59];
    u8 activebank;
} PfsRepair;

s32 osPfsRawRead(void *, s32, u16, u8 *);
s32 osPfsRawWrite(void *, s32, u16, u8 *, s32);
s32 __osPfsSelectBank(PfsRepair *);
u32 osGetCount(void);

static inline void sum_id_fields(u16 *id, u16 *csum, u16 *icsum) {
    u16 data;
    u32 j;

    *csum = *icsum = 0;
    for (j = 0; j < 28; j += 2) {
        data = *(u16 *)((u8 *)id + j);
        *csum += data;
        *icsum += ~data;
    }
}

#define ERRCK(x) ret = (x); if (ret != 0) return ret

/**
 * Repairs a Controller Pak ID whose bank count or checksums cannot be
 * trusted. It probes banks 0..61 by writing a bank-tagged inverted pattern
 * and reading it back (a bank that aliases bank 0 breaks the pattern),
 * counting how many banks respond. It then builds a fresh ID from the old
 * one — fresh random word, preserved serial, banks = probed count, device
 * bit 0 set when more than one bank exists — recomputes both checksums,
 * writes it to ID blocks 1, 3, 4 and 6, and verifies block 1 readback.
 * Returns 0 on success, a PFS error code (10 if the readback differs).
 */
s32 pfs_repair_id(PfsRepair *pfs, PfsId *oldId, PfsId *newId) {
    s32 ret;
    u8 buffer[32];
    u8 readback[32];
    s32 i;
    s32 bank;
    u16 idBlocks[4];

    if (pfs->activebank != 0) {
        pfs->activebank = 0;
        ERRCK(__osPfsSelectBank(pfs));
    }
    newId->repaired = -1;
    newId->random = osGetCount();
    {
        u32 a, b;
        a = oldId->serial_mid.hi;
        b = oldId->serial_mid.lo;
        newId->serial_mid.hi = a;
        newId->serial_mid.lo = b;
        a = oldId->serial_low.hi;
        b = oldId->serial_low.lo;
        newId->serial_low.hi = a;
        newId->serial_low.lo = b;
    }
    for (bank = 0; bank < 62; bank++) {
        pfs->activebank = bank;
        ERRCK(__osPfsSelectBank(pfs));
        ERRCK(osPfsRawRead(pfs->queue, pfs->channel, 0, buffer));
        buffer[0] = bank | 0x80;
        for (i = 1; i < 32; i++) {
            buffer[i] = ~buffer[i];
        }
        ERRCK(osPfsRawWrite(pfs->queue, pfs->channel, 0, buffer, 0));
        ERRCK(osPfsRawRead(pfs->queue, pfs->channel, 0, readback));
        for (i = 0; i < 32; i++) {
            if (readback[i] != buffer[i]) {
                break;
            }
        }
        if (i != 32) {
            break;
        }
        if (bank > 0) {
            pfs->activebank = 0;
            ERRCK(__osPfsSelectBank(pfs));
            ERRCK(osPfsRawRead(pfs->queue, pfs->channel, 0, buffer));
            if (buffer[0] != 0x80) {
                break;
            }
        }
    }
    pfs->activebank = 0;
    ERRCK(__osPfsSelectBank(pfs));
    { u16 hasMultipleBanks = bank > 0; newId->deviceid = hasMultipleBanks | (oldId->deviceid & 0xFFFE); }
    newId->banks = bank;
    newId->version = oldId->version;
    sum_id_fields((u16 *)newId, &newId->checksum, &newId->inverted_checksum);
    idBlocks[0] = 1;
    idBlocks[1] = 3;
    idBlocks[2] = 4;
    idBlocks[3] = 6;
    for (i = 0; i < 4; i++) {
        ERRCK(osPfsRawWrite(pfs->queue, pfs->channel, idBlocks[i], (u8 *)newId, 1));
    }
    ERRCK(osPfsRawRead(pfs->queue, pfs->channel, 1, buffer));
    for (i = 0; i < 32; i++) {
        if (buffer[i] != ((u8 *)newId)[i]) {
            return 0xA;
        }
    }
    return 0;
}
