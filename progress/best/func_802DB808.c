typedef struct {
    f32 x, y, z;
} WaveVec;
typedef struct {
    u8 pad[0x14];
    f32 speed;
} WaveState;
typedef struct {
    s16 position[3];
    s16 flag;
    s16 uv[2];
    u8 color[4];
} WaveVertex;
f32 func_80113BE0(f32);
WaveVertex *func_8021E37C(s32);
void func_80222C6C(WaveVertex *, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, u8 *);
void func_80222D10(WaveVertex *, s32, s32, u8 *, WaveVec *);
void func_802397D0(f32 *);
void func_8023981C(f32 *);
void func_80239864(f32 *, f32 *);
u8 *func_80296738(s32);
extern s32 D_2D7D7C;
extern u8 *D_8002C1B0;
extern f32 D_8002D330[];
extern f32 *D_8005EA2C;
extern WaveState D_8007DB78;
extern f32 data_8007E080[];
extern f32 D_8007E080[];
extern f32 D_8007E280[];
extern f32 D_8007E480[];
#define WAVE_FLOAT(addr) (*(f32 *)(addr))

void func_802DB808(u8 alpha) {
    u8 dead_count_0 = 0;
    u8 dead_count_1 = 0;
    u8 dead_count_2 = 0;
    u8 dead_count_3 = 0;
    u8 dead_count_4 = 0;
  s32 currentShade_b1;
    WaveVec nearTop;
    WaveVec nearBottom;
    WaveVec farTop;
    WaveVec farBottom;
    WaveVec near;
    WaveVec far;
    WaveVec origin;
    s32 row;
    s32 rowOffset;
s32 __repair_phase_i;
    s32 gridNext;
    s32 j;

    s32 offset;
    s32 previous;
    
    s32 points;
    u8 shade;
    u8 shadeStep;
    f32 span;
    f32 textureStep;
    f32 thickness;
    f32 blend;
    f32 width;
    f32 texA;
    f32 texA_1;
f32 __repair_phase_texA;
f32 __repair_texA_1;
    f32 texB;
f32 __repair_phase_texB;
    f32 textureV;
f32 __repair_phase_textureV;
    f32 farX;
    f32 startX;
    f32 endY;
f32 __repair_phase_endY;
    f32 value;
    f32 acceleration;
    f32 *height;
    f32 *phase;
    WaveVertex *vertices;
    WaveVertex *vertex;
    f32 *temp;
    points = 32;

    D_8002C1B0 = func_80296738(0x4A);
    row = 3;
    rowOffset = 0x180;
    textureStep = WAVE_FLOAT(0x2D7D80);
    span = WAVE_FLOAT(0x2D7D84);
    thickness = WAVE_FLOAT(0x2D7D88);
    func_802397D0(D_8005EA2C + 15);
    func_80239864(D_8002D330, D_8005EA2C + 15);
    shade = shadeStep = alpha >> 2;
    origin.x = WAVE_FLOAT(0x2D7D8C);
    origin.y = WAVE_FLOAT(0x2D7D90);
    origin.z = WAVE_FLOAT(0x2D7D94);
    do {
        blend = WAVE_FLOAT(0x2D7D98);
        __repair_phase_i = 4;
        previous = -4;
        offset = rowOffset;
        /*__repair_loop_weight*/do {do {do { j = 0; } while (0);} while (0);} while (0);
        do {
            height = (f32 *)((u8 *)D_8007E080 + offset);
            temp = (f32 *)((u8 *)D_8007E280 + offset);
            phase = temp;
            *height = func_80113BE0(*phase * WAVE_FLOAT(0x2D7D9C)) * WAVE_FLOAT(0x2D7DA0);
            if (j > 0) {
                *height += *(f32 *)((u8 *)D_8007E080 + (previous + rowOffset)) * blend;
            } else {
                dead_count_0++;
            }
            if (j < 31) {
                *height += *(f32 *)((u8 *)D_8007E080 + (__repair_phase_i + rowOffset)) * blend;
            }
            acceleration = *(f32 *)((u8 *)D_8007E480 + offset) * D_8007DB78.speed;
            __repair_phase_i += 4;
            previous += 4;
            offset += 4;
            j++;
            *phase += acceleration;
        } while (j < 32);

        do { width = (span / (f32)D_2D7D7C) * WAVE_FLOAT(0x2D7DA4);
        acceleration = 0.0f;
        textureV = acceleration;
        vertices = func_8021E37C(4); } while (0);
        if (!vertices) {
            break;
        }
        startX = WAVE_FLOAT(0x2D7DA8);
        far.x = width + startX + WAVE_FLOAT(0x2D7DAC);
        texA_1 = WAVE_FLOAT(0x2D7DB0);
        near.y = acceleration;
        near.z = acceleration;
        near.x = startX;
        endY = *(f32 *)((u8 *)data_8007E080 + rowOffset);
        far.z = acceleration;
        nearTop.x = startX;
        nearTop.y = thickness;
        nearTop.z = acceleration;
        nearBottom.x = startX;
        nearBottom.y = -thickness;
        nearBottom.z = acceleration;
        farTop.x = far.x;
        farTop.z = acceleration;
        farBottom.x = far.x;
        farBottom.z = acceleration;
        far.y = endY;
        farTop.y = endY + thickness;
        farBottom.y = endY - thickness;

        func_80222C6C(vertices, nearTop.x, nearTop.y, nearTop.z, 0, acceleration, texA_1, shade, shade, shade, shade, D_8002C1B0 + 0x40);
        texB = WAVE_FLOAT(0x2D7DB4);
        func_80222C6C(vertices + 1, nearBottom.x, nearBottom.y, nearBottom.z, 0, texB, texA_1, shade, shade, shade, shade, D_8002C1B0 + 0x40);
        __repair_texA_1 = WAVE_FLOAT(0x2D7DB8);
        func_80222C6C(vertices + 2, farBottom.x, farBottom.y, farBottom.z, 0, texB, __repair_texA_1, shade, shade, shade, shade, D_8002C1B0 + 0x40);
        j = 0;
        func_80222C6C(vertices + 3, farTop.x, farTop.y, farTop.z, 0, acceleration, __repair_texA_1, shade, shade, shade, shade, D_8002C1B0 + 0x40);
        func_80222D10(vertices, 4, 4, D_8002C1B0 + 0x40, &origin);

        farX = far.x;
        vertices = func_8021E37C((points - 2) * 4);
        if (!vertices) {
            break;
        }
        texA = texB;
        __repair_phase_i = 1;
        if (__repair_phase_i < points - 2) {
            f32 endY_a1;
            f32 endX_a1;
            vertex = vertices;
            loop_1: {
                endY_a1 = *(f32 *)((u8 *)D_8007E080 + (__repair_phase_i * 4 + rowOffset));
                if (__repair_phase_i == 1) {
                    near.x = farX;
                    near.z = 0.0f;
                    near.y = far.y;
                }
                endX_a1 = near.x + width;
                far.y = endY_a1;
                far.z = 0.0f;
                far.x = endX_a1;
                if (__repair_phase_i == points - 1) {
                    far.y = 0.0f;
                }
                do { nearTop.x = near.x; nearBottom.x = near.x; farTop.x = endX_a1;
                farTop.z = acceleration;
                farBottom.x = endX_a1;
                farBottom.z = acceleration;
                nearTop.z = near.z;
                nearBottom.z = near.z;
                nearTop.y = near.y + thickness;
                nearBottom.y = near.y - thickness;
                farTop.y = far.y + thickness;
                farBottom.y = far.y - thickness; } while (0);
                if (__repair_phase_i != 0) {
                    near = far;
                } else {
                    near.x = endX_a1;
                }

                func_80222C6C(vertex++, nearTop.x, nearTop.y, nearTop.z, 0, 0.0f, textureV, shade, shade, shade, shade, D_8002C1B0 + 0x30);
                ++j;
                ++j;
                func_80222C6C(vertex++, nearBottom.x, nearBottom.y, nearBottom.z, 0, texA, textureV + textureStep, shade, shade, shade, shade, D_8002C1B0 + 0x30);
                textureV += textureStep;
                ++j;
                func_80222C6C(vertex++, farBottom.x, farBottom.y, farBottom.z, 0, texA, textureV, shade, shade, shade, shade, D_8002C1B0 + 0x30);
                ++j;
                func_80222C6C(vertex++, farTop.x, farTop.y, farTop.z, 0, 0.0f, textureV, shade, shade, shade, shade, D_8002C1B0 + 0x30);
                ++__repair_phase_i;
            } if (__repair_phase_i < points - 2) { goto loop_1; }
        }
        func_80222D10(vertices, j, 4, D_8002C1B0 + 0x30, &origin);

        vertices = func_8021E37C(4);
        if (!vertices) {
            break;
        }
        __repair_phase_endY = far.y;
        near.z = 0.0f;
        farBottom.y = -thickness;
        __repair_phase_texB = WAVE_FLOAT(0x2D7DC0);
        textureV = WAVE_FLOAT(0x2D7DC4);
        far.y = 0.0f;
        far.z = 0.0f;
        near.x = far.x;
        farTop.y = thickness;
        nearTop.x = far.x;
        nearBottom.x = far.x;
        near.y = __repair_phase_endY;
        __repair_phase_texA = near.z;
        nearTop.z = __repair_phase_texA;
        nearBottom.z = __repair_phase_texA;
        farTop.z = __repair_phase_texA;
        farBottom.z = __repair_phase_texA;
        width = far.x + width + WAVE_FLOAT(0x2D7DBC);
        nearTop.y = __repair_phase_endY + thickness;
        nearBottom.y = __repair_phase_endY - thickness;
        far.x = width;
        farTop.x = width;
        farBottom.x = width;
        func_80222C6C(vertices, nearTop.x, nearTop.y, nearTop.z, 0, __repair_phase_texB, textureV, shade, shade, shade, shade, D_8002C1B0 + 0x40);
        func_80222C6C(vertices + 1, nearBottom.x, nearBottom.y, nearBottom.z, 0, __repair_phase_texA, textureV, shade, shade, shade, shade, D_8002C1B0 + 0x40);
        __repair_phase_textureV = WAVE_FLOAT(0x2D7DC8);
        row--;
        func_80222C6C(vertices + 2, farBottom.x, farBottom.y, farBottom.z, 0, __repair_phase_texA, __repair_phase_textureV, shade, shade, shade, shade, D_8002C1B0 + 0x40);
        {
            u8 currentShade;
            currentShade_b1 = shade;
            shade += shadeStep;
            func_80222C6C(vertices + 3, farTop.x, farTop.y, farTop.z, 0, __repair_phase_texB, __repair_phase_textureV, currentShade_b1, currentShade_b1, currentShade_b1, currentShade_b1, D_8002C1B0 + 0x40);
        }
        func_80222D10(vertices, 4, 4, D_8002C1B0 + 0x40, &origin);
        /*__repair_update_run*/do { rowOffset -= 0x80; } while (0);
        dead_count_1++;
        dead_count_2++;
        dead_count_3++;
        dead_count_4++;
    } while (row >= 0);
    func_8023981C(D_8005EA2C + 15);
}
