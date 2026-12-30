typedef struct { char pad[0x42]; unsigned char a; char pad2[0x18]; unsigned char b; char pad3[0]; } E;
extern unsigned char gSaveMenuState[];
int encode_pak_char(int);
int convert_save_name_char(int);
unsigned char find_unused_save_name_char(void) {
    unsigned char i = 0;
    int a = encode_pak_char(0x41);
    while (i < 16) {
        unsigned char *e = gSaveMenuState + i * 60;
        if (e[0x5B] != 0 && e[0x42] == (unsigned char)a) {
            i++;
            a++;
            i = 0;
        } else {
            i++;
        }
    }
    return convert_save_name_char((unsigned char)a);
}

