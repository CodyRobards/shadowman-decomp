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

extern void *gDisplayListPosLayer0;
extern void *gDisplayListPos;
extern void *gDisplayListPosLayer2;
extern s32 gPendingOtherModeLMask;

/**
 * Flush pending SETOTHERMODE_L (0xD9) changes into the display lists.
 *
 * requestMask selects the layers to flush this call (one low bit and one
 * high bit per layer). For each selected layer, any pending bits in
 * gPendingOtherModeLMask are turned into a 0xD9 packet appended to that
 * layer's display list (bit 0x400 = set, bit 0x20000 = clear in the
 * inverted mode word), and the pending bits are cleared. Layers with
 * nothing pending, or not requested, emit nothing.
 */
void flush_pending_other_mode_l(s32 requestMask) {
    void **layer0PosSlot;
    void **mainPosSlot;
    void **layer2PosSlot;
    s32 otherModeBitsLayer0;
    s32 otherModeBitsMain;
    s32 otherModeBitsLayer2;
    void *packetLayer0;
    void *packetMain;
    void *packetLayer2;

    if (requestMask & 9) {
        otherModeBitsLayer0 = 0;
        if ((requestMask & 1) && (gPendingOtherModeLMask & 1)) {
            otherModeBitsLayer0 = 0x400;
            gPendingOtherModeLMask &= ~1;
        }
        if ((requestMask & 8) && (gPendingOtherModeLMask & 8)) {
            otherModeBitsLayer0 |= 0x20000;
            gPendingOtherModeLMask &= ~8;
        }
        if (otherModeBitsLayer0 != 0) {
            layer0PosSlot = &gDisplayListPosLayer0;
            packetLayer0 = (*(struct Packet { s32 w[2]; } *volatile *)layer0PosSlot)++;
            M2C_FIELD(packetLayer0, s32 *, 0) = (s32) ((~otherModeBitsLayer0 & 0xFFFFFF) | 0xD9000000);
            M2C_FIELD(packetLayer0, s32 *, 4) = 0;
        }
    }
    if (requestMask & 0x12) {
        otherModeBitsMain = 0;
        if ((requestMask & 2) && (gPendingOtherModeLMask & 2)) {
            otherModeBitsMain = 0x400;
            gPendingOtherModeLMask &= ~2;
        }
        if ((requestMask & 0x10) && (gPendingOtherModeLMask & 0x10)) {
            otherModeBitsMain |= 0x20000;
            gPendingOtherModeLMask &= ~0x10;
        }
        if (otherModeBitsMain != 0) {
            mainPosSlot = &gDisplayListPos;
            packetMain = (*(struct Packet { s32 w[2]; } *volatile *)mainPosSlot)++;
            M2C_FIELD(packetMain, s32 *, 0) = (s32) ((~otherModeBitsMain & 0xFFFFFF) | 0xD9000000);
            M2C_FIELD(packetMain, s32 *, 4) = 0;
        }
    }
    if (requestMask & 0x24) {
        otherModeBitsLayer2 = 0;
        if ((requestMask & 4) && (gPendingOtherModeLMask & 4)) {
            otherModeBitsLayer2 = 0x400;
            gPendingOtherModeLMask &= ~4;
        }
        if ((requestMask & 0x20) && (gPendingOtherModeLMask & 0x20)) {
            otherModeBitsLayer2 |= 0x20000;
            gPendingOtherModeLMask &= ~0x20;
        }
        if (otherModeBitsLayer2 != 0) {
            layer2PosSlot = &gDisplayListPosLayer2;
            packetLayer2 = (*(struct Packet { s32 w[2]; } *volatile *)layer2PosSlot)++;
            M2C_FIELD(packetLayer2, s32 *, 0) = (s32) ((~otherModeBitsLayer2 & 0xFFFFFF) | 0xD9000000);
            M2C_FIELD(packetLayer2, s32 *, 4) = 0;
        }
    }
}
