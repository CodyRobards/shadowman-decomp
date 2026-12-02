extern u32 D_800458E0;
extern s32 D_8005E9FC;
s32 func_802364D0(s32);
s16 func_8023648C(s32);
typedef struct { s16 value; } __repair_deref_s16;

void func_802D1180(s16 *arg0, s32 arg2, s32 arg3) {
  s32 __repair_call_argument;
    s16 *var_v1;
    s32 var_s7;
    s16 temp_fp;
    s32 var_s6;

    __repair_call_argument = D_8005E9FC;
    do {
      temp_fp = func_8023648C(__repair_call_argument);
    } while (0);
    var_s6 = 0;
    func_802364D0(D_8005E9FC);
    var_s7 = 0;
    var_v1 = arg0; if (D_800458E0 != 0) {
        do {
            (((__repair_deref_s16 *) var_v1)->value) = -1;
            var_s7 += 1;
            var_v1 += 0x5C / 2;
        } while (var_s7 < (u32) D_800458E0);
    }
}
