extern u32 gDisplayListPosLayer2;
extern u32 gPendingOtherModeLMask;

void emit_othermode_layer2(s32 arg0) {
    u32 var_a2;
    u32 temp_v0;
    u32 *temp_a0;

    if (arg0 & 0x24) {
        var_a2 = 0;
        if ((arg0 & 4) && (gPendingOtherModeLMask & 4)) {
            var_a2 = 0x400;
            gPendingOtherModeLMask &= ~4;
        }
        if ((arg0 & 0x20) && (gPendingOtherModeLMask & 0x20)) {
            var_a2 |= 0x20000;
            gPendingOtherModeLMask &= ~0x20;
        }
        if (var_a2 != 0) {
            temp_v0 = gDisplayListPosLayer2;
            temp_a0 = (u32 *)temp_v0;
            temp_v0 += 8;
            gDisplayListPosLayer2 = temp_v0;
            temp_a0[0] = (~var_a2 & 0xFFFFFF) | 0xD9000000;
            temp_a0[1] = 0;
        }
    }
}

