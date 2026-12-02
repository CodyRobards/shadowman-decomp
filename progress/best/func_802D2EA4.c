extern u8 D_8007DB78[];
extern s32 D_800305B8, D_80045C08, D_21A15C[], D_218F8C[];
extern f32 D_219B90[][3];
extern s32 func_802D2E34(s32);
void func_802D2EA4(u8 *arg0) {
    s32 count=0, *p;
    f32 *p0, *p1;
    f32 a,b,c,d,e,f;
    if ((u32)(D_8007DB78[0x8C]-4)<2) { s32 *row = D_21A15C + D_800305B8*5; count = ((struct { s32 pad[4]; s32 value; } *)row)->value; }
    else if (D_8007DB78[0x8D]==0) count=D_80045C08;
    else {
        p=D_218F8C;
        if (D_218F8C[0] != 0) {
            do {
                if (func_802D2E34(*p)) break;
                p += 3;
                count++;
            } while (*p != 0);
        }
    }
    {
        f32 *base = &D_219B90[0][0];
        s32 pair = count * 2;
        p0 = base + (pair + count) * 2;
        pair++;
        p1 = (f32 *)((u8 *)base + (pair * 2 + pair) * 4);
    }
    do { a=p0[0]; b=p0[1]; c=p0[2];
    d=p1[0]; } while (0); e=p1[1]; f=p1[2];
    *(f32 *)(arg0+0x24)=a; *(f32 *)(arg0+0x28)=b; *(f32 *)(arg0+0x2c)=c;
    *(f32 *)(arg0+0x18)=d; *(f32 *)(arg0+0x1c)=e; *(f32 *)(arg0+0x20)=f;
}
