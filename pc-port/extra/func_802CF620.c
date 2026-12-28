/* PC port of in-build asm function func_802CF620 (level package loader).
 * Adapted from the m2c draft of asm/nonmatchings/code_802BF468/func_802CF620.s,
 * using explicit 32-bit layouts for N64 pointers/structures. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct { u8 pad0[0x10]; s32 unk10; s16 unk14; } CbArg;
typedef struct { u32 unk0, unk4; } Pair;

typedef struct {
    u8 pad0[0x18];
    s32 unk18, unk1C, unk20;
    f32 unk24, unk28, unk2C;
    u8 pad30[0x34];
    u32 unk64;
    s32 unk68;
    u32 unk6C;
    u8 unk70;
    u8 pad71[0x0F];
    s32 unk80;
} LvlA;

typedef struct {
    s32 unk0;
    u32 unk4, unk8, unkC;
    s32 unk10, unk14, unk18;
    s16 unk1C, unk1E, unk20, unk22;
    u8 pad24[0x10];
} LvlHdr;

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[0x1C];
    s16 unk30, unk32, unk34, unk36, unk38, unk3A, unk3C;
    u8 unk3E;
    u8 pad3F[0x15];
} ModelA;

typedef struct {
    u32 unk0, unk4, unk8, unkC, unk10, unk14, unk18;
    u8 unk1C, unk1D, pad1E[2];
    u32 unk20, unk24;
} LvlRec;

/* Prototypes intentionally unprototyped: all calls use integer registers and
 * 32-bit N64 addresses, matching the generated PC game ABI. */
s32 func_801043F8();
s32 func_80104CFC();
s32 func_80104E4C();
s32 func_80104EA4();
s32 func_80104EC4();
s32 func_8011BA20();
s32 func_80227B30();
s32 func_8023325C();
s32 func_802332F8();
s32 func_8023343C();
s32 func_80233578();
s32 func_802336A4();
s32 func_8023375C();
s32 func_80233DC4();
s32 func_8023648C();
s32 func_802364D0();
s32 func_8023904C();
s32 func_80239174();
s32 func_80239864();
s32 func_8023C3E0();
s32 func_80241DC0();
s32 func_802420E0();
s32 func_802621D0();
s32 func_802D0850();
s32 func_802D1544();
s32 func_802D166C();
s32 func_802D170C();

extern u8 D_209890[];
extern u8 D_218880[];
extern u8 D_8002D330[];
extern u8 D_8004DF50[];
extern s32 D_800458E0;
extern u32 D_8004DF44;
extern s32 D_8005E90C, D_8005E9C0, D_8005E9D4, D_8005E9DC;
extern u32 D_8005E9EC, D_8005E9F0;
extern s32 D_8005E9F8, D_8005E9FC, D_8005EA0C;
extern u32 D_8005EA14;
extern u32 D_80061A10;
extern s32 D_80074BB0, D_80074CF0;
extern u32 D_8007BEF0;
extern Pair D_8007BEF8, D_8007BF00, D_8007BF08, D_8007BF10;
extern Pair D_8007BF18, D_8007BF20, D_8007BF28, D_8007BF30;

static u8 pc_lvl_flag(u32 idx) {
    u8 *p = D_209890 + (idx * 0x34u);
    return p[0x30];
}

void func_802CF620(CbArg *arg0) {
    u32 sp48, sp44, sp40, sp3C;
    u32 sp38, sp34, sp30, sp2C, sp28, sp24, sp20, sp1C, sp18;
    s32 temp_a1, temp_a1_2;
    s32 temp_v0, temp_v0_5, temp_v0_8;
    s32 var_a0, var_a1;
    u32 temp_fp, temp_s0, temp_s0_2, temp_s0_3, temp_s0_4, temp_s0_5;
    s32 temp_s0_6, temp_s0_7, temp_s0_8, temp_s0_9, temp_s0_10;
    s32 temp_s0_11, temp_s0_12, temp_s0_13, temp_s0_14, temp_s0_15;
    u32 temp_s1, temp_s2, temp_s3, temp_s4, temp_s5, temp_s6, temp_s6_2, temp_s6_3;
    u32 temp_t0, temp_t0_2;
    u32 temp_v0_2, temp_v0_7, temp_v0_9, temp_v0_10;
    u32 var_v1;
    u32 temp_v0_3, temp_v0_4, temp_v0_6, temp_v0_11, temp_v0_12, temp_v0_13;
    LvlRec *rec;
    LvlRec *rec2;

    func_80227B30();
    D_8005E9C0 = 0;
    D_8005E9D4 = 0;
    D_80074CF0 = 0;
    temp_v0 = func_80104CFC(arg0->unk10, arg0->unk14);
    D_8005E9FC = temp_v0;
    func_802364D0(D_8005E9FC);
    func_802364D0(D_8005E9FC);
    func_802364D0(D_8005E9FC);
    D_8004DF44 = 0xFFFFFFFFu;
    sp20 = (u32)func_8023904C();
    D_8005EA14 = (s32)sp20;
    if (func_802364D0(D_8005E9FC) == 0x45535F31) {
        func_802364D0(D_8005E9FC);
        temp_s0 = (u32)func_802364D0(D_8005E9FC);
        sp18 = ((u32)func_80104EA4(D_8005E9FC) + temp_s0) - 4;
        temp_s1 = (u32)func_802364D0(D_8005E9FC);
        temp_s2 = (u32)func_802364D0(D_8005E9FC);
        temp_s6 = (u32)func_802364D0(D_8005E9FC);
        temp_s5 = (u32)func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        temp_s4 = temp_s2 * 0x12;
        temp_s0_2 = (u32)func_802364D0(D_8005E9FC);
        temp_fp = (u32)func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        temp_s6_2 = temp_s6 * 0x10;
        func_802364D0(D_8005E9FC);
        sp2C = (u32)func_802364D0(D_8005E9FC);
        sp30 = (u32)func_802364D0(D_8005E9FC);
        sp24 = (u32)func_802364D0(D_8005E9FC);
        sp28 = (u32)func_802364D0(D_8005E9FC);
        temp_v0_2 = (u32)func_802364D0(D_8005E9FC);
        temp_s3 = temp_s1 * 6;
        D_800458E0 = (s32)(temp_s0_2 + 0x1E);
        sp3C = temp_v0_2;
        D_8007BEF8.unk0 = (u32)func_801043F8(temp_s3, 2, 0);
        temp_v0_3 = (u32)func_801043F8(temp_s4, 2, 0);
        sp40 = temp_s6_2;
        D_8007BF00.unk0 = temp_v0_3;
        temp_s0_3 = temp_s5 * 6;
        D_8007BF08.unk0 = (u32)func_801043F8(temp_s6_2, 2, 0);
        D_8007BF10.unk0 = (u32)func_801043F8(temp_s0_3, 2, 0);
        D_8007BF18.unk0 = (u32)func_801043F8((u32)D_800458E0 * 0x5C, 2, 0);
        D_8007BF20.unk0 = (u32)func_801043F8(temp_fp, 2, 0);
        D_8007BF20.unk0 = (u32)func_801043F8(temp_fp, 2, 0);
        temp_t0 = sp24 * 4;
        sp44 = temp_t0;
        D_8007BF28.unk0 = (u32)func_801043F8(temp_t0, 2, 0);
        temp_t0_2 = sp28 * 8;
        sp48 = temp_t0_2;
        D_8007BF30.unk0 = (u32)func_801043F8(temp_t0_2, 2, 0);
        D_8007BEF8.unk4 = (u32)func_801043F8(temp_s3, 2, 0);
        D_8007BF00.unk4 = (u32)func_801043F8(temp_s4, 2, 0);
        D_8007BF08.unk4 = (u32)func_801043F8(sp40, 2, 0);
        D_8007BF10.unk4 = (u32)func_801043F8(temp_s0_3, 2, 0);
        D_8007BF18.unk4 = (u32)func_801043F8((u32)D_800458E0 * 0x5C, 2, 0);
        D_8007BF20.unk4 = (u32)func_801043F8(temp_fp, 2, 0);
        D_8007BF28.unk4 = (u32)func_801043F8(sp44, 2, 0);
        D_8007BF30.unk4 = (u32)func_801043F8(sp48, 2, 0);
        temp_s0_4 = sp3C * 0x28;
        temp_v0_4 = (u32)func_801043F8(temp_s0_4, 2, 0);
        D_8007BEF0 = temp_v0_4;
        func_8011BA20((s8 *)(unsigned long)temp_v0_4, 0, temp_s0_4);
        var_v1 = 0;
        if (sp3C != 0) {
            var_a0 = 0;
            do {
                var_v1 += 1;
                rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)var_a0);
                rec->unk1C = 0xFF;
                var_a0 += 0x28;
            } while (var_v1 < sp3C);
        }
        if (sp2C != 0) {
            sp34 = (u32)func_801043F8((s32)sp2C, 2, 0);
        } else {
            sp34 = 0;
        }
        if (sp30 != 0) {
            sp38 = (u32)func_801043F8((s32)sp30, 2, 0);
        } else {
            sp38 = 0;
        }
loop_11:
        if ((u32)func_80104EA4(D_8005E9FC) < sp18) {
            temp_v0_5 = func_802364D0(D_8005E9FC);
            switch ((u32)temp_v0_5) {
            case 0x53435452:
                D_8005E9C0 += 1;
                temp_s6_3 = (u32)func_802364D0(D_8005E9FC);
                temp_s0_5 = (u32)func_802364D0(D_8005E9FC);
                func_802D0850((s32)(unsigned long)D_218880, (s32)temp_s6_3, (s32)(sp3C - 1));
                D_8005E9EC = (u32)func_8023C3E0();
                D_8005E9F0 = (u32)func_801043F8(0x34, 2, 0);
                temp_v0_6 = (u32)func_801043F8(0x54, 2, 0);
                temp_a1 = (s32)(temp_s6_3 * 0x28);
                D_80061A10 = temp_v0_6;
                rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
                rec->unk1C = 0xFF;
                rec->unk20 = temp_v0_6;
                rec->unk24 = D_8005E9F0;
                ((ModelA *)(unsigned long)D_80061A10)->unk3E = 0;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk6C = D_8005E9F0;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk64 = D_80061A10;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk24 = (f32)func_802364D0(D_8005E9FC, temp_a1, D_8005E9EC);
                ((LvlA *)(unsigned long)D_8005E9EC)->unk28 = (f32)func_802364D0(D_8005E9FC);
                temp_v0_7 = (u32)func_802364D0(D_8005E9FC);
                ((LvlA *)(unsigned long)D_8005E9EC)->unk70 = 0xFF;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk2C = (f32)temp_v0_7;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk18 = 0;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk1C = 0;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk20 = 0;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk80 = D_8005E90C;
                ((LvlA *)(unsigned long)D_8005E9EC)->unk68 = 0;
                func_80239864((s32)(unsigned long)D_8002D330, (s32)(D_8005E9EC + 0x34), (s32)D_8005E9EC, D_8005E90C);
                ((LvlHdr *)(unsigned long)D_8005E9F0)->unk0 = (s32)temp_s6_3;
                ((LvlHdr *)(unsigned long)D_8005E9F0)->unk10 = 0;
                ((LvlHdr *)(unsigned long)D_8005E9F0)->unk18 = 0;
                ((ModelA *)(unsigned long)D_80061A10)->unk3C = 5;
                sp20 = (u32)func_80239174((s32)sp20, (s32)D_8005E9EC, 0, 0, 0x80);
                sp1C = ((u32)func_80104EA4(D_8005E9FC) + temp_s0_5) - 0x10;
                ((LvlHdr *)(unsigned long)D_8005E9F0)->unk22 = 0;
loop_27:
                if ((u32)func_80104EA4(D_8005E9FC) < sp1C) {
                    temp_v0_8 = func_802364D0(D_8005E9FC);
                    switch ((u32)temp_v0_8) {
                    case 0x56455254:
                        ((ModelA *)(unsigned long)D_80061A10)->unk32 = (s16)func_802364D0(D_8005E9FC);
                        temp_s0_6 = func_802364D0(D_8005E9FC);
                        rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
                        rec->unk8 = (u32)func_80104EA4(D_8005E9FC);
                        func_80104E4C(D_8005E9FC, temp_s0_6 - 4, 1);
                        break;
                    case 0x46414345:
                        ((ModelA *)(unsigned long)D_80061A10)->unk30 = (s16)func_802364D0(D_8005E9FC);
                        temp_s0_7 = func_802364D0(D_8005E9FC);
                        rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
                        rec->unkC = (u32)func_80104EA4(D_8005E9FC);
                        func_80104E4C(D_8005E9FC, temp_s0_7 - 4, 1);
                        break;
                    case 0x55564E56:
                        ((ModelA *)(unsigned long)D_80061A10)->unk36 = (s16)func_802364D0(D_8005E9FC);
                        temp_s0_8 = func_802364D0(D_8005E9FC);
                        temp_v0_9 = (u32)func_80104EA4(D_8005E9FC);
                        rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
                        rec->unk1D = 0;
                        rec->unk0 = temp_v0_9;
                        func_80104E4C(D_8005E9FC, temp_s0_8 - 4, 1);
                        break;
                    case 0x55564E4E:
                        ((ModelA *)(unsigned long)D_80061A10)->unk36 = (s16)func_802364D0(D_8005E9FC);
                        temp_s0_9 = func_802364D0(D_8005E9FC);
                        temp_v0_10 = (u32)func_80104EA4(D_8005E9FC);
                        rec2 = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
                        rec2->unk1D = 1;
                        rec2->unk0 = temp_v0_10;
                        func_80104E4C(D_8005E9FC, temp_s0_9 - 4, 1, rec2);
                        break;
                    case 0x55565F43:
                        ((ModelA *)(unsigned long)D_80061A10)->unk38 = (s16)func_802364D0(D_8005E9FC);
                        temp_s0_10 = func_802364D0(D_8005E9FC);
                        rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
                        rec->unk14 = (u32)func_80104EA4(D_8005E9FC);
                        func_80104E4C(D_8005E9FC, temp_s0_10 - 4, 1);
                        break;
                    case 0x564E5F43:
                        if (pc_lvl_flag((u32)D_80074BB0) & 1) {
                            goto block_84;
                        } else {
                            goto block_68;
                        }
                        break;
                    case 0x564E5F4E:
                        if (pc_lvl_flag((u32)D_80074BB0) & 1) {
                            goto block_68;
                        }
                        goto block_84;
                    case 0x434F4546:
                        ((ModelA *)(unsigned long)D_80061A10)->unk34 = (s16)func_802364D0(D_8005E9FC);
                        temp_s0_12 = func_802364D0(D_8005E9FC);
                        rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
                        rec->unk4 = (u32)func_80104EA4(D_8005E9FC);
                        func_80104E4C(D_8005E9FC, temp_s0_12 - 4, 1);
                        break;
                    case 0x4E56524F:
                        if (pc_lvl_flag((u32)D_80074BB0) & 1) {
                            temp_s0_13 = func_802364D0(D_8005E9FC);
                            func_802364D0(D_8005E9FC);
                            var_a1 = temp_s0_13 - 4;
                            goto block_86;
                        }
block_82:
                        func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        func_8023375C((s32)temp_s6_3);
                        break;
                    case 0x4E4F4445:
                        ((LvlHdr *)(unsigned long)D_8005E9F0)->unk1E = (s16)func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        temp_v0_11 = (u32)func_801043F8((s32)(((LvlHdr *)(unsigned long)D_8005E9F0)->unk1E * 0x22), 2, 0);
                        ((LvlHdr *)(unsigned long)D_8005E9F0)->unk4 = temp_v0_11;
                        func_80233578(temp_v0_11, (s32)((LvlHdr *)(unsigned long)D_8005E9F0)->unk1E);
                        break;
                    case 0x4C454146:
                        ((LvlHdr *)(unsigned long)D_8005E9F0)->unk20 = (s16)func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        temp_v0_12 = (u32)func_801043F8((s32)(((LvlHdr *)(unsigned long)D_8005E9F0)->unk20 * 0x28), 2, 0);
                        ((LvlHdr *)(unsigned long)D_8005E9F0)->unk8 = temp_v0_12;
                        func_8023343C(temp_v0_12, (s32)((LvlHdr *)(unsigned long)D_8005E9F0)->unk20);
                        break;
                    case 0x44424F58:
                        ((LvlHdr *)(unsigned long)D_8005E9F0)->unk22 = (s16)func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        temp_v0_13 = (u32)func_801043F8((s32)(((LvlHdr *)(unsigned long)D_8005E9F0)->unk22 * 0x1C), 2, 0);
                        ((LvlHdr *)(unsigned long)D_8005E9F0)->unkC = temp_v0_13;
                        func_802336A4(temp_v0_13, (s32)((LvlHdr *)(unsigned long)D_8005E9F0)->unk22);
                        break;
                    case 0x534C4954:
                        if (pc_lvl_flag((u32)D_80074BB0) & 1) {
                            func_8023648C(D_8005E9FC);
                            func_8023648C(D_8005E9FC);
                            goto block_85;
                        }
block_80:
                        rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
                        rec->unk10 = (u32)func_80104EA4(D_8005E9FC);
                        func_8023648C(D_8005E9FC);
                        func_8023648C(D_8005E9FC);
                        temp_a1_2 = func_802364D0(D_8005E9FC) - 4;
                        ((LvlHdr *)(unsigned long)D_8005E9F0)->unk10 = 0;
                        ((LvlHdr *)(unsigned long)D_8005E9F0)->unk18 = 0;
                        func_80104E4C(D_8005E9FC, temp_a1_2, 1);
                        break;
                    case 0x50565332:
                        func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        sp34 = (u32)func_802D1544((s32)sp34);
                        break;
                    case 0x534B5931:
                        func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        sp38 = (u32)func_802D166C((s32)sp38);
                        break;
                    case 0x534C494E:
                        if (pc_lvl_flag((u32)D_80074BB0) & 1) {
                            goto block_80;
                        }
                        goto block_84;
                    case 0x4E56524E:
                        if (pc_lvl_flag((u32)D_80074BB0) & 1) {
                            goto block_82;
                        }
                        temp_s0_14 = func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        var_a1 = temp_s0_14 - 4;
                        goto block_86;
                    default:
                        goto block_84;
                    }
                    goto loop_27;
                }
                func_802332F8();
                func_8023325C();
                ((ModelA *)(unsigned long)D_80061A10)->unk12 = 0;
                break;
            case 0x414E5458:
                func_802364D0(D_8005E9FC);
                func_80241DC0();
                break;
            case 0x564E5F4E:
                if (pc_lvl_flag((u32)D_80074BB0) & 1) {
                    func_802364D0(D_8005E9FC);
                    func_802364D0(D_8005E9FC);
                    func_802D170C(D_8005E9F8, D_8005E9DC);
                } else {
                    goto block_96;
                }
                break;
            case 0x53465821:
                func_802364D0(D_8005E9FC);
                func_802364D0(D_8005E9FC);
                func_80104EC4((s32)(unsigned long)D_8004DF50, 0x100, 1, D_8005E9FC);
                break;
            case 0x48414C4F:
                temp_s0_15 = func_802364D0(D_8005E9FC);
                func_802364D0(D_8005E9FC);
                func_802621D0(D_8005E9FC, (u32)temp_s0_15);
                break;
            case 0x534E4453:
                D_8004DF44 = (u32)func_80104EA4(D_8005E9FC);
                goto block_96;
            case 0x53545854:
                func_802364D0(D_8005E9FC);
                func_802364D0(D_8005E9FC);
                func_802420E0(D_8005E9FC);
                break;
            default:
                goto block_96;
            }
            goto loop_11;
        }
        goto loop_done;
block_68:
        ((ModelA *)(unsigned long)D_80061A10)->unk3A = (s16)func_802364D0(D_8005E9FC);
        temp_s0_11 = func_802364D0(D_8005E9FC);
        rec = (LvlRec *)(unsigned long)(D_8007BEF0 + (u32)temp_a1);
        rec->unk18 = (u32)func_80104EA4(D_8005E9FC);
        func_80104E4C(D_8005E9FC, temp_s0_11 - 4, 1);
        goto loop_27;
block_84:
        func_802364D0(D_8005E9FC);
block_85:
        var_a1 = func_802364D0(D_8005E9FC) - 4;
block_86:
        func_80104E4C(D_8005E9FC, var_a1, 1);
        goto loop_27;
block_96:
        func_802364D0(D_8005E9FC);
        func_80104E4C(D_8005E9FC, func_802364D0(D_8005E9FC) - 4, 1);
        goto loop_11;
loop_done:
        ;
    }
    D_8005E9D4 = (s32)(sp3C - 1);
    D_8005EA0C = -1;
    func_80233DC4();
}

