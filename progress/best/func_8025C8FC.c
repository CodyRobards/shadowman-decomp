extern s32 D_8002D2B4, D_80074BB0, D_8005EA14;
extern u8 D_800305F4, D_800305F5, D_800305F6, D_800305F7;
extern s32 D_800305C4, D_80075568;
extern s8 D_800755D9, D_80075F21;
void func_802D0B28(s32, s32, s32);

void func_8025C8FC(void) {
    s32 state;
    s8 a1;
    s32 v0;
    s32 *temp;

    state = D_80074BB0;
    v0 = 0;
    if (state == 7) goto label7;
    if (state < 8) {
        if (state == 6) goto label6;
        v0 = 0x80070000;
        goto label_done;
    }
    if (state == 8) goto label8;
    if (state == 10) goto label10;
    v0 = 0x80070000;
    goto label_done;
label6:
    if (D_80075F21 != 1) goto label_done;
    do { temp = (s32 *)((s8 *)&D_80075568 + 0x24);
    *temp = *(s32 *)((s8 *)&D_800305C4 + 0);
    *(s32 *)((s8 *)&D_80075568 + 0x28) = *(s32 *)((s8 *)&D_800305C4 + 4);
    *(s32 *)((s8 *)&D_80075568 + 0x2c) = *(s32 *)((s8 *)&D_800305C4 + 8);
    *(u8 *)((s8 *)&D_80075568 + 0x71) = D_800305F4; } while (0);
    goto label_set;
label7:
    if (D_80075F21 != 1) goto label_done;
    *(s32 *)((s8 *)&D_80075568 + 0x24) = *(s32 *)((s8 *)&D_800305C4 + 0xc);
    *(s32 *)((s8 *)&D_80075568 + 0x28) = *(s32 *)((s8 *)&D_800305C4 + 0x10);
    *(s32 *)((s8 *)&D_80075568 + 0x2c) = *(s32 *)((s8 *)&D_800305C4 + 0x14);
    *(u8 *)((s8 *)&D_80075568 + 0x71) = D_800305F5;
    goto label_set;
label8:
    if (D_80075F21 != 1) goto label_done;
    *(s32 *)((s8 *)&D_80075568 + 0x24) = *(s32 *)((s8 *)&D_800305C4 + 0x18);
    *(s32 *)((s8 *)&D_80075568 + 0x28) = *(s32 *)((s8 *)&D_800305C4 + 0x1c);
    *(s32 *)((s8 *)&D_80075568 + 0x2c) = *(s32 *)((s8 *)&D_800305C4 + 0x20);
    *(u8 *)((s8 *)&D_80075568 + 0x71) = D_800305F6;
    goto label_set;
label10:
    if (D_80075F21 != 1) goto label_done;
    *(s32 *)((s8 *)&D_80075568 + 0x24) = *(s32 *)((s8 *)&D_800305C4 + 0x24);
    *(s32 *)((s8 *)&D_80075568 + 0x28) = *(s32 *)((s8 *)&D_800305C4 + 0x28);
    *(s32 *)((s8 *)&D_80075568 + 0x2c) = *(s32 *)((s8 *)&D_800305C4 + 0x2c);
    *(u8 *)((s8 *)&D_80075568 + 0x71) = D_800305F7;
label_set:
    v0 = (s32)&D_800755D9;
label_done:
    a1 = *(s8 *)v0;
    D_8002D2B4 = a1;
    func_802D0B28(D_8005EA14, (*(s8 *)v0), 1);
}
