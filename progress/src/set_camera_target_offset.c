typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[3][3]; } M3;
/* Entity: position at +0x24, 3x3 matrix at +0x34, parameter pointer at +0x6C. */
typedef struct { u8 pad0[0x24]; V3 pos; f32 padf; M3 mat; u8 pad1[0x6C-0x58]; s32 *p6c; } E;
/* Owner node: entity pointer at +8. */
typedef struct { u8 pad0[8]; E *e; } O;
/* Parameter block: type at +0, val at +4, neg flag at +8. */
typedef struct { s32 type; f32 val; u8 neg; } P;
extern s32 D_8007BE5C;
void set_camera_target_vectors(V3 *, V3 *);

/* Sets the camera target from the entity's type-2 parameter: the offset
 * (0, neg ? val : -val, 0) is rotated by the entity matrix into a local
 * that the target stores but never reads (kept to match), and when the
 * camera mode word D_8007BE5C is 0 the offset and entity position are
 * published via set_camera_target_vectors. */
void set_camera_target_offset(O *owner) {
    V3 offset;
    V3 rotatedOffset;
    E *entity = owner->e;
    P *param = (P *)entity->p6c;
    if (param->type == 2) {
        f32 signedVal;
        offset.x = 0;
        signedVal = param->val;
        if (param->neg == 0) signedVal = -signedVal;
        offset.y = signedVal;
        offset.z = 0;
        {
            f32 *offsetF = (f32 *)&offset;
            f32 *matF = (f32 *)&entity->mat;
            rotatedOffset.x = offsetF[1] * matF[1] + offsetF[2] * matF[2];
            rotatedOffset.y = offsetF[1] * matF[4] + offsetF[2] * matF[5];
            rotatedOffset.z = offsetF[1] * matF[7] + offsetF[2] * matF[8];
        }
        if (D_8007BE5C == 0) set_camera_target_vectors(&offset, &entity->pos);
    }
}
