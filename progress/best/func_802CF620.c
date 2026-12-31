/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 alloc_archive_entry_info(s32 *, s32); /* matched callee */
char * alloc_object(void); /* matched callee */
void allocate_level_entry_masks(void); /* matched callee */
void allocate_level_mask_buffer(void); /* matched callee */
void copy_matrix_3x4(f32 *, f32 *); /* matched callee */
void * create_list_head(void); /* matched callee */
void * insert_new_object_node(void **, s32, s32, s32, s32); /* matched callee */
void load_light_color_table(s32, u32); /* matched callee */
void load_palette_cycle_slots(void); /* matched callee */
void load_texture_animation_modes(s32); /* matched callee */
s32 mem_block_alloc_zeroed(s32, s32, s32); /* matched callee */
s32 read_stream_bytes(s32, s32, s32, s32); /* matched callee */
void rebuild_gamma_lut(void); /* matched callee */
void refresh_active_object_from_object_list(void); /* matched callee */
s8 * set_mem(s8 *, s8, s32); /* matched callee */
void stream_fill_color24_records(s32 *, s32); /* matched callee */
s32 stream_get_saved_pos(void *); /* matched callee */
void stream_level_bsp_nodes(void *, s32); /* matched callee */
void stream_level_dboxes(void *, s32); /* matched callee */
s32 stream_level_record_masks(s32); /* matched callee */
void stream_level_records(void *, s32); /* matched callee */
void stream_lighting_and_fade_data(s32); /* matched callee */
s32 stream_read_packed_bytes(u8 *); /* matched callee */
M2C_UNK debug_trace_stub(M2C_UNK *, s32, s32);      /* extern */
M2C_UNK stream_read_s16(s32);                       /* extern */
s32 stream_read_u32();                /* extern */
M2C_UNK stream_seek_to();  /* extern */
extern M2C_UNK D_00218880;
extern f32 D_8002D330;
extern s32 D_800458E0;
extern s32 D_8005E9C0;
extern s32 D_8005E9DC;
extern s32 gActiveModel;
extern s8 *gActiveObject;
extern M2C_UNK gContactCategoryTable;
extern s32 gCurrentLevel;
extern s32 gHighestModelEntryIndex;
extern s32 gLevelId;
extern s32 gLevelStream;
extern M2C_UNK gLevels;
extern s32 gLightColorCount;
extern s32 gModelEntries;
extern void **gObjectList;
extern s32 *gShadeTable;
extern s32 gSoundGroupIndex;
extern s32 gSoundPointsOffset;
extern s32 gTextureEntries;

typedef struct {
    char pad0[0x10];
    void *m10;
    s16 m14;
} Rec_func_802CF620_arg0;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802CF620_D_8007BEF8;
extern Rec_func_802CF620_D_8007BEF8 D_8007BEF8;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802CF620_D_8007BF00;
extern Rec_func_802CF620_D_8007BF00 D_8007BF00;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802CF620_D_8007BF08;
extern Rec_func_802CF620_D_8007BF08 D_8007BF08;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802CF620_D_8007BF10;
extern Rec_func_802CF620_D_8007BF10 D_8007BF10;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802CF620_D_8007BF18;
extern Rec_func_802CF620_D_8007BF18 D_8007BF18;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802CF620_D_8007BF20;
extern Rec_func_802CF620_D_8007BF20 D_8007BF20;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802CF620_D_8007BF28;
extern Rec_func_802CF620_D_8007BF28 D_8007BF28;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802CF620_D_8007BF30;
extern Rec_func_802CF620_D_8007BF30 D_8007BF30;
typedef struct {
    char pad0[0x1C];
    s8 m1C;
    char pad1D[0x3];
    s32 m20;
    s32 m24;
} Rec_func_802CF620_temp_a0;
typedef struct {
    char pad0[0x12];
    s16 m12;
    char pad14[0x1C];
    s16 m30;
    s16 m32;
    s16 m34;
    s16 m36;
    s16 m38;
    s16 m3A;
    s16 m3C;
    s8 m3E;
} Rec_func_802CF620_gActiveModel;
typedef struct {
    char pad0[0x18];
    s32 m18;
    s32 m1C;
    s32 m20;
    f32 m24;
    f32 m28;
    f32 m2C;
    char pad30[0x34];
    s32 m64;
    s32 m68;
    s32 m6C;
    s8 m70;
    char pad71[0xF];
    s32 m80;
} Rec_func_802CF620_gActiveObject;
typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
    s32 mC;
    s32 m10;
    char pad14[0x4];
    s32 m18;
    s16 m1C;
    s16 m1E;
    s16 m20;
    s16 m22;
} Rec_func_802CF620_gCurrentLevel;
typedef struct {
    s32 m0;
    char pad4[0x19];
    s8 m1D;
} Rec_func_802CF620_temp_a3;
typedef struct {
    s32 m0;
    char pad4[0x19];
    s8 m1D;
} Rec_func_802CF620_temp_v1;

void func_802CF620(void *arg0) {
    u32 sp18;
    u32 sp1C;
    void **sp20;
    s32 sp24;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    s32 sp44;
    s32 sp48;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_fp;
    s32 temp_s0;
    s32 temp_s0_10;
    s32 temp_s0_11;
    s32 temp_s0_12;
    s32 temp_s0_13;
    s32 temp_s0_14;
    s32 temp_s0_15;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s0_6;
    s32 temp_s0_7;
    s32 temp_s0_8;
    s32 temp_s0_9;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_s6_2;
    s32 temp_s6_3;
    s32 temp_t0;
    s32 temp_t0_2;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 var_a0;
    s32 var_a1;
    u32 var_v1;
    void *temp_a0;
    void *temp_a3;
    void *temp_v1;

    rebuild_gamma_lut();
    D_8005E9C0 = 0;
    gHighestModelEntryIndex = 0;
    gLightColorCount = 0;
    temp_v0 = alloc_archive_entry_info((((Rec_func_802CF620_arg0 *) arg0)->m10), (s32) (((Rec_func_802CF620_arg0 *) arg0)->m14));
    gLevelStream = temp_v0;
    stream_read_u32(temp_v0);
    stream_read_u32(gLevelStream);
    stream_read_u32(gLevelStream);
    gSoundPointsOffset = -1;
    sp20 = create_list_head();
    gObjectList = sp20;
    if (stream_read_u32(gLevelStream) == 0x45535F31) {
        stream_read_u32(gLevelStream);
        temp_s0 = stream_read_u32(gLevelStream);
        sp18 = (stream_get_saved_pos((void *) gLevelStream) + temp_s0) - 4;
        temp_s1 = stream_read_u32(gLevelStream);
        temp_s2 = stream_read_u32(gLevelStream);
        temp_s6 = stream_read_u32(gLevelStream);
        temp_s5 = stream_read_u32(gLevelStream);
        stream_read_u32(gLevelStream);
        stream_read_u32(gLevelStream);
        stream_read_u32(gLevelStream);
        temp_s4 = temp_s2 * 0x12;
        temp_s0_2 = stream_read_u32(gLevelStream);
        temp_fp = stream_read_u32(gLevelStream);
        stream_read_u32(gLevelStream);
        stream_read_u32(gLevelStream);
        temp_s6_2 = temp_s6 * 0x10;
        stream_read_u32(gLevelStream);
        sp2C = stream_read_u32(gLevelStream);
        sp30 = stream_read_u32(gLevelStream);
        sp24 = stream_read_u32(gLevelStream);
        sp28 = stream_read_u32(gLevelStream);
        temp_v0_2 = stream_read_u32(gLevelStream);
        temp_s3 = temp_s1 * 6;
        D_800458E0 = temp_s0_2 + 0x1E;
        sp3C = temp_v0_2;
        D_8007BEF8.m0 = mem_block_alloc_zeroed(temp_s3, 2, 0);
        temp_v0_3 = mem_block_alloc_zeroed(temp_s4, 2, 0);
        sp40 = temp_s6_2;
        D_8007BF00.m0 = temp_v0_3;
        temp_s0_3 = temp_s5 * 6;
        D_8007BF08.m0 = mem_block_alloc_zeroed(temp_s6_2, 2, 0);
        D_8007BF10.m0 = mem_block_alloc_zeroed(temp_s0_3, 2, 0);
        D_8007BF18.m0 = mem_block_alloc_zeroed(D_800458E0 * 0x5C, 2, 0);
        D_8007BF20.m0 = mem_block_alloc_zeroed(temp_fp, 2, 0);
        D_8007BF20.m0 = mem_block_alloc_zeroed(temp_fp, 2, 0);
        temp_t0 = sp24 * 4;
        sp44 = temp_t0;
        D_8007BF28.m0 = mem_block_alloc_zeroed(temp_t0, 2, 0);
        temp_t0_2 = sp28 * 8;
        sp48 = temp_t0_2;
        D_8007BF30.m0 = mem_block_alloc_zeroed(temp_t0_2, 2, 0);
        D_8007BEF8.m4 = mem_block_alloc_zeroed(temp_s3, 2, 0);
        D_8007BF00.m4 = mem_block_alloc_zeroed(temp_s4, 2, 0);
        D_8007BF08.m4 = mem_block_alloc_zeroed(sp40, 2, 0);
        D_8007BF10.m4 = mem_block_alloc_zeroed(temp_s0_3, 2, 0);
        D_8007BF18.m4 = mem_block_alloc_zeroed(D_800458E0 * 0x5C, 2, 0);
        D_8007BF20.m4 = mem_block_alloc_zeroed(temp_fp, 2, 0);
        D_8007BF28.m4 = mem_block_alloc_zeroed(sp44, 2, 0);
        D_8007BF30.m4 = mem_block_alloc_zeroed(sp48, 2, 0);
        temp_s0_4 = sp3C * 0x28;
        temp_v0_4 = mem_block_alloc_zeroed(temp_s0_4, 2, 0);
        gModelEntries = temp_v0_4;
        set_mem((s8 *) temp_v0_4, 0, temp_s0_4);
        var_v1 = 0;
        if (sp3C != 0) {
            var_a0 = 0;
            do {
                var_v1 += 1;
                M2C_FIELD((var_a0 + gModelEntries), s8 *, 0x1C) = -1;
                var_a0 += 0x28;
            } while (var_v1 < (u32) sp3C);
        }
        if (sp2C != 0) {
            sp34 = mem_block_alloc_zeroed(sp2C, 2, 0);
        } else {
            sp34 = 0;
        }
        if (sp30 != 0) {
            sp38 = mem_block_alloc_zeroed(sp30, 2, 0);
        } else {
            sp38 = 0;
        }
loop_11:
        if (stream_get_saved_pos((void *) gLevelStream) < sp18) {
            temp_v0_5 = stream_read_u32(gLevelStream);
            if (temp_v0_5 != 0x53465821) {
                if (temp_v0_5 <= 0x53465821) {
                    if (temp_v0_5 != 0x48414C4F) {
                        if (temp_v0_5 <= 0x48414C4F) {
                            if (temp_v0_5 != 0x414E5458) {
                                goto block_95;
                            }
                            stream_read_u32(gLevelStream);
                            load_palette_cycle_slots();
                        } else {
                            if (temp_v0_5 != 0x53435452) {
                                goto block_95;
                            }
                            D_8005E9C0 += 1;
                            temp_s6_3 = stream_read_u32(gLevelStream);
                            temp_s0_5 = stream_read_u32(gLevelStream);
                            debug_trace_stub(&D_00218880, temp_s6_3, sp3C - 1);
                            gActiveObject = alloc_object();
                            gCurrentLevel = mem_block_alloc_zeroed(0x34, 2, 0);
                            temp_v0_6 = mem_block_alloc_zeroed(0x54, 2, 0);
                            temp_a1 = temp_s6_3 * 0x28;
                            gActiveModel = temp_v0_6;
                            temp_a0 = temp_a1 + gModelEntries;
                            (((Rec_func_802CF620_temp_a0 *) temp_a0)->m1C) = -1;
                            (((Rec_func_802CF620_temp_a0 *) temp_a0)->m20) = temp_v0_6;
                            (((Rec_func_802CF620_temp_a0 *) temp_a0)->m24) = (s32) gCurrentLevel;
                            (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m3E) = 0;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m6C) = (s32) gCurrentLevel;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m64) = (s32) gActiveModel;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m24) = (f32) stream_read_u32(gLevelStream, temp_a1, gActiveObject);
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m28) = (f32) stream_read_u32(gLevelStream);
                            temp_v0_7 = stream_read_u32(gLevelStream);
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m70) = 0xFF;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m2C) = (f32) temp_v0_7;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m18) = 0;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m1C) = 0;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m20) = 0;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m80) = (s32) gTextureEntries;
                            (((Rec_func_802CF620_gActiveObject *) gActiveObject)->m68) = 0;
                            copy_matrix_3x4(&D_8002D330, (f32 *) (gActiveObject + 0x34));
                            (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m0) = temp_s6_3;
                            (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m10) = 0;
                            (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m18) = 0;
                            (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m3C) = 5;
                            sp20 = insert_new_object_node(sp20, (s32) gActiveObject, 0, 0, 0x80);
                            sp1C = (stream_get_saved_pos((void *) gLevelStream) + temp_s0_5) - 0x10;
                            (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m22) = 0;
loop_27:
                            if (stream_get_saved_pos((void *) gLevelStream) < sp1C) {
                                temp_v0_8 = stream_read_u32(gLevelStream);
                                if (temp_v0_8 != 0x534B5931) {
                                    if (temp_v0_8 <= 0x534B5931) {
                                        if (temp_v0_8 != 0x4C454146) {
                                            if (temp_v0_8 <= 0x4C454146) {
                                                if (temp_v0_8 != 0x44424F58) {
                                                    if (temp_v0_8 <= 0x44424F58) {
                                                        if (temp_v0_8 != 0x434F4546) {
                                                            goto block_84;
                                                        }
                                                        (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m34) = stream_read_u32(gLevelStream);
                                                        temp_s0_6 = stream_read_u32(gLevelStream);
                                                        M2C_FIELD((temp_a1 + gModelEntries), s32 *, 4) = stream_get_saved_pos((void *) gLevelStream);
                                                        stream_seek_to(gLevelStream, temp_s0_6 - 4, 1);
                                                    } else {
                                                        if (temp_v0_8 != 0x46414345) {
                                                            goto block_84;
                                                        }
                                                        (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m30) = stream_read_u32(gLevelStream);
                                                        temp_s0_7 = stream_read_u32(gLevelStream);
                                                        M2C_FIELD((temp_a1 + gModelEntries), s32 *, 0xC) = stream_get_saved_pos((void *) gLevelStream);
                                                        stream_seek_to(gLevelStream, temp_s0_7 - 4, 1);
                                                    }
                                                } else {
                                                    (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m22) = stream_read_u32(gLevelStream);
                                                    stream_read_u32(gLevelStream);
                                                    temp_v0_9 = mem_block_alloc_zeroed((((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m22) * 0x1C, 2, 0);
                                                    (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->mC) = temp_v0_9;
                                                    stream_level_dboxes((void *) temp_v0_9, (s32) (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m22));
                                                }
                                            } else if (temp_v0_8 != 0x4E56524E) {
                                                if (temp_v0_8 <= 0x4E56524E) {
                                                    if (temp_v0_8 != 0x4E4F4445) {
                                                        goto block_84;
                                                    }
                                                    (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m1E) = stream_read_u32(gLevelStream);
                                                    stream_read_u32(gLevelStream);
                                                    temp_v0_10 = mem_block_alloc_zeroed((((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m1E) * 0x22, 2, 0);
                                                    (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m4) = temp_v0_10;
                                                    stream_level_bsp_nodes((void *) temp_v0_10, (s32) (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m1E));
                                                } else if (temp_v0_8 != 0x4E56524F) {
                                                    if (temp_v0_8 != 0x50565332) {
                                                        goto block_84;
                                                    }
                                                    stream_read_u32(gLevelStream);
                                                    stream_read_u32(gLevelStream);
                                                    sp34 = stream_level_record_masks(sp34);
                                                } else {
                                                    if (M2C_FIELD(((gLevelId * 0x34) + &gLevels), u8 *, 0x30) & 1) {
                                                        temp_s0_8 = stream_read_u32(gLevelStream);
                                                        stream_read_u32(gLevelStream);
                                                        var_a1 = temp_s0_8 - 4;
                                                        goto block_86;
                                                    }
                                                    goto block_82;
                                                }
                                            } else if (M2C_FIELD(((gLevelId * 0x34) + &gLevels), u8 *, 0x30) & 1) {
block_82:
                                                stream_read_u32(gLevelStream);
                                                stream_read_u32(gLevelStream);
                                                stream_lighting_and_fade_data(temp_s6_3);
                                            } else {
                                                temp_s0_9 = stream_read_u32(gLevelStream);
                                                stream_read_u32(gLevelStream);
                                                var_a1 = temp_s0_9 - 4;
                                                goto block_86;
                                            }
                                        } else {
                                            (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m20) = stream_read_u32(gLevelStream);
                                            stream_read_u32(gLevelStream);
                                            temp_v0_11 = mem_block_alloc_zeroed((((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m20) * 0x28, 2, 0);
                                            (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m8) = temp_v0_11;
                                            stream_level_records((void *) temp_v0_11, (s32) (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m20));
                                        }
                                    } else if (temp_v0_8 != 0x55564E56) {
                                        if (temp_v0_8 <= 0x55564E56) {
                                            if (temp_v0_8 != 0x534C4954) {
                                                if (temp_v0_8 <= 0x534C4954) {
                                                    if (temp_v0_8 != 0x534C494E) {
                                                        goto block_84;
                                                    }
                                                    if (M2C_FIELD(((gLevelId * 0x34) + &gLevels), u8 *, 0x30) & 1) {
                                                        goto block_80;
                                                    }
                                                    goto block_84;
                                                }
                                                if (temp_v0_8 != 0x55564E4E) {
                                                    goto block_84;
                                                }
                                                (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m36) = stream_read_u32(gLevelStream);
                                                temp_s0_10 = stream_read_u32(gLevelStream);
                                                temp_v0_12 = stream_get_saved_pos((void *) gLevelStream);
                                                temp_a3 = temp_a1 + gModelEntries;
                                                (((Rec_func_802CF620_temp_a3 *) temp_a3)->m1D) = 1;
                                                (((Rec_func_802CF620_temp_a3 *) temp_a3)->m0) = temp_v0_12;
                                                stream_seek_to(gLevelStream, temp_s0_10 - 4, 1, temp_a3);
                                            } else {
                                                if (M2C_FIELD(((gLevelId * 0x34) + &gLevels), u8 *, 0x30) & 1) {
                                                    stream_read_s16(gLevelStream);
                                                    stream_read_s16(gLevelStream);
                                                    goto block_85;
                                                }
block_80:
                                                M2C_FIELD((temp_a1 + gModelEntries), s32 *, 0x10) = stream_get_saved_pos((void *) gLevelStream);
                                                stream_read_s16(gLevelStream);
                                                stream_read_s16(gLevelStream);
                                                temp_a1_2 = stream_read_u32(gLevelStream) - 4;
                                                (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m10) = 0;
                                                (((Rec_func_802CF620_gCurrentLevel *) gCurrentLevel)->m1C) = 0;
                                                stream_seek_to(gLevelStream, temp_a1_2, 1);
                                            }
                                        } else if (temp_v0_8 != 0x56455254) {
                                            if (temp_v0_8 <= 0x56455254) {
                                                if (temp_v0_8 != 0x55565F43) {
                                                    goto block_84;
                                                }
                                                (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m38) = stream_read_u32(gLevelStream);
                                                temp_s0_11 = stream_read_u32(gLevelStream);
                                                M2C_FIELD((temp_a1 + gModelEntries), s32 *, 0x14) = stream_get_saved_pos((void *) gLevelStream);
                                                stream_seek_to(gLevelStream, temp_s0_11 - 4, 1);
                                            } else {
                                                if (temp_v0_8 != 0x564E5F43) {
                                                    if (temp_v0_8 != 0x564E5F4E) {
                                                        goto block_84;
                                                    }
                                                    if (M2C_FIELD(((gLevelId * 0x34) + &gLevels), u8 *, 0x30) & 1) {
                                                        goto block_68;
                                                    }
                                                    goto block_84;
                                                }
                                                if (M2C_FIELD(((gLevelId * 0x34) + &gLevels), u8 *, 0x30) & 1) {
block_84:
                                                    stream_read_u32(gLevelStream);
block_85:
                                                    var_a1 = stream_read_u32(gLevelStream) - 4;
block_86:
                                                    stream_seek_to(gLevelStream, var_a1, 1);
                                                } else {
block_68:
                                                    (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m3A) = stream_read_u32(gLevelStream);
                                                    temp_s0_12 = stream_read_u32(gLevelStream);
                                                    M2C_FIELD((temp_a1 + gModelEntries), s32 *, 0x18) = stream_get_saved_pos((void *) gLevelStream);
                                                    stream_seek_to(gLevelStream, temp_s0_12 - 4, 1);
                                                }
                                            }
                                        } else {
                                            (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m32) = stream_read_u32(gLevelStream);
                                            temp_s0_13 = stream_read_u32(gLevelStream);
                                            M2C_FIELD((temp_a1 + gModelEntries), s32 *, 8) = stream_get_saved_pos((void *) gLevelStream);
                                            stream_seek_to(gLevelStream, temp_s0_13 - 4, 1);
                                        }
                                    } else {
                                        (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m36) = stream_read_u32(gLevelStream);
                                        temp_s0_14 = stream_read_u32(gLevelStream);
                                        temp_v0_13 = stream_get_saved_pos((void *) gLevelStream);
                                        temp_v1 = temp_a1 + gModelEntries;
                                        (((Rec_func_802CF620_temp_v1 *) temp_v1)->m1D) = 0;
                                        (((Rec_func_802CF620_temp_v1 *) temp_v1)->m0) = temp_v0_13;
                                        stream_seek_to(gLevelStream, temp_s0_14 - 4, 1);
                                    }
                                } else {
                                    stream_read_u32(gLevelStream);
                                    stream_read_u32(gLevelStream);
                                    sp38 = stream_read_packed_bytes((u8 *) sp38);
                                }
                                goto loop_27;
                            }
                            allocate_level_entry_masks();
                            allocate_level_mask_buffer();
                            (((Rec_func_802CF620_gActiveModel *) gActiveModel)->m12) = 0;
                        }
                    } else {
                        temp_s0_15 = stream_read_u32(gLevelStream);
                        stream_read_u32(gLevelStream);
                        load_light_color_table(gLevelStream, (u32) temp_s0_15);
                    }
                } else if (temp_v0_5 != 0x53545854) {
                    if (temp_v0_5 <= 0x53545854) {
                        if (temp_v0_5 != 0x534E4453) {

                        } else {
                            gSoundPointsOffset = stream_get_saved_pos((void *) gLevelStream);
                        }
                        goto block_96;
                    }
                    if (temp_v0_5 != 0x564E5F4E) {
                        goto block_95;
                    }
                    if (M2C_FIELD(((gLevelId * 0x34) + &gLevels), u8 *, 0x30) & 1) {
                        stream_read_u32(gLevelStream);
                        stream_read_u32(gLevelStream);
                        stream_fill_color24_records(gShadeTable, D_8005E9DC);
                    } else {
block_95:
block_96:
                        stream_read_u32(gLevelStream);
                        stream_seek_to(gLevelStream, stream_read_u32(gLevelStream) - 4, 1);
                    }
                } else {
                    stream_read_u32(gLevelStream);
                    stream_read_u32(gLevelStream);
                    load_texture_animation_modes(gLevelStream);
                }
            } else {
                stream_read_u32(gLevelStream);
                stream_read_u32(gLevelStream);
                read_stream_bytes((s32) &gContactCategoryTable, 0x100, 1, gLevelStream);
            }
            goto loop_11;
        }
    }
    gHighestModelEntryIndex = sp3C - 1;
    gSoundGroupIndex = -1;
    refresh_active_object_from_object_list();
}
