s32 func_802244AC(void *, s32);
s32 func_802383C0(void);
s32 func_802397D0(s32);
s32 func_8023981C(s32);
s32 func_802398C8(s32, void *, s32);
s32 update_model_frame_value(void *);
extern s32 gLoadedObject;
extern s32 gView;

void func_8023AF20(void *arg0) {
    s32 temp_a0;
    
    s32 flag;

    if (*(u16 *)((char *)(*(void **)((char *)arg0 + 0x64)) + 0x3C) & 8) {
        func_802383C0();
    }
    func_802397D0(gView + 0x3C);
    temp_a0 = gView;
    temp_a0 += 0x3C;
    func_802398C8(temp_a0, (char *)arg0 + 0x34, temp_a0);
    update_model_frame_value(arg0);
    flag = *(u16 *)((char *)arg0 + 0x78) & 2;
    temp_a0 = *(s32 *)((char *)arg0 + 0x80);
    gLoadedObject = temp_a0;
    if (flag) {
        func_802244AC(arg0, 1);
    } else {
        func_802244AC(arg0, 0);
    }
    func_8023981C(gView + 0x3C);
}

