typedef struct { char pad[0x24]; f32 x, y, z; } S;
extern S gCamera;
extern s32 gUnderwater;
extern s32 D_8007BE5C;
void transform_vec3(void *, void *, void *);
void set_camera_target_vectors(void *, void *);
void maybe_add_camera_shake_at_object(void);

void maybe_set_camera_target_from_object(void *arg0) {
    f32 v[3];
    f32 w[3];
    char *s0 = *(char **)((char *)arg0 + 8);
    void *s1 = *(void **)(s0 + 0x6C);
    if (gUnderwater != 0) {
        maybe_add_camera_shake_at_object();
    }
    if (D_8007BE5C != 0) {
        v[0] = gCamera.x - *(f32 *)(s0 + 0x24);
        v[1] = gCamera.y - *(f32 *)(s0 + 0x28);
        v[2] = gCamera.z - *(f32 *)(s0 + 0x2C);
        transform_vec3(v, w, s0 + 0x34);
        if (!(w[0] > *(f32 *)0x202C78) || !(w[2] < 0.0f)) return;
    }
    set_camera_target_vectors((char *)s1 + 4, s0 + 0x24);
}

