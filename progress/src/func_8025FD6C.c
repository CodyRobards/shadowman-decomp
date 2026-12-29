typedef struct {
    s32 unk0;
    char *names[6];
} NameEntry8025FD6C;

extern u8 D_20B3DC[];
extern char D_20B3F0[];
extern NameEntry8025FD6C menuEntries[];
extern u8 menuLanguage;

char *func_8025FD6C(u32 arg0) {
    char *name;

    if (arg0 < 0x14) {
        arg0 = D_20B3DC[arg0];
        name = menuEntries[arg0].names[menuLanguage];
    } else {
        name = D_20B3F0;
    }
    return name;
}

