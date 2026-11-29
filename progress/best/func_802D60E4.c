s32 func_8011BFB0();
s32 func_8011C070();
s32 func_802D5FA4();
extern char D_21B1B8[];
extern char D_21B1C0[];
extern char D_21B1C4[];
extern char D_21B1CC[];

void func_802D60E4(s32 arg0, s32 arg1) {
    char buf[0x20];
    s32 n;
    s32 n_b1;
s32 __repair_result_n_b1;
s32 __repair_result_n;
    u8 pad[0x18];
    s32 *temp;

    if (0) pad[0] = 0;
    temp = (s32 *)buf;
    do { *temp = *(s32 *)D_21B1B8;
    buf[4] = D_21B1B8[4];
    buf[5] = D_21B1B8[5];
    do
    {
      n = str_len(buf);
    }
    while (0);
    func_8011C070(&buf[n], arg1 + 1, 2);
    (&buf[n])[2] = 0;
    __repair_result_n_b1 = str_len(buf);
    do { buf[__repair_result_n_b1] = D_21B1C0[0]; } while (0);
    buf[__repair_result_n_b1 + 1] = D_21B1C0[1];
    n = str_len(buf); } while (0);
    *(s32 *)&buf[n] = *(s32 *)D_21B1C4;
    buf[n + 4] = D_21B1C4[4];
    buf[n + 5] = D_21B1C4[5];
    n = str_len(buf);
    func_8011C070(&buf[n], arg1 + 3, 2);
    (&buf[n])[2] = 0;
    n_b1 = str_len(buf);
    buf[n_b1] = D_21B1C0[0];
    buf[n_b1 + 1] = D_21B1C0[1];
    do { func_8011BFB0(&buf[str_len(buf)], arg1 + 1); } while (0);
    __repair_result_n = str_len(buf);
    do {
        *(s32 *)&buf[__repair_result_n] = *(s32 *)D_21B1CC;
        buf[__repair_result_n + 4] = D_21B1CC[4];
        func_802D5FA4();
    } while (0);
}
