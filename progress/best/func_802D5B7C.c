extern u8 *func_80106930(s32, s16);
extern s32 func_8011BF70(u8 *, u8 *);
extern s32 func_80226F54(u8);
extern void func_802D5C90(u8 *, u8 *);
extern u8 D_21B19C[];

void func_802D5B7C(s32 arg0, s16 arg1) {
  s32 temp_b1;
    u8 sp10[0x50];
    s32 done_entry;
    s32 n;
    u8 *s;
    u8 c;

    s = func_80106930(arg0, arg1);
    if (s == NULL) {
        return;
    }
    done_entry = 0;
    do {
        while (*s != 0x3C) {
            s++;
        }
        s++;
        c = *s;
        n = 0;
        while (c != 0x3E) {
  u8 temp;
                if (n >= 0x50) {
                    break;
                }
                s++;
                temp_b1 = *s;
                sp10[n] = c;
                c = temp_b1;
                n++;
            }
        sp10[n] = 0;
        if (func_8011BF70(sp10, D_21B19C) == 0) {
            done_entry = 1;
        } else {
            if (*s != 0xA) {
                while (*s != 0xA) {
                    s++;
                }
            }
            while (func_80226F54(*s) != 0) {
                s++;
            }
            func_802D5C90(sp10, s);
        }
    } while (done_entry == 0);
}
