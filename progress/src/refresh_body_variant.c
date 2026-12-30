extern s32 D_800458F0;
extern s32 gTextLineStyleCode;
extern s32 D_8007C2F8;
extern s32 gBodyVariantCountdown;
extern s32 gBodyVariantRoll;
extern s32 gBodyVariantInterval;
extern s32 gFrameTicks;
s32 prng_rand();
void apply_variant_to_body_records(s32, s32);

void refresh_body_variant(s32 arg0) {
    if (D_800458F0 != 0 && gTextLineStyleCode == arg0) {
        if (D_8007C2F8 == 1) {
            gBodyVariantCountdown -= gFrameTicks;
            if (gBodyVariantCountdown < 0) {
                gBodyVariantCountdown = gBodyVariantInterval;
                gBodyVariantRoll = prng_rand() & 3;
                apply_variant_to_body_records(arg0, (u8)(gBodyVariantRoll + 1));
            }
            return;
        }
    }
    apply_variant_to_body_records(arg0, 1);
}

