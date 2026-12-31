typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x14]; f32 unk14; u8 pad18[0x80]; } State;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } VtxB808;
typedef struct { u8 pad0[0x10]; } TexB808;
typedef struct { u8 pad0[0x3C]; f32 mtx[9]; } CamB808;

f32 math_sin(f32);
VtxB808 *alloc_vertices(s32);
void fill_vertex_record(VtxB808 *, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, TexB808 *);
void emit_textured_strip(VtxB808 *, s32, s32, TexB808 *, Vec3 *);
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
void copy_matrix_3x4(f32 *, f32 *);
TexB808 *acquire_object(s32);
extern TexB808 *gLoadedObject;
extern f32 D_8002D330[];
extern CamB808 *gView;
extern State gEffectState;
extern f32 gMenuWaveHeights[4][32];
extern f32 gMenuWavePhases[4][32];
extern f32 gMenuWaveSpeeds[4][32];

/**
 * Draws the animated wave overlay behind the menu screen: for each of the four rows it advances the
 * wave heights (sine of each point's phase, smoothed with its neighbours) and phases, then emits three
 * textured strips (left edge cap, wave body, right edge cap) whose brightness steps per row from the
 * given alpha. Stops early if a vertex allocation fails, and restores the view matrix afterwards.
 */
void draw_menu_wave_overlay(u8 alpha)
{
    Vec3 leftTop;
    Vec3 leftBottom;
    Vec3 rightTop;
    Vec3 rightBottom;
    Vec3 wavePoint;
    Vec3 nextWavePoint;
    Vec3 origin;
    s32 row;
    s32 i;
    s32 vertexCount;
    s32 pointCount = 32;
    u8 rowShade;
    u8 shadeStepPerRow;
    f32 lastX;
    f32 segmentWidth;
    f32 texV;
    f32 nextTexV;
    VtxB808 *stripVerts;
    f32 texVStep = 0.125f;
    f32 totalWidth = 255.0f;
    f32 halfHeight = 24.0f;

    gLoadedObject = acquire_object(0x4A);
    push_view_matrix(gView->mtx);
    copy_matrix_3x4(D_8002D330, gView->mtx);
    rowShade = shadeStepPerRow = alpha >> 2;
    origin.x = -177.5f;
    origin.y = 240.0f;
    origin.z = 500.0f;
    for (row = 3; row >= 0; row--, rowShade += shadeStepPerRow) {
        for (i = 0; i < 32; i++) {
            f32 old = gMenuWaveHeights[row][i];

            gMenuWaveHeights[row][i] = math_sin(gMenuWavePhases[row][i] * 0.017453294f) * 4.0f;
            if (i > 0) {
                gMenuWaveHeights[row][i] += gMenuWaveHeights[row][i - 1] * 0.45f;
            }
            if (i < 31) {
                gMenuWaveHeights[row][i] += gMenuWaveHeights[row][i + 1] * 0.45f;
            }
            gMenuWavePhases[row][i] += gMenuWaveSpeeds[row][i] * gEffectState.unk14;
        }
        segmentWidth = totalWidth / pointCount * 1.45f;
        texV = 0.0f;
        stripVerts = alloc_vertices(4);
        if (stripVerts == NULL) {
            break;
        }
        wavePoint.x = -40.0f;
        wavePoint.y = 0.0f;
        wavePoint.z = 0.0f;
        nextWavePoint.x = wavePoint.x + segmentWidth + 40.0f;
        nextWavePoint.y = gMenuWaveHeights[row][0];
        nextWavePoint.z = 0.0f;
        leftTop.x = wavePoint.x;
        leftTop.y = halfHeight;
        leftTop.z = wavePoint.z;
        leftBottom.x = wavePoint.x;
        leftBottom.y = -halfHeight;
        leftBottom.z = wavePoint.z;
        rightTop.x = nextWavePoint.x;
        rightTop.y = nextWavePoint.y + halfHeight;
        rightTop.z = nextWavePoint.z;
        rightBottom.x = nextWavePoint.x;
        rightBottom.y = nextWavePoint.y - halfHeight;
        rightBottom.z = nextWavePoint.z;
        fill_vertex_record(&stripVerts[0], leftTop.x, leftTop.y, leftTop.z, 0, 0.0f, 0.9375f, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 4);
        fill_vertex_record(&stripVerts[1], leftBottom.x, leftBottom.y, leftBottom.z, 0, 1.0f, 0.9375f, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 4);
        fill_vertex_record(&stripVerts[2], rightBottom.x, rightBottom.y, rightBottom.z, 0, 1.0f, 0.1f, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 4);
        fill_vertex_record(&stripVerts[3], rightTop.x, rightTop.y, rightTop.z, 0, 0.0f, 0.1f, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 4);
        emit_textured_strip(stripVerts, 4, 4, gLoadedObject + 4, &origin);

        vertexCount = 0;
        lastX = nextWavePoint.x;
        stripVerts = alloc_vertices((pointCount - 2) * 4);
        if (stripVerts == NULL) {
            break;
        }
        for (i = 1; i < pointCount - 2; i++) {
            f32 y = gMenuWaveHeights[row][i];

            if (i == 1) {
                wavePoint.x = lastX;
                wavePoint.y = nextWavePoint.y;
                wavePoint.z = 0.0f;
            }
            nextWavePoint.x = wavePoint.x + segmentWidth;
            nextWavePoint.y = y;
            nextWavePoint.z = 0.0f;
            if (i == pointCount - 1) {
                nextWavePoint.y = 0.0f;
            }
            leftTop.x = wavePoint.x;
            leftTop.y = wavePoint.y + halfHeight;
            leftTop.z = wavePoint.z;
            leftBottom.x = wavePoint.x;
            leftBottom.y = wavePoint.y - halfHeight;
            leftBottom.z = wavePoint.z;
            rightTop.x = nextWavePoint.x;
            rightTop.y = nextWavePoint.y + halfHeight;
            rightTop.z = nextWavePoint.z;
            rightBottom.x = nextWavePoint.x;
            rightBottom.y = nextWavePoint.y - halfHeight;
            rightBottom.z = nextWavePoint.z;
            if (i != 0) {
                wavePoint = nextWavePoint;
            } else {
                wavePoint.x = nextWavePoint.x;
            }
            nextTexV = texV + texVStep;
            fill_vertex_record(&stripVerts[vertexCount++], leftTop.x, leftTop.y, leftTop.z, 0, 0.0f, texV, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 3);
            fill_vertex_record(&stripVerts[vertexCount++], leftBottom.x, leftBottom.y, leftBottom.z, 0, 1.0f, texV, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 3);
            texV = nextTexV;
            fill_vertex_record(&stripVerts[vertexCount++], rightBottom.x, rightBottom.y, rightBottom.z, 0, 1.0f, texV, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 3);
            fill_vertex_record(&stripVerts[vertexCount++], rightTop.x, rightTop.y, rightTop.z, 0, 0.0f, texV, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 3);
        }
        emit_textured_strip(stripVerts, vertexCount, 4, gLoadedObject + 3, &origin);

        stripVerts = alloc_vertices(4);
        if (stripVerts == NULL) {
            break;
        }
        wavePoint.x = nextWavePoint.x;
        wavePoint.y = nextWavePoint.y;
        wavePoint.z = 0.0f;
        nextWavePoint.x = wavePoint.x + segmentWidth + 40.0f;
        nextWavePoint.y = 0.0f;
        nextWavePoint.z = 0.0f;
        leftTop.x = wavePoint.x;
        leftTop.y = wavePoint.y + halfHeight;
        leftTop.z = wavePoint.z;
        leftBottom.x = wavePoint.x;
        leftBottom.y = wavePoint.y - halfHeight;
        leftBottom.z = wavePoint.z;
        rightTop.x = nextWavePoint.x;
        rightTop.y = halfHeight;
        rightTop.z = nextWavePoint.z;
        rightBottom.x = nextWavePoint.x;
        rightBottom.y = -halfHeight;
        rightBottom.z = nextWavePoint.z;
        fill_vertex_record(&stripVerts[0], leftTop.x, leftTop.y, leftTop.z, 0, 1.0f, 0.09375f, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 4);
        fill_vertex_record(&stripVerts[1], leftBottom.x, leftBottom.y, leftBottom.z, 0, 0.0f, 0.09375f, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 4);
        fill_vertex_record(&stripVerts[2], rightBottom.x, rightBottom.y, rightBottom.z, 0, 0.0f, 0.9f, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 4);
        fill_vertex_record(&stripVerts[3], rightTop.x, rightTop.y, rightTop.z, 0, 1.0f, 0.9f, rowShade, rowShade, rowShade, rowShade, gLoadedObject + 4);
        emit_textured_strip(stripVerts, 4, 4, gLoadedObject + 4, &origin);
    }
    pop_view_matrix(gView->mtx);
}
