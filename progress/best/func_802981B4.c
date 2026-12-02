extern float D_8007DB8C; extern int D_80036B1C; extern int D_80036B20; extern int D_80036B24;
s32 func_80113AD0(void); f32 func_8022EC3C(f32); void *func_80296BC0(void *,void *,void *);
extern char D_80036D80[]; extern f32 D_8005E6E8; extern char D_8007DB78[];
void func_802981B4(void *arg0_in) {
  void * arg0;
    f32 __repair_fzero = 0.0f;

 f32 z= __repair_fzero; f32 fs0,fv0; long ret; void *v;
  arg0 = arg0_in;
  arg0_in = 0;
 (*(f32*)((char*)arg0+0)) += (*(f32*)((char*)arg0+0x18))*(*(f32*)(D_8007DB78+0x14));
 (*(f32*)((char*)arg0+8)) += (*(f32*)((char*)arg0+0x20))*(*(f32*)(D_8007DB78+0x14));
 (*(f32*)((char*)arg0+4)) += (*(f32*)((char*)arg0+0x1C))*(*(f32*)(D_8007DB78+0x14));
 (*(f32*)((char*)arg0+0x24)) += (*(f32*)((char*)arg0+0x30));
 (*(f32*)((char*)arg0+0x30)) *= *(f32*)0x215980;
 (*(f32*)((char*)arg0+0x1C)) -= (*(f32*)(D_8007DB78+0x14)) * *(f32*)0x215984;
 if (*(f32*)((char*)arg0+4)<D_8005E6E8) {
 v=func_80296BC0(0,0,D_80036D80);
 if(v) {
 ret=func_80113AD0(); fv0=(f32)((ret%40)+0x46);
 (*(f32*)((char*)v+0x50))=fv0; (*(f32*)((char*)v+0x54))=fv0;
 (*(f32*)((char*)v+0xC))=func_8022EC3C(*(f32*)0x215988)+*(f32*)0x21598C;
 (*(s32*)((char*)v+0x24))=D_80036B1C; (*(s32*)((char*)v+0x28))=D_80036B20; (*(s32*)((char*)v+0x2C))=D_80036B24;
 fs0=*(f32*)0x215990; (*(f32*)((char*)v+0x4C))=func_8022EC3C(fs0)+fs0;
 }
 (*(volatile f32*)((char*)arg0+0x50))=z; (*(volatile f32*)((char*)arg0+0x54))=z;
 }
}
