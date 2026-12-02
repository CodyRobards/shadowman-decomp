/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
s32 func_80107E64();
s32 func_80116D80();
extern char D_8004DAEC[];
extern char D_8004DF20[];
extern s32 jtbl_1005A0;
extern s32 jtbl_1005C0;

struct __rows___base_jtbl_1005A0_4 { struct { s32 m0; } e[1]; };
struct __rows___base_jtbl_1005C0_4 { struct { s32 m0; } e[1]; };
s32 func_80108630(void) {
    s32 *__base_jtbl_1005C0;
    char *__base_D_8004DAEC;
    u32 *sp10;
    s32 temp_v0;
    s32 var_s4;
    char *var_s1;
    u32 temp_v1;
    u32 temp_v1_2;
    s32 *__base_jtbl_1005A0;

    __base_jtbl_1005A0 = &jtbl_1005A0;

    func_80107E64();
    __base_D_8004DAEC = D_8004DAEC;
    var_s1 = __base_D_8004DAEC + 0x5C;
    var_s4 = 0;
    for (;;) {
        temp_v1_2 = *(u32 *)var_s1;
        if (temp_v1_2 < 7U) {/*__repair_call_balance*/if(var_s4){
            return (((struct __rows___base_jtbl_1005A0_4 *)__base_jtbl_1005A0)->e[temp_v1_2].m0);}else{
            return (((struct __rows___base_jtbl_1005A0_4 *)__base_jtbl_1005A0)->e[temp_v1_2].m0);}
        }
        var_s4 += 1;
        var_s1 += 0xC;
        do { if (var_s4 >= 0x10) {
for (;;)
{
            do
            {
              temp_v0 = func_80116D80(D_8004DF20, &sp10, 0);
            }
            while (0);
            if (temp_v0 != -1) {
                { u32 *__fence_sp10; do { __fence_sp10 = sp10; } while (0); temp_v1 = *__fence_sp10; }
                if (temp_v1 < 7U) {
                    __base_jtbl_1005C0 = &jtbl_1005C0;
                    return (((struct __rows___base_jtbl_1005C0_4 *)__base_jtbl_1005C0)->e[temp_v1].m0);
                }
                continue;
            }
break;
}
            return temp_v0;
        } } while (0);
        continue;
        break;
    }
}
