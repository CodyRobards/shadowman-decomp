typedef struct { f32 x, y, z; } Vec3_3898;
typedef struct { u8 pad0[0x3E]; s16 count; } S_80075518;
typedef struct { u8 pad0[0x18]; Vec3_3898 vel; } P_3898;
typedef struct { u8 pad0[0x72]; u8 unk72; s8 unk73; } A_3898;
u32 randomNext(void);
void start_screen_fade(s32, s32, s32, s32, s32);
s32 screen_fade_active(void);
f32 randomOffset(f32);
f32 randomScaled(f32);
void transform_motion_point();
P_3898 *spawn_swirl_particle();
void func_802A5110();
extern char gParticleVelBase[];
extern S_80075518 gCameraMotion;
extern char gCameraPos[];

void func_802A3898(A_3898 *arg0) {
    Vec3_3898 vel;
    Vec3_3898 pos;
    u32 i;
    P_3898 *p;

    if (arg0->unk73 == 0 && !(screen_fade_active() & 0xFF)) {
        start_screen_fade(1, 0xA, 0xFF, 0xFF, 0xFF);
        arg0->unk73 = 1;
    }
    if (arg0->unk72 != 0) {
        if ((s32)randomNext() % 10 >= 2) {
            f32 r = *(f32 *)0x2160E4;
            vel.x = randomOffset(r);
            vel.y = randomScaled(*(f32 *)0x2160E8);
            vel.z = randomOffset(r);
            p = spawn_swirl_particle(gCameraPos, arg0->unk72);
            if (p != NULL) {
                p->vel = vel;
            }
        }
        i = 0;
        if (gCameraMotion.count != 0) {
            f32 a = *(f32 *)0x2160EC;
            f32 b = *(f32 *)0x2160F0;
            do {
                if ((s32)randomNext() % 10 >= 6) {
                    transform_motion_point(&gCameraMotion, i, gParticleVelBase, &pos);
                    pos.x += randomOffset(a);
                    pos.y += randomOffset(a);
                    pos.z += randomOffset(a);
                    vel.x = randomOffset(b);
                    vel.z = randomOffset(b);
                    vel.y = randomScaled(*(f32 *)0x2160F4);
                    func_802A5110(&pos, &vel);
                }
                i++;
            } while (i < gCameraMotion.count);
        }
    }
}

