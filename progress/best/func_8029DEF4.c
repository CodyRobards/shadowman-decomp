typedef struct { s32 a; s32 b; s32 c; } Triple;
extern Triple D_80036B1C;
extern char D_80036C10[];
void *func_80296BC0();
s32 func_80296CE0();
s32 func_80260850();
s32 func_8029DA00();
void *func_8029E000();

void *func_8029DEF4(s32 arg0, f32 arg1, s32 arg2) {
    char *s;
    f32 f0;
    f32 f1;
    Triple t;
    s = func_80296BC0(arg0, 0, D_80036C10);
    if (s == NULL) {
        func_80296CE0(1);
        s = func_80296BC0(arg0, 0, D_80036C10);
        if (s == NULL) {
            return func_8029E000(s);
        }
    }
    *(f32 *)(s + 0x4C) = arg1;
    *(s32 *)(s + 0x5C) = 0;
    func_80260850(s, arg2);
    f0 = *(f32 *)0x215D28;
    f1 = *(f32 *)0x215D2C;
    *(s32 *)(s + 0x58) = 0;
    *(s32 *)(s + 0x58) = 0;
    *(u8 *)(s + 0x73) = 0;
    *(f32 *)(s + 0x54) = f0;
    *(f32 *)(s + 0x50) = f1;
    t = D_80036B1C;
    *(s32 *)(s + 0x24) = t.a;
    *(s32 *)(s + 0x28) = t.b;
    *(s32 *)(s + 0x2C) = t.c;
    *(f32 *)(s + 0x60) = *(f32 *)0x215D30;
    *(u8 *)(s + 0x69) = 0xA;
    *(u8 *)(s + 0x68) = 0xC8;
    *(s32 *)(s + 0xC) = 0;
    *(u8 *)(s + 0x6A) = 0xFF;
    *(u8 *)(s + 0x72) |= 4;
    do { func_8029DA00(s, *(s32 *)(s + 0x4C)); } while (0);
    return s;
}
