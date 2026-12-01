extern f32 D_8005EA70[];
extern f32 D_8005EA30[];
extern s16 D_8005EA7C; extern void *D_8005E9EC,*D_8005E9F0; extern char D_8005EA80[];
extern s32 D_8006196C,D_80061978,D_80061988; extern void *D_80061A10; s32 func_80234DC8();
typedef struct {u8 pad[4]; s32 x,y;} R;
struct __rows_D_8005EA80_c { struct { s32 m0; char p4[0x8]; } e[1]; };
s32 func_80234CE8(void *arg0,s32 arg1) {
 f32 *src=(f32*)arg0;
 void *ctx=*((void **)((char*)D_8005E9EC+0x64));
 f32 temp;
 D_80061A10=ctx;
 D_80061988=((R*)D_8005E9F0)->x; temp = src[0];
 D_80061978=((R*)D_8005E9F0)->y;
 D_8005EA70[0]=temp;
 D_8005EA70[1]=src[1]; *(s32*)&D_8005EA70[3]=arg1; D_8005EA70[2]=src[2];
 if (*((u8*)((char*)ctx+0x3e))==2) {
   D_8005EA70[0]=D_8005EA70[0]-D_8005EA30[0];
   D_8005EA70[1]=D_8005EA70[1]-D_8005EA30[1];
   D_8005EA70[2]=D_8005EA70[2]-D_8005EA30[2];
   func_80234DC8(0);
   (((struct __rows_D_8005EA80_c *)D_8005EA80)->e[D_8006196C].m0)=-1;
 }
 return D_8006196C;
}
