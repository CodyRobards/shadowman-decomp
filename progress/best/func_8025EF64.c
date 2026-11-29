typedef struct { s16 unk0; u8 unk2; u8 flags; u8 pad[0x1C]; } Rec;
extern Rec D_80030630[];
extern u8 D_80074C36, D_80074C32;
extern u8 D_8002C1BC;
extern void *D_80074C44;
extern void *D_80052778;
extern u8 D_0025FB78[], D_0025E928[];
extern u8 D_8002DB80[], D_8002DB90[], D_8002DBA0[], D_8002DBB0[];
extern s8 D_80074C3A[];
void func_80246DA8(void *);
void func_8025EEF4(s32);
void func_8025EF64(s32 arg0) {
    s32 idx = D_80074C36;
    Rec *r = &D_80030630[idx];
    s32 code = r->unk0;
    s32 mode;
    if (code == -1) goto fallback;
    if ((r->flags & 8) != 0 && (r->flags & D_80074C32) != 0 && (u32)code < 30) {
        switch (code) {
        case 0: func_80246DA8(D_8002DB80); goto done;
        case 1: func_80246DA8(D_8002DB90); goto done;
        case 2: func_80246DA8(D_8002DBA0); goto done;
        case 3: func_80246DA8(D_8002DBB0); goto done;
        case 4:
            D_80074C44 = D_0025FB78;
            D_8002C1BC = 1;
            D_80052778 = D_0025E928;
            goto done;
        }
    }
fallback:
    mode = arg0 ? 0x20 : 0x10;
    r = &D_80030630[D_80074C36];
    if ((r->flags & 8) == 0) goto call_eef4;
    func_8025EEF4(arg0);
    idx = D_80074C36;
    if ((D_80030630[idx].flags & D_80074C32) == 0) goto done;
    D_80074C3A[arg0] = idx;
    D_80030630[idx].flags &= 0xF7;
    D_80030630[idx].flags |= mode;
    goto done;
call_eef4:
    func_8025EEF4(arg0);
done:
    return;
}
