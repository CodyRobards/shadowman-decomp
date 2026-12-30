extern char D_21DCC4[];
extern char gTextureBankArchive[];
extern s32 *func_80236594();
s32 func_8021DD0C(s32 arg0, s16 arg1) {
    if (arg1 == -1) {
        return 0;
    } else {
        s32 *p = func_80236594(gTextureBankArchive, arg1, D_21DCC4);
        return p[2];
    }
}

