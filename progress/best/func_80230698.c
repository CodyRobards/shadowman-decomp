extern u32 D_8002C1B4;
extern s32 D_8004ADE8;
extern s32 D_8004AE18;
extern s32 D_80052764;
extern u16 D_800598A0[];
s32 func_80104BC0(void *, s16);
void *func_80230AA8(s32, s32);
s32 func_80230D28(void *, void **);
s32 func_80104980(s16, void *, void *, void *);
s32 func_802309B8(void);

u32 func_80230698(s16 arg0, void **arg1_in) {
  void ** arg1;
  u32 __repair_entry_count;
  void *D_8004ADE8_arg;
    u16 *slot;
    u32 frame[2];
    void *obj;
    u32 count;
    u32 i;
    u32 *rec;
    u8 *temp;
  arg1 = arg1_in;

    temp = (u8 *)&D_800598A0;
    slot = (u16 *)(temp + arg0 * 0x28);
    if (slot[0] & 1) {
        goto __shared_return_0;
    }
    do { do { D_8004ADE8_arg = &D_8004ADE8; } while (0); } while (0);
    while (1) {
        obj = func_80230AA8(func_80104BC0((void *)D_8004ADE8_arg, arg0), (u16) arg0);
        func_80230D28(slot, arg1);
        do { __repair_entry_count = count;
        count = __repair_entry_count; if (obj != NULL) {
            *arg1 = obj;
            func_80104980(arg0, obj, (void *)D_8004ADE8_arg, (void *)&D_8004AE18);
            i = 0;
            count = *(u32 *)((u8 *)obj + 8) >> 4;
            D_8002C1B4 = count;
            while (i < __repair_entry_count) {
                rec = (u32 *)((u8 *)obj + i * 0x10);
                if (rec[2] != 0) {
                    rec[2] += ((u32)obj >> 1) * 2;
                }
                i++;
                *(u32 *)((u8 *)obj + i * 0x10 - 4) = 0;
            }
            ((S_D_80058F4C*)slot)->unk_04 = D_80052764;
            slot[0] |= 1;
            frame[0] = 0;
            return D_8002C1B4;
        } } while (0);
        if (!(func_802309B8() & 0xFF)) {
            *arg1 = NULL;
            goto __shared_return_0;
        }
        if (slot[0] & 1) {
            __shared_return_0:
    return 0;
        }
    }
}
