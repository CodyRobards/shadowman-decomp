#include "common_local_source_30064772119.h"

typedef struct { s16 x, y, z; } FragVertex;
typedef struct { u16 vertex; u8 pad[4]; } FragIndex;
typedef struct { u8 count; u8 pad0[5]; u16 index; u8 pad1[10]; } FragFace;
typedef struct { u8 pad0[0x14]; FragFace *faces; FragVertex *vertices; u8 pad1[4]; FragIndex *indices; u8 pad2[0xC]; u16 count; } FragMesh;
typedef struct { u8 pad[0x64]; FragMesh *mesh; } FragModel;
typedef struct { u8 pad[8]; FragModel *model; } FragObject;
typedef struct { f32 x, y, z; } FragVec;
typedef struct { f32 m[3][3]; u8 pad[12]; } FragRotation;
extern s32 D_80052774; extern s32 D_8002DC48, D_80052770[], D_80074BF4;
extern f32 D_80074BC0;
extern FragVec D_80072D18[];
extern FragRotation D_80073390[];
void func_8025B6C0(void *);
void func_8025BF10(void *);

void func_80247A20(FragObject *obj) {
    FragVec center, rotated, offset;
    FragModel *model;
    FragFace *face;
    FragVertex *verts;
    FragIndex *index;
    FragRotation *rot;
    s32 i, j, k, n;

    if (D_80074BF4 & 2) {
        model = obj->model;
        face = model->mesh->faces;
        verts = model->mesh->vertices;
        for (i = 0; i < model->mesh->count; i++, face++) {
            index = &model->mesh->indices[face->index];
            for (j = 0; j < face->count; j++) {
                if (i < 128) {
                    verts[index[j].vertex].x += D_80072D18[i].x * D_80074BC0;
                    verts[index[j].vertex].y += D_80072D18[i].y * D_80074BC0;
                    verts[index[j].vertex].z += D_80072D18[i].z * D_80074BC0;
                }
            }
            if (i < 128) {
                center.x = center.y = center.z = 0.0f;
                for (j = 0; j < face->count; j++) {
                    center.x += verts[index[j].vertex].x;
                    center.y += verts[index[j].vertex].y;
                    center.z += verts[index[j].vertex].z;
                }
                if (face->count) {
                    center.x /= face->count;
                    center.y /= face->count;
                    center.z /= face->count;
                }
                for (j = 0; j < face->count; j++) {
                    rot = &D_80073390[i];
                    offset.x = verts[index[j].vertex].x - center.x;
                    offset.y = verts[index[j].vertex].y - center.y;
                    offset.z = verts[index[j].vertex].z - center.z;
                    rotated.x = offset.x * rot->m[0][0] + offset.y * rot->m[0][1] + offset.z * rot->m[0][2];
                    rotated.y = offset.x * rot->m[1][0] + offset.y * rot->m[1][1] + offset.z * rot->m[1][2];
                    rotated.z = offset.x * rot->m[2][0] + offset.y * rot->m[2][1] + offset.z * rot->m[2][2];
                    verts[index[j].vertex].x = rotated.x + center.x;
                    verts[index[j].vertex].y = rotated.y + center.y;
                    verts[index[j].vertex].z = rotated.z + center.z;
                }
for (k = 0; k < D_80052774; k++) {
D_80072D18[i].x *= 0.95f;
D_80072D18[i].z *= 0.95f;
D_80072D18[i].y -= 0.5f;
}
            }
        }
        func_8025B6C0(obj);
        D_8002DC48 -= D_80052770[1];
        if (D_8002DC48 <= 0) {
            D_8002DC48 = 0;
            func_8025BF10(obj);
        }
    }
}
