typedef struct { u8 b0; u8 b1; u8 flag; u8 b3; u16 val; u8 b6; u8 b7; } Ent;

extern Ent D_8004EDF0[];
extern u8 D_8004EDEC[];

void func_80114094(u8 *arg0, u16 *arg1) {
    s32 i;
    Ent e;
    Ent *src;
    u8 *cnt;

    do { i = 0; } while (0);
    src = D_8004EDF0;
    cnt = D_8004EDEC;
    if (*cnt != 0) {
        loop_goto_1:
        {
            e = *src;
            arg0[1] = (e.flag & 0xC0) >> 4;
            if (((e.flag & 0xC0) >> 4) == 0) {
                *arg1 = e.val;
                arg0[-1] = e.b6;
                arg0[0] = e.b7;
            }
            i++;
            arg1 += 6;
            src++;
            arg0 += 6;
        }
        if (i < *cnt)
        {
            goto loop_goto_1;
        }
    }
}
