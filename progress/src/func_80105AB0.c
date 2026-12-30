extern u8 D_1060D0[];
extern s32 D_800285C4;
extern s32 D_8004AEB0;
extern s32 gSpTaskState;
extern s32 D_8004AF34;
void osCreateMesgQueue(void *, void *, s32);
void osViSetEvent(void *, s32, s32);
void set_os_event_message(s32, void *, s32);
s32 create_thread(void *, s32, s32, s32);

void func_80105AB0(void) {
    s8 *base;
    void *temp_s0;
    base = (s8 *)&gSpTaskState;
    temp_s0 = base + 0x14;
    D_8004AEB0 = 0;
    *(s32 *)(base + 0xC) = 0;
    *(s32 *)(base + 0x8) = 0;
    *(s32 *)(base + 0x0) = 0;
    *(s32 *)(base + 0x4) = 0;
    *(s32 *)(base + 0x10) = 0;
    osCreateMesgQueue(temp_s0, base + 0x2C, 0x14);
    set_os_event_message(4, temp_s0, 1);
    set_os_event_message(9, temp_s0, 0);
    set_os_event_message(0xE, temp_s0, 3);
    osViSetEvent(temp_s0, 2, 1);
    if (D_800285C4 != 0) {
        while (1) {}
    }
    D_8004AF34 = create_thread(D_1060D0, 0x200, 0x7E, 4);
}
