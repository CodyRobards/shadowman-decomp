typedef s32 M2C_UNK;
s32 reportResult(void *, s32);
s32 get_selected_index(void *);
s32 get_menu_item(void *, u8);
void func_802D9180(void *);
void func_802D928C(void *);
extern s32 gSaveRequest;
extern s8 D_8007DC15;
extern u8 gSaveMenuState[];
extern s32 D_8007E054;
extern s32 D_8007E05C;

void activate_menu_row(void *arg0) {
    s32 temp_s0;
    s32 idx;

    temp_s0 = (get_selected_index(*(void **)((s8 *)arg0 + 0x28)) - gSaveMenuState[0x3ED]) + gSaveMenuState[0x3EC];
    switch ((u32)*(s32 *)(gSaveMenuState + 0x3E4)) {
    case 0:
        idx = temp_s0 * 0x3C;
        if (gSaveMenuState[idx + 0x5A] == 0) {
            *(s32 *)((s8 *)*(void **)((s8 *)arg0 + 0x28) + 8) = get_menu_item(*(void **)((s8 *)arg0 + 0x28), gSaveMenuState[0x3F0]);
            *(s32 *)((s8 *)&gSaveRequest + 0) = 4;
            *(s32 *)((s8 *)&gSaveRequest + 0x14) = (s32)(gSaveMenuState + idx + 0x38);
            reportResult(arg0, D_8007E054);
            *(s32 *)(gSaveMenuState + 0x3E4) = 3;
        }
        return;
    case 1:
        if (gSaveMenuState[temp_s0 * 0x3C + 0x5B] != 0) {
            *(s32 *)((s8 *)*(void **)((s8 *)arg0 + 0x28) + 8) = get_menu_item(*(void **)((s8 *)arg0 + 0x28), gSaveMenuState[0x3F0]);
            D_8007DC15 = temp_s0;
            func_802D9180(arg0);
            *(s32 *)(gSaveMenuState + 0x3E4) = 3;
        }
        return;
    case 2:
        if (gSaveMenuState[temp_s0 * 0x3C + 0x5A] != 0 && gSaveMenuState[0x3E9] == 0) {
            *(s32 *)((s8 *)*(void **)((s8 *)arg0 + 0x28) + 8) = get_menu_item(*(void **)((s8 *)arg0 + 0x28), gSaveMenuState[0x3F0]);
            func_802D928C(arg0);
            *(s32 *)(gSaveMenuState + 0x3E4) = 3;
            return;
        }
        if (gSaveMenuState[temp_s0 * 0x3C + 0x5B] != 0) {
            *(s32 *)((s8 *)*(void **)((s8 *)arg0 + 0x28) + 8) = get_menu_item(*(void **)((s8 *)arg0 + 0x28), gSaveMenuState[0x3F0]);
            D_8007DC15 = temp_s0;
            reportResult(arg0, D_8007E05C);
            *(s32 *)(gSaveMenuState + 0x3E4) = 3;
        }
        return;
    }
}

