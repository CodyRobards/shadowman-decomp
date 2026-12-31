#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
s32 random_next();
f32 random_scaled(f32);
void *spawn_particle(s32, s32, char *);
extern char D_80036D18[];

typedef struct { unsigned char pad_0[44]; float field_2C; unsigned char pad_30[28]; float field_4C; float field_50; float field_54; int field_58; float field_5C; unsigned char pad_60[12]; int field_6C; unsigned char pad_70[2]; signed char field_72; } __repair_record_temp_v0;

/**
 * Spawns one type-0x47 particle from template D_80036D18 at the caller's position/velocity offsets
 * (see spawn_impact_particle_burst). On success it randomises spin (random_next() % 360), scale and
 * equal duration/life from random_scaled(), sets type id 0x47 and flags=1 with the pooled drag
 * constant, and returns the particle or NULL.
 */
void *spawn_particle_type47(s32 arg0, s32 arg1) {
    s32 temp_v0_2;
    s32 angleQuotient;
    void *temp_v0;
    f32 temp_fv0;
    f32 arg1v;

    temp_v0 = spawn_particle(arg0, arg1, D_80036D18);
    if (temp_v0 != NULL) {
        temp_v0_2 = random_next();
        ((__repair_record_temp_v0*)temp_v0)->field_58 = 0;
        ((__repair_record_temp_v0*)temp_v0)->field_6C = 0x47;
        ((__repair_record_temp_v0*)temp_v0)->field_5C = *(f32 *)0x215998;
        angleQuotient = temp_v0_2 / 360;
        ((__repair_record_temp_v0*)temp_v0)->field_2C = (f32)(temp_v0_2 - (angleQuotient * 0x168));
        temp_fv0 = random_scaled(*(f32 *)0x215994) + *(f32 *)0x21599C;
        arg1v = *(f32 *)0x2159A0;
        ((__repair_record_temp_v0*)temp_v0)->field_72 = 1;
        ((__repair_record_temp_v0*)temp_v0)->field_4C = temp_fv0;
        temp_fv0 = random_scaled(arg1v) + *(f32 *)0x2159A4;
        ((__repair_record_temp_v0*)temp_v0)->field_54 = temp_fv0;
        ((__repair_record_temp_v0*)temp_v0)->field_50 = temp_fv0;
    }
    return temp_v0;
}

