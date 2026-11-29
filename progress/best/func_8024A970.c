extern s32 D_80052770;
extern void func_80109318(s32, void *, s32);
extern s32 jtbl_202E18[];
typedef struct { s32 unk_00; s32 unk_04; } State;
typedef struct { u8 pad_00[0x68]; s32 unk_68; u8 pad_6C[0xE]; s16 unk_7A; } Object;
void func_8024A970(void *arg0) {
    Object *obj = *(Object **)((u8 *)arg0 + 8);
    State *state = *(State **)((u8 *)obj + 0x6C);
    s32 *counter = (s32 *)((u8 *)obj + 0x68);
    s32 command = state->unk_00;
    s32 result = 0;
    switch (command) {
    case 0: obj->unk_7A = 0; state->unk_00 = 1; break;
    case 1: if (obj->unk_7A == 1) state->unk_00 = 2; else return;
    case 2:
        if (state->unk_04 > 0) { state->unk_04 -= (*(s32 *)0x80052774); if (state->unk_04 > 0) return; result = -1; }
        else { if (*counter < 2) (*counter)++; if (obj->unk_7A != 1) return; state->unk_00 = 3; obj->unk_7A = 0; state->unk_04 = 100; }
        break;
    case 3:
        if (state->unk_04 > 0) { state->unk_04 -= D_80052770; if (state->unk_04 > 0) return; result = -1; }
        else { if (*counter < 4) (*counter)++; if (obj->unk_7A != 1) return; state->unk_00 = 5; state->unk_04 = 100; obj->unk_7A = 0; }
        break;
    case 4:
        obj->unk_7A = 0; state->unk_04 -= D_80052770;
        if (state->unk_04 <= 0) { state->unk_00 = 4; result = -1; }
        break;
    case 5:
        if (*counter < 6) (*counter)++; else state->unk_00 = 6;
        return;
    default: return;
    }
    func_80109318(result, (u8 *)obj + 0x24, 0);
}
