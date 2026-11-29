typedef struct { u8 b[8]; } Ent;
extern u8 D_8004EDEC;
extern u8 D_8004EE30;
extern Ent D_8007E680[];
void func_802DDA6C(s32 arg0_in) {
  s32 arg0;
 Ent e; Ent *p; 
  arg0_in = 0;
  arg0 = arg0_in;
 p=D_8007E680; arg0_in=0; ((S_func_8011393C_arg0*)D_8007E680)->unk_3C=1;
 e.b[0]=0xFF;
 D_8004EE30=arg0; e.b[3]=arg0; e.b[2]=3; e.b[1]=1;
 e.b[4]=0xFF; e.b[5]=0xFF; e.b[6]=0xFF; e.b[7]=0xFF;
 for(arg0_in=0;arg0_in<D_8004EDEC;arg0_in++) *p++=e;
 p->b[0]=0xFE;
}
