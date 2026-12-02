s32 func_80231D44(f32,f32,s32,void*); s32 func_80108B80(void); void func_80107D8C(s32,s16,s32,s32); void func_802391FC(void*);
typedef struct {u8 pad[8]; u8 *p;} Obj; typedef struct {f32 x,y; s32 z;} Rec;
extern u32 D_800458F0; extern u8 D_8007DB78[]; extern s16 D_8004DF18; extern s16 D_8004DF40; extern s32 D_80074BB0; extern s32 D_80074BF4; extern Rec *D_8005EA2C; extern f32 D_001006EC;
s32 func_80109AD4(Obj *a){
s32 __repair_phase_v;u8*s=a->p;
  s32 temp;
  s32 __repair_narrow_D_8004DF18;temp = D_80074BF4&1; __repair_phase_v = 1;
  if(!temp||D_800458F0||D_8007DB78[6]==1||D_8007DB78[0x8c]==5||!s||s[0]==2||(s16)D_8004DF18==(s16)*(s16*)(s+2))goto done;__repair_narrow_D_8004DF18=func_80231D44(D_8005EA2C->x,D_8005EA2C->y,D_8005EA2C->z,s+0xc);if(!__repair_narrow_D_8004DF18)goto done;__repair_narrow_D_8004DF18 = 1;
  if(s[0]==__repair_narrow_D_8004DF18){s[0]=2;goto done;}__repair_narrow_D_8004DF18=D_80074BB0;if((u32)__repair_narrow_D_8004DF18>=0x13)goto action;switch(__repair_narrow_D_8004DF18){default:goto action;case 0:D_8004DF40=*(s16*)(s+2);goto post;case 1:if(!func_80108B80())goto action;__repair_narrow_D_8004DF18 = (s16)D_8004DF18;
if(__repair_narrow_D_8004DF18==1||__repair_narrow_D_8004DF18==0x33||(s16)D_8004DF18==0x45)goto post;goto action;}action:{s32 f=(s32)((f32)*(s16*)(s+8)*D_001006EC);func_80107D8C(f,*(s16*)(s+2),s[4],*(s16*)(s+6));}post:if(s[5])func_802391FC(a);done:return 0;}
