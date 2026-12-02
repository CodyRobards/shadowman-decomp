#define D_80075556 (*((s16 *)(D_80075518 + 0x3e)))
extern int D_80075558;
s32 func_80241504(f32 *, f32 *, s32, f32 *, f32);
extern u32 D_80036E08;
extern s32 D_800458F0;
extern char D_80075518[];
extern char D_80075568[];
extern char D_8007BBD0[];
extern void *D_8007BD6C;
extern void *D_8007BD70;
extern char D_8007DB88[];
void func_802A6DF4(void *arg0)
{
  char *__base_D_8007BBD0;
  f32 sp28[3]; f32 *var_v0; f32 temp_fs0; f32 temp_ft0; f32 temp_fv0f;
   f32 temp_t1_1; f32 temp_t1_2; f32 temp_t1_3; f32 temp_t2; f32 temp_t3;
  u32 var_s1; f32 sp38[4]; void *temp_s3; void *temp_v0; void *var_s0;
  temp_s3 = D_8007BD6C; __base_D_8007BBD0 = D_80075568;
  if (((*((u8 *) (((char *) (((*((s32 *) (((char *) arg0) + 0x44))) * 0x50) + (*((s32 *) (((char *) D_8007BD70) + 8))))) + 0x30))) & 2) && (((var_v0 = D_8007DB88 + 4, (*((s32 *) (((char *) D_8007BD70) + 0))) != 0x1E)) || ((var_v0 = D_8007DB88 + 4, ((unsigned) D_800458F0) == 0)))) {
    f32 sp18[3];
    temp_t1_1 = *((f32 *) (((char *) temp_s3) + 0x54)); sp28[0] = temp_t1_1;
    temp_t2 = *((f32 *) (((char *) temp_s3) + 0x58)); temp_t3 = *((f32 *) (((char *) temp_s3) + 0x5C));
    sp28[1] = temp_t2; sp28[2] = temp_t3; sp18[0] = temp_t1_1; sp18[1] = temp_t2; sp18[2] = temp_t3;
    temp_t1_2 = *var_v0; temp_t2 = sp28[0] + ((*((f32 *) (((char *) temp_s3) + 0x6C))) * temp_t1_2); sp28[0] = temp_t2;
    temp_ft0 = sp28[1] + ((*((f32 *) (((char *) temp_s3) + 0x70))) * temp_t1_2); sp28[1] = temp_ft0;
    temp_t1_3 = sp28[2] + ((*((f32 *) (((char *) temp_s3) + 0x74))) * temp_t1_2); sp28[2] = temp_t1_3;
    if (((temp_t2 == sp18[0]) && (temp_t2 == sp18[1])) && (temp_t1_3 == sp18[2])) { do { sp28[1] = temp_ft0 + (*((f32 *) 0x2162F0)); } while (0); }
    if (func_80241504(sp18, sp28, *((s32 *) (((char *) temp_s3) + 0x24)), __base_D_8007BBD0 + 0x24, (f32) (*((u16 *) (((char *) (*((void **) (((char *) __base_D_8007BBD0) + 0x64)))) + 0x12)))) != 0) {
      var_s1 = 0;
      if (D_80075556 != 0) {
        temp_fs0 = *((f32 *) 0x2162F4);
        do {
          var_s0 = D_80075558 + 0x2C;
          do {
            sp38[2] = *((f32 *) var_s0); sp38[0] = *((f32 *) (((char *) var_s0) - 8)); sp38[1] = *((f32 *) (((char *) var_s0) - 4));
            if ((func_80241504(sp18, sp28, *((s32 *) (((char *) temp_s3) + 0x24)), sp38, temp_fs0) != 0) && (((u32) D_80036E08) < 0xAU)) {
              char *__base_D_8007BBD0_a1; __base_D_8007BBD0_a1 = D_8007BBD0;
              *((D_80036E08 * 0x24) + __base_D_8007BBD0_a1) = 3; temp_v0 = (D_80036E08 * 0x24) + __base_D_8007BBD0_a1;
              *((f32 *) (((char *) temp_v0) + 0xC)) = sp28[0]; *((f32 *) (((char *) temp_v0) + 0x10)) = sp28[1]; *((f32 *) (((char *) temp_v0) + 0x14)) = sp28[2]; D_80036E08 += 1;
              *((u32 *) (((char *) ((D_80036E08 * 0x24) + __base_D_8007BBD0_a1)) + 0x1C)) = var_s1;
            }
            var_s1 += 1; var_s0 += 0x40;
          } while (var_s1 < ((u32) D_80075556));
        } while (0);
      }
    }
  }
}
