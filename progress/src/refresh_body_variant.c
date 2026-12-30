extern s32 D_800458F0;
extern s32 gTextLineStyleCode;
extern s32 gBodyVariantMode;
extern s32 gBodyVariantCountdown;
extern s32 gBodyVariantRoll;
extern s32 gBodyVariantInterval;
extern s32 gFrameTicks;
s32 prng_rand();
void apply_variant_to_body_records(s32, s32);

/**
 * Refreshes the current body's variant byte. When the effect flag D_800458F0 is set, the body matches
 * the current text-line style code, and gBodyVariantMode is 1, a countdown ticks down by gFrameTicks;
 * when it expires it reloads from gBodyVariantInterval, rolls a new variant (prng_rand() & 3, stored
 * +1), and writes it into the body's records via apply_variant_to_body_records. Otherwise the body is
 * reset to variant 1.
 */
void refresh_body_variant(s32 body) {
    if (D_800458F0 != 0 && gTextLineStyleCode == body) {
        if (gBodyVariantMode == 1) {
            gBodyVariantCountdown -= gFrameTicks;
            if (gBodyVariantCountdown < 0) {
                gBodyVariantCountdown = gBodyVariantInterval;
                gBodyVariantRoll = prng_rand() & 3;
                apply_variant_to_body_records(body, (u8)(gBodyVariantRoll + 1));
            }
            return;
        }
    }
    apply_variant_to_body_records(body, 1);
}

