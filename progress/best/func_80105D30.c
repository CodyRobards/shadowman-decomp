/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
extern unsigned char D_80059085;
s32 func_80103170();
s32 func_80105C44();
s32 func_801144F0();
s32 func_80114878();
extern char D_80058F08[];

void func_80105D30(void) {
    void *temp_s0;

    func_80103170();
    func_80105C44(2, 3);
    if (D_80059085 != 0) {
        temp_s0 = D_80058F08 + 0xAC;
        func_80114878(D_80058F08, temp_s0, 0);
        func_801144F0(temp_s0);
        func_801144F0(temp_s0);
        func_801144F0(temp_s0);
        func_801144F0(temp_s0);
    }
loop_2:
    goto loop_2;
}
