typedef struct { f32 x; f32 y; f32 z; } Vec3;
extern struct { u8 pad[0x24]; Vec3 v; } gCamera;
extern char D_800355D0[];
extern char D_80035608[];
s32 randomNext(void);
void spawn_weapon_muzzle_effect(void *a, void *b);

void spawn_muzzle_effects_at_camera(void) {
    Vec3 v;
    f32 a;
    f32 b;
    f32 k1;
    f32 k2;
    s32 m;
    f32 temp;
    f32 y;

    m = 61;

    v = gCamera.v;
    a = (f32)((s32)randomNext() % m);
    b = (f32)((s32)randomNext() % m);
    k1 = *(f32 *)0x21527C;
    y = v.y;
    a -= k1;
    k2 = *(f32 *)0x215280;
    temp = b - k1;
    v.x += a;
    v.y = y + k2;
    v.z += temp;
    spawn_weapon_muzzle_effect(D_800355D0, &v);

    v = gCamera.v;
    a = (f32)((s32)randomNext() % m);
    b = (f32)((s32)randomNext() % m);
    a -= k1;
    v.x += a;
    v.y += k2;
    b -= k1;
    v.z += b;
    spawn_weapon_muzzle_effect(D_80035608, &v);
}


