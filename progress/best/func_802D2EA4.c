extern u8 D_8007DB78[];
extern s32 D_800305B8, D_80045C08, D_21A15C[], D_218F8C[];
extern f32 D_219B90[][3];
extern s32 func_802D2E34(s32);
void func_802D2EA4(u8 *arg0) {
    s32 count=0, *p;
    f32 *p0, *p1;
    f32 a,b,c,d,e,f;
    if ((u32)(D_8007DB78[0x8C]-4)<2) count=D_21A15C[D_800305B8*5+4];
    else if (D_8007DB78[0x8D]==0) count=D_80045C08;
    else if (D_218F8C[-7197]!=0) {
        p=D_218F8C;
        for (;;) {
            if (func_802D2E34(*p)) break;
            p+=3;
            if (*p==0) break;
            count++;
        }
    }
    p0=&D_219B90[count*2][0];
    p1=&D_219B90[(count + (count * 1))+1][0];
    do { a=p0[0]; b=p0[1]; c=p0[2];
    d=p1[0]; } while (0); e=p1[1]; f=p1[2];
    *(f32 *)(arg0+0x24)=a; *(f32 *)(arg0+0x28)=b; *(f32 *)(arg0+0x2c)=c;
    *(f32 *)(arg0+0x18)=d; *(f32 *)(arg0+0x1c)=e; *(f32 *)(arg0+0x20)=f;
}
