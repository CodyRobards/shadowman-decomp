typedef struct { u8 pad0[0x24]; f32 x,y,z; } Pos; typedef struct { u8 pad0[0x6C]; f32 yaw; } Obj;
extern Pos D_80075568;
extern Obj *D_8007AFF8;
extern f32 D_8007B0A4;
extern f32 D_8007AFC0[3], D_8007AFD0[3];
extern s8 D_212078;
extern void *D_8006A4FC;
int func_802776D8(s32,void*); int func_802753F0(void); int func_8026FCC4(s32,f32,s32,s32,f32,s32,f32);
int func_80274D6C(s32 arg0,f32 arg1) {
    f32 old, val;
    if (*(s16*)((u8*)D_8007AFF8+0x20) != -1) return 0;
    if (*((s8*)D_8007AFF8+0x4f) >= 2) return 0;
    if (arg1 == 0.0f) {
        *((s8*)D_8007AFF8+0x4f)=0;
        *(f32*)((u8*)D_8007AFF8+0x70)=D_80075568.x;
        *(f32*)((u8*)D_8007AFF8+0x74)=D_80075568.y;
        *(f32*)((u8*)D_8007AFF8+0x78)=D_80075568.z;
        *(s32*)((u8*)D_8007AFF8+0x44) |= 0x40;
        func_802776D8(arg0&255,D_8007AFF8); func_802753F0(); return 1;
    }
    old=D_8007AFF8->yaw; val=*(f32*)0x214230; D_8007B0A4=old;
    if(old!=val){D_8007AFF8->yaw=val; *(s32*)((u8*)D_8007AFF8+0x44)&=~0x400;}
    D_8007AFD0[0]=D_80075568.x; D_8007AFD0[2]=D_80075568.z; D_8007AFD0[1]= (*(f32*)0x214234) + (D_80075568.y);
    D_8007AFC0[0]=*(f32*)((u8*)D_8006A4FC+0x24);
    D_8007AFC0[1]=*(f32*)((u8*)D_8006A4FC+0x28)+*(f32*)((u8*)D_212078+0x30)+*(f32*)0x214238;
    D_8007AFC0[2]=*(f32*)((u8*)D_8006A4FC+0x2c);
    func_8026FCC4(*(s32*)&D_8007AFC0[0],D_8007AFC0[1],*(s32*)&D_8007AFC0[2],*(s32*)&D_8007AFD0[0],D_8007AFD0[1],*(s32*)&D_8007AFD0[2],*(f32*)0x21423c);
    return 0;
}
