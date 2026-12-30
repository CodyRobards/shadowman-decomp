typedef struct { s32 unk0; s32 unk4; } S_802259B0;
extern S_802259B0 *gDisplayListPos;
extern s32 gPendingOtherModeLMask;

void emit_othermode_layer1(s32 arg0) {
    s32 var_a2;
    S_802259B0 *temp_a0;
    if (arg0 & 0x12) {
        var_a2 = 0;
        if ((arg0 & 2) && (gPendingOtherModeLMask & 2)) {
            var_a2 = 0x400;
            gPendingOtherModeLMask &= ~2;
        }
        if ((arg0 & 0x10) && (gPendingOtherModeLMask & 0x10)) {
            var_a2 |= 0x20000;
            gPendingOtherModeLMask &= ~0x10;
        }
        if (var_a2 != 0) {
            temp_a0 = gDisplayListPos++;
            temp_a0->unk0 = (~var_a2 & 0xFFFFFF) | 0xD9000000;
            temp_a0->unk4 = 0;
        }
    }
}

