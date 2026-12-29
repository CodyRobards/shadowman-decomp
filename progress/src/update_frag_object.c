typedef struct { s16 x, y, z; } FragVertex;
typedef struct { u16 vertex; u8 pad[4]; } FragIndex;
typedef struct { u8 count; u8 pad0[5]; u16 index; u8 pad1[10]; } FragFace;
typedef struct { u8 pad0[0x14]; FragFace *faces; FragVertex *vertices; u8 pad1[4]; FragIndex *indices; u8 pad2[0xC]; u16 count; } FragMesh;
typedef struct { u8 pad[0x64]; FragMesh *mesh; } FragModel;
typedef struct { u8 pad[8]; FragModel *model; } FragObject;
typedef struct { f32 x, y, z; } FragVec;
typedef struct { f32 m[3][3]; u8 pad[12]; } FragRotation;
extern s32 gFrameTicks;
extern s32 gFragLifeTicks, gUpdateFlags;
extern f32 gFrameDelta;
extern FragVec gFragVelocity[];
extern FragRotation gFragRotation[];
void update_actor(void *);
void retire_actor(void *);

/**
 * Per-frame update for a fragment object: each mesh face's vertices are displaced
 * by the face's velocity over the frame, the face is then rotated about its
 * centroid by its per-face matrix, and the velocity decays once per tick (drag on
 * X/Z, gravity on Y). It also runs the actor's normal update and counts the
 * object's lifetime down by the frame's ticks, retiring it when that runs out.
 */
void update_frag_object(FragObject *obj) {
    FragVec center, rotated, offset;
    FragModel *model;
    FragFace *face;
    FragVertex *verts;
    FragIndex *faceIndex;
    FragRotation *rotation;
    s32 i, j, k, n;

    if (gUpdateFlags & 2) {
        model = obj->model;
        face = model->mesh->faces;
        verts = model->mesh->vertices;
        for (i = 0; i < model->mesh->count; i++, face++) {
            faceIndex = &model->mesh->indices[face->index];
            for (j = 0; j < face->count; j++) {
                if (i < 128) {
                    verts[faceIndex[j].vertex].x += gFragVelocity[i].x * gFrameDelta;
                    verts[faceIndex[j].vertex].y += gFragVelocity[i].y * gFrameDelta;
                    verts[faceIndex[j].vertex].z += gFragVelocity[i].z * gFrameDelta;
                }
            }
            if (i < 128) {
                center.x = center.y = center.z = 0.0f;
                for (j = 0; j < face->count; j++) {
                    center.x += verts[faceIndex[j].vertex].x;
                    center.y += verts[faceIndex[j].vertex].y;
                    center.z += verts[faceIndex[j].vertex].z;
                }
                if (face->count) {
                    center.x /= face->count;
                    center.y /= face->count;
                    center.z /= face->count;
                }
                for (j = 0; j < face->count; j++) {
                    rotation = &gFragRotation[i];
                    offset.x = verts[faceIndex[j].vertex].x - center.x;
                    offset.y = verts[faceIndex[j].vertex].y - center.y;
                    offset.z = verts[faceIndex[j].vertex].z - center.z;
                    rotated.x = offset.x * rotation->m[0][0] + offset.y * rotation->m[0][1] + offset.z * rotation->m[0][2];
                    rotated.y = offset.x * rotation->m[1][0] + offset.y * rotation->m[1][1] + offset.z * rotation->m[1][2];
                    rotated.z = offset.x * rotation->m[2][0] + offset.y * rotation->m[2][1] + offset.z * rotation->m[2][2];
                    verts[faceIndex[j].vertex].x = rotated.x + center.x;
                    verts[faceIndex[j].vertex].y = rotated.y + center.y;
                    verts[faceIndex[j].vertex].z = rotated.z + center.z;
                }
                for (k = 0; k < gFrameTicks; k++) {
                    gFragVelocity[i].x *= 0.95f;
                    gFragVelocity[i].z *= 0.95f;
                    gFragVelocity[i].y -= 0.5f;
                }
            }
        }
        update_actor(obj);
        gFragLifeTicks -= gFrameTicks;
        if (gFragLifeTicks <= 0) {
            gFragLifeTicks = 0;
            retire_actor(obj);
        }
    }
}
