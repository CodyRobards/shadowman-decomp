s32 random_next();
s32 init_effect_lifetime();
typedef struct { s32 w[3]; } __repair_words3;
typedef struct { unsigned char pad_0[56]; float duration; unsigned char pad_3C[12]; signed char colorRed; unsigned char colorGreen; unsigned char colorBlue; unsigned char pad_4B[5]; unsigned char flags; signed char unk51; unsigned char pad_52[38]; float field_78; int field_7C; unsigned char pad_80[12]; float angleDegrees; } __repair_record_arg0;
/**
 * Effect-node init hook (twin of init_random_effect_node): runs the
 * lifetime init, sets tint red=0/green=0xB4/blue=0xFF with flag bit 0,
 * loads the duration constant (0x216AF8), gives a random angle in
 * 0..359 degrees, copies the position triple at +0x54 to +0x60, then
 * loads field78 (0x216AFC) and clears field7C.
 */
void init_effect_node_with_random_angle(void *effectNode) {
    unsigned char flags;
    float constantFloat;
    init_effect_lifetime();
    (((__repair_record_arg0*)effectNode)->colorGreen) = 0xB4;
    (((__repair_record_arg0*)effectNode)->colorBlue) = 0xFF;
    flags = ((__repair_record_arg0*)effectNode)->flags;
    constantFloat = *(f32 *)0x216AF8;
    (((__repair_record_arg0*)effectNode)->colorRed) = 0;
    (((__repair_record_arg0*)effectNode)->unk51) = 0;
    ((__repair_record_arg0*)effectNode)->flags = flags | 1;
    (((__repair_record_arg0*)effectNode)->duration) = constantFloat;
    (((__repair_record_arg0*)effectNode)->angleDegrees) = (f32)(random_next() % 360);
    (*(__repair_words3 *)((char *)(effectNode) + 0x60)) = *(__repair_words3 *)((s8 *)effectNode + 0x54);
    (((__repair_record_arg0*)effectNode)->field_78) = *(f32 *)0x216AFC;
    (((__repair_record_arg0*)effectNode)->field_7C) = 0;
}
