extern s16 D_80075542;
extern f32 D_8003AD50;
extern s32 D_8002D420, D_800458CC;
extern u16 D_80044E98;
extern char D_80075518[], D_80075568[];
extern u8 D_8007DBC0;
void func_8023DF7C();
void func_80264660(void);
s32 func_80268AF8(s32);
void func_80268E6C(s32,s32);
void func_8026B618(s32,s32);
void func_802CD7F0(s32);
void func_802CD8A8(void) {
    s32 val;
    s32 *p;
    if (D_80044E98 & 0x100) {
        if (!(D_8002D420 & 0x100)) {
            val=func_80268AF8(3);
            if ((s32)((*(f32*)0x21880C - ((f32)val * *(f32*)0x218808)) + *(f32*)0x218810) < *(s16 *)0x8003002A) {
                func_8023DF7C(D_80075568,D_80075518,0xDA,0xA,0,0);
                func_80264660();
                p=(s32*)0x80030000;
                goto check;
            }
            func_80268E6C(4,-0x2710);
        } else goto check;
    } else goto check;
check:
    if (D_8002D420 & 0x100) {
        func_802CD7F0(0);
        if (func_80268AF8(4)>=0x3E9) {
            func_8023DF7C(D_80075568,D_80075518,0xDD,0xA,0x50,0);
            p=(s32*)0x80070000;
        } else p=(s32*)D_80075518;
    } else {
        if(D_8007DBC0!=2) func_8026B618(0,0);
        p=(s32*)D_80075518;
    }
    if(D_800458CC < *(s16*)((char*)p+0x2A) && !(D_8002D420&0x100))
        func_8023DF7C(D_80075568,p,0xD4,0xA,0x96,0);
}
