#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
s32 func_80113AD0();
s32 func_8023A0DC(s32, s32, f32, s32, s32);
s32 func_8023B714();
s32 func_8027003C();
s32 func_8027006C();
s32 func_80272830();
s32 func_80284A00();
extern void *D_8006A4FC;
extern void *D_8007AFF8;

typedef struct { unsigned char pad_0[56]; unsigned char field_38; unsigned char pad_39[11]; int field_44; unsigned char pad_48[84]; short field_9C; short field_9E; unsigned char pad_A0[2]; short field_A2; unsigned char pad_A4[4]; short field_A8; unsigned char pad_AA[6]; float field_B0; float field_B4; float field_B8; float field_BC; float field_C0; float field_C4; } __repair_record_D_8007AFF8;
void func_802847D0(void) {
    char sp18[0x30];
    char sp48[0x10];
    
    s32 temp_hi;
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v1;
    u32 var_s0;
    void *temp_s3;
    void *temp_s4;
    s64 temp;

    func_8027003C();
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 |= 4;
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_B0 = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_B4 = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x28);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_9C = 0x1F4;
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_B8 = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_BC = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_C0 = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x28);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_9E = 0x320;
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_C4 = (f32) M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    M2C_FIELD(D_8006A4FC, s32 *, 0x18) = 0;
    temp_v0 = func_80113AD0(D_8006A4FC);
    temp = (((s64) temp_v0) * ((s64) (s32) 0xB60B60B7)) >> 32;
    temp_hi = (s32) temp;
    temp_a3 = temp_v0 >> 0x1F;
    M2C_FIELD(D_8006A4FC, s32 *, 0x20) = 0;
    temp_v1 = ((s32) (temp_hi + temp_v0) >> 8) - temp_a3;
    M2C_FIELD(D_8006A4FC, f32 *, 0x1C) = (f32) (temp_v0 - (temp_v1 * 0x168));
    func_8023B714(D_8006A4FC + 0x18, sp18, D_8006A4FC + 0x24, temp_v1 * 3);
    func_8023A0DC(0, 0, (f32) (func_80113AD0() % (s16) ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_9C), sp48, sp18);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_A2 = 1;
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_A8 = 1;
    M2C_FIELD(D_8006A4FC, f32 *, 0x1C) = (f32) (func_80113AD0() % 360);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 &= ~2;
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_A2 = (s16) ((func_80113AD0(D_8007AFF8) & 0x1F) + 0x1F);
    func_80284A00();
    temp_s4 = D_8007AFF8;
    /*__repair_loop_weight*/do {do {do { var_s0 = 0; } while (0);} while (0);} while (0);
    if (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_38 != 0) {
        temp_s3 = D_8006A4FC;
        
        do {
            func_80272830(D_8006A4FC + 0x24, D_8006A4FC + 0x18, 0x1C, 0, 0, 0);
            var_s0 += 1;
        } while ((u8) ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_38 >= var_s0);
        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_38 = 1U;
        D_8006A4FC = temp_s3;
        D_8007AFF8 = temp_s4;
    }
    func_8027006C();
}
