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
s32 random_next();
s32 transform_vector(f32,f32,f32,s32*,void*);
s32 transform_motion_point();
f32 clamp_f32_symmetric(f32);
s32 spawn_effect_at();
extern char D_2178AC[]; extern void *gBody; extern char gCamera[]; extern s32 D_8007AF84; extern void *gActor;
/**
 * Spawns the camera-aim effect at motion point 1 transformed to world
 * space, with its direction from the body toward the camera plus random
 * jitter (x/z opposite, y clamped). The forward vector transformed into
 * transformedDir is computed but not used in the spawn direction.
 */
void spawn_effect_from_motion_point_1_toward_camera(void) {
 char effectPos[0x10]; s32 transformedDir[3]; f32 effectDir[3];
 f32 dirComponent,dirY,randomPlusOneX,jitterX,jitterCenter;
 s32 randomY; s16 randomModulus; f32 *cameraPosition;
  f32 jitterY;
 transformedDir[0]=0; transformedDir[1]=0; transformedDir[2]=0;
 transform_motion_point(D_8007AF84,1,transformedDir,effectPos);
 dirComponent=*(f32*)0x21485C;
 transform_vector(dirComponent,dirComponent,6.0f,transformedDir,gBody+0x34);
 randomModulus=60;
 randomPlusOneX=(f32)((s32)(random_next()%randomModulus)+1);
 randomY=(s32)(random_next()%randomModulus);
 jitterCenter=*(f32*)0x214860;
 jitterX=randomPlusOneX-jitterCenter;
 cameraPosition=(f32*)&gCamera;
 effectDir[0]=(cameraPosition[9]-(*(f32*)((s8 *)gBody + 0x24)))+jitterX;
 jitterY = (f32)(randomY+1)-jitterCenter;
 dirY=((cameraPosition[10]-(*(f32*)((s8 *)gBody + 0x28)))-*(f32*)0x214864)+jitterY;
 effectDir[1]=dirY;
 effectDir[2]=(cameraPosition[11]-(*(f32*)((s8 *)gBody + 0x2C)))-jitterX;
 effectDir[1]=clamp_f32_symmetric(dirY);
 spawn_effect_at(effectPos,effectDir,D_2178AC,0,1,(s32)(*(u8*)((s8 *)gActor + 0x40)));
}
