extern u32 gDisplayListPosLayer0;
extern u32 gPendingOtherModeLMask;

void emit_othermode_layer0(s32 arg0) {
    u32 var_a2;
    u32 temp_v0;
    u32 *temp_a0;

    if (arg0 & 9) {
        var_a2 = 0;
        if ((arg0 & 1) && (gPendingOtherModeLMask & 1)) {
            var_a2 = 0x400;
            gPendingOtherModeLMask &= ~1;
        }
        if ((arg0 & 8) && (gPendingOtherModeLMask & 8)) {
            var_a2 |= 0x20000;
            gPendingOtherModeLMask &= ~8;
        }
        if (var_a2 != 0) {
            temp_v0 = gDisplayListPosLayer0;
            temp_a0 = (u32 *)temp_v0;
            temp_v0 += 8;
            gDisplayListPosLayer0 = temp_v0;
            temp_a0[0] = (~var_a2 & 0xFFFFFF) | 0xD9000000;
            temp_a0[1] = 0;
        }
    }
}

