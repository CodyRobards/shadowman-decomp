extern s32 D_80052774; extern s32 D_80075518; extern s32 *D_8007555C; extern s32 D_800755F8; extern s32 D_8007BDF0; extern s32 D_8007BE2C;
void func_802BC2F4(void) {
char *__repair_addr;

 s32 i, j, *p;
 f32 x;
 f32 x_1;
 f32 x_2;
 f32 x_3;
 int temp;
 s8 *temp2;
 temp2 = (s8 *)&D_80075518;
 if (D_800755F8 != 0 || D_8007BDF0 == 0) goto fade;
 if (D_8007BDF0 != D_8007BE2C) goto fade;
 temp = *(u16 *)(temp2 + 0x1c) & 0x400;
 if (temp) goto done;
 {
  s32 __dummy;
  __dummy=0;
 }
 if (0) {
  if (D_8007BDF0 == D_8007BE2C) {
   if (*(u16 *)((s8 *)&D_80075518 + 0x1c) & 0x400) goto done;
   for (i=0; i<D_80052774; i++) {
    p=*(s32 **)((s8 *)&D_80075518+0x44);
    x_1=*(f32 *)((s8 *)p+0x90+0x2c);
    *(f32 *)((s8 *)p+0x90+0x2c)=x_1+(*(f32 *)0x218028-x_1)**(f32 *)0x21802c;
   }
   p=D_8007555C;
   p[3*12+8]=p[0x110/4];
   p[3*12+9]=p[0x114/4];
   p[3*12+10]=p[0x118/4];
  } else goto fade;
 } else goto fade;
 goto done;
fade:
 p=*(s32 **)((s8 *)&D_80075518+0x44)+3*12;
__repair_addr = (char *)((s8 *)p+0x2c);

 x=*(f32 *)(__repair_addr);
 if (x != 0.0f) {
  for (j=0; j<D_80052774; j++) {
   x_2=*(f32 *)((s8 *)p+0x2c);
   *(f32 *)((s8 *)p+0x2c)=x_2-x_2**(f32 *)0x218018;
  }
  x_3=*(f32 *)((s8 *)p+0x2c);
  if (fabs((f64)x_3)<*(f64 *)0x218020) {
do {
   *(s32 *)((s8 *)p+0x2c)=0;
   p[8]=0;p[9]=0;p[10]=0;
} while (0);
}
 }
done:;
}
