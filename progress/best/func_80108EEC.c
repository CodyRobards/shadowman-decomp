#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8 *)(expr)+(offset)))
#define M2C_BITWISE(type,expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
extern s32 func_80239F50(); extern s32 D_80044E90; extern char D_80044EB0[]; extern char D_8004DF50[]; extern s32 D_8005E90C; extern void *D_80061A10;
#define sp10 (*(s32 *)(sp+0x10))
#define sp14 (*(s32 *)(sp+0x14))
typedef struct {
    char pad0[0x1C];
    void *m1C;
    void *m20;
    void *m24;
} Rec_func_80108EEC_p;
typedef struct {
    char pad0[0x1C];
    s32 m1C;
} Rec_func_80108EEC_d;
typedef struct {
    char pad0[0x2];
    u8 m2;
    char pad3[0x5];
    u16 m8;
} Rec_func_80108EEC_c;
typedef struct {
    char pad0[0x88];
    s32 m88;
} Rec_func_80108EEC_b;
typedef struct {
    char pad0[0x4];
    f32 m4;
} Rec_func_80108EEC_a;
typedef struct {
    char pad0[0x80];
    s32 m80;
} Rec_func_80108EEC_a2;
typedef struct {
    char pad0[0x88];
    void *m88;
} Rec_func_80108EEC_obj;

s32 func_80108EEC(void) {
 u8 sp[32]; char *p; f32 tf, best; s32 i, idx; s32 result; void *a,*a2,*b,*c,*d,*obj;
 char *base=D_80044EB0;
 D_80044E90=0;
 if (*(s16 *)(base+0x16)==0) return -1;
 result=-1; obj=NULL; best=0.0f; i=0; p=base;
for (;;)
{
 d=(((Rec_func_80108EEC_p *) p)->m1C); idx=result<<16;
 if(d!=(void *)-1) {
  c=(((Rec_func_80108EEC_p *) p)->m24);
  if(c!=NULL) {
   D_80061A10=d;
   a=(((Rec_func_80108EEC_d *) d)->m1C)+((((Rec_func_80108EEC_c *) c)->m8)*16);
   if(a!=NULL) {
    b=(((Rec_func_80108EEC_p *) p)->m20);
    if(b!=NULL) {
     if((((Rec_func_80108EEC_b *) b)->m88)==0) {
      tf=(((Rec_func_80108EEC_a *) a)->m4);
      if(tf<best){best=tf;result=(((Rec_func_80108EEC_c *) c)->m2);obj=NULL;}
     } else {
      func_80239F50(a,&sp10,b+0x34);
      if(sp14<best){best=sp14;a2=(((Rec_func_80108EEC_p *) p)->m20);result=(((Rec_func_80108EEC_c *) c)->m2);obj=NULL;if((((Rec_func_80108EEC_a2 *) a2)->m80)!=D_8005E90C)obj=a2;}
     }
    }
   }
   i++;p+=0xC;
   if(i<5)continue;
   idx=result<<16;
  }
 }
break;
}
 idx=idx>>16;
 if(idx!=-1) {
  if(obj==NULL) return *(idx+D_8004DF50);
  return M2C_FIELD(M2C_FIELD((((Rec_func_80108EEC_obj *) obj)->m88),void **,0xC),u8 *,0x28);
 }
 return result;
}
