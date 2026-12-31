extern const s16 D_216C3E;
s32 random_next();
s32 init_effect_lifetime(void *);
f32 random_offset(f32);
s32 play_sound_at(void *, s32, s16);

typedef struct {
    unsigned char pad_0[0x1C];
    s32 soundHandle;
    unsigned char pad_20[0x38 - 0x20];
    float duration;
    unsigned char pad_3C[0x48 - 0x3C];
    signed char colorRed;
    unsigned char colorGreen;
    unsigned char colorBlue;
    unsigned char pad_4B[5];
    unsigned char flags;
    signed char unk51;
    unsigned char pad_52[0x68 - 0x52];
    s32 unk68;
    unsigned char pad_6C[0x8C - 0x6C];
    float angleDegrees;
    unsigned char pad_90[8];
    float signedRate;
} __repair_record_arg0;

/**
 * Init hook for one effect node: initialises its lifetime, sets the
 * 0/0xB4/0xFF tint bytes and flags bit 1, loads the duration constant,
 * gives it a random angle (random_next % 360) and a signed rate
 * (random_offset of the rate constant, pushed away from zero so it
 * never lands near zero), clears unk68/unk51, then starts positional
 * sound 0x7F with pitch D_216C3E and stores the sound handle.
 */
void init_random_effect_node(void *effect) {
    unsigned char flags;
    float durationConst;
    float rateScale;
    float signedRateValue;
    u32 randomValue;

    init_effect_lifetime(effect);
    ((__repair_record_arg0 *)effect)->colorGreen = 0xB4;
    ((__repair_record_arg0 *)effect)->colorBlue = 0xFF;
    flags = ((__repair_record_arg0 *)effect)->flags;
    durationConst = *(f32 *)0x216A10;
    ((__repair_record_arg0 *)effect)->colorRed = 0;
    ((__repair_record_arg0 *)effect)->flags = flags | 1;
    ((__repair_record_arg0 *)effect)->duration = durationConst;
    randomValue = random_next();
    ((__repair_record_arg0 *)effect)->angleDegrees = (f32)((s32)randomValue % 360);
    rateScale = *(f32 *)0x216A14;
    signedRateValue = random_offset(rateScale);
    ((__repair_record_arg0 *)effect)->signedRate = signedRateValue;
    if (signedRateValue < 0.0f) {
        signedRateValue -= rateScale;
        ((__repair_record_arg0 *)effect)->signedRate = signedRateValue;
    } else {
        signedRateValue += rateScale;
        ((__repair_record_arg0 *)effect)->signedRate = signedRateValue;
    }

    ((__repair_record_arg0 *)effect)->unk68 = 0;
    ((__repair_record_arg0 *)effect)->unk51 = 0;
    ((__repair_record_arg0 *)effect)->soundHandle = play_sound_at((u8 *)effect + 0x54, 0x7F, D_216C3E);
}
