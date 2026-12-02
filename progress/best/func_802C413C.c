s32 func_8023A154(s32,s32,s32,f32*,void*); s32 func_8023DF7C(s32*,s32*,s32,s32,s32,s32); extern s32 D_8002D420; extern char D_80044EB0[]; extern s32 D_800458AC; extern char D_80075518[]; extern char D_80075568[];
void func_802C413C(void) {s32 sp18; f32 sp20; char *a; char *b; char *c; s32 *__base_D_8002D420; u8 pad[8];
__base_D_8002D420=&D_8002D420;b=D_80075568;a=D_80075518;c=D_80044EB0;
do {
    if (0) pad[0]=0;
} while (0);
if (((((*__base_D_8002D420)&0x80)&&(D_800458AC==0))&&(*(s16*)(c+0x16)!=0))&&(*(s32*)c!=0)){
*(s32*)(*(char**)(a+0x30)+0x410)=0;*(s32*)(*(char**)(a+0x30)+0x40c)=0;
func_8023A154(*(s32*)(b+0xc),*(s32*)(b+0x10),*(s32*)(b+0x14),&sp20,b+0x34);D_800458AC=1;
if(*__base_D_8002D420&1){*(s32*)(b+0xc)=0;*(s32*)(b+0x10)=0;*(s32*)(b+0x14)=0;if(*(f32*)0x218430<sp20)sp20=*(f32*)0x218430;*(f32*)(*(char**)(a+0x30)+0x3a0)=sp20;func_8023DF7C((s32*)b,(s32*)a,0x22,0xa,0xa,2);*(f32*)(c+0x380)=*(f32*)0x218434;return;}
if(*__base_D_8002D420&2){if(sp20<*(f32*)0x218438)sp20=*(f32*)0x218438;*(f32*)(*(char**)(a+0x30)+0x1600)=*(f32*)0x21843c;func_8023DF7C((s32*)b,(s32*)a,0x65,0xa,0xa,2);*(f32*)(c+0x380)=*(f32*)0x218440;return;}
*(f32*)(*(char**)(a+0x30)+0x3a0)=0.0f;func_8023DF7C((s32*)b,(s32*)a,0xf,0xa,0x14,2);*(f32*)(c+0x380)=*(f32*)0x218444;
}}
