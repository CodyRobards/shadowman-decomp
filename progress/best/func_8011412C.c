extern u8 D_8004EDEC[]; extern u8 D_8004EDF0[]; extern s32 D_8004EE2C; typedef struct { u8 b[4]; u16 h; u8 c[2]; } Ent; void func_8011412C(void) {
int __repair_constant = 0xFF;
 Ent e; s32 i; u8 *dst; u8 *count=D_8004EDEC; u32 *base=(u32 *)D_8004EDF0; u32 *p;
  u8 *temp; for(i=14,p=base+14;i>=0;i--,p--) *p=0; temp = e.b; temp[0]=0xFF; e.b[2]=4; D_8004EE2C=1; e.b[1]=1; e.b[3]=1; e.h=0xFFFF; e.c[0]=__repair_constant; e.c[1]=__repair_constant; dst=D_8004EDF0; i=0; if(*count!=0){do{*(Ent *)dst=e; dst+=8; i++;}while(i<*count);} *dst=0xFE;}
