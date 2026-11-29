void *func_80233CD8(s32, u8);
s32 func_8026E698(void);
extern void *D_8005E9F0;
extern s32 D_8005EA14, D_80074BB0;
extern u16 D_80075F80;
void func_8026E4E8(f32 *arg0, s8 arg1) {
 s32 var_s3; s32 idx; s32 off; u8 s1; u8 *temp; u8 *rec;
 var_s3 = D_80074BB0;
 if (func_8026E698() == -1) {
   idx = (s16)D_80075F80;
   D_80075F80 = idx + 1;
   do { do { do { do { s1 = *(u8 *)((u8 *)D_8005E9F0 + 3); } while (0); } while (0); } while (0); } while (0);
   temp = func_80233CD8(D_8005EA14, s1);
   off = idx * 10;
   rec = (u8 *)&D_80075F80 + off;
   *(s16 *)(rec + 0) = (s16)((s32)arg0[0] - (s32)*(f32 *)(temp + 0x24));
   *(s16 *)(rec + 2) = (s16)((s32)arg0[1] - (s32)*(f32 *)(temp + 0x28));
   *(s16 *)(rec + 4) = (s16)((s32)arg0[2] - (s32)*(f32 *)(temp + 0x2c));
   rec[8] = s1;
   switch (D_80074BB0) {
     case 1: var_s3 = 0x11; break;
     case 2: var_s3 = 0x12; break;
     case 3: var_s3 = 0x13; break;
     case 16: var_s3 = 0; break;
   }
   rec = (u8 *)&D_80075F80 + off;
   rec[6] = var_s3;
   rec[7] = arg1;
 }
}
