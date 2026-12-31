/* 3D vector used for light and room geometry. */
typedef struct { f32 x, y, z; } Vec;
/* Model vertex position stored as 16-bit coordinates. */
typedef struct { s16 x, y, z; } SVec;
/* A cone spotlight: world position, range, outer/inner cone angles, peak intensity
 * and a rotation matrix whose third row is the direction the light points in. */
typedef struct { Vec pos; f32 range, outer, inner, intensity; f32 m[3][3]; } Spot;
/* One corner of a model group: v indexes the room's vertices, c the shade table. */
typedef struct { u16 v, st, c; } Corner;
/* A palette shade entry: lit records that it has been saved for restoring later. */
typedef struct { u8 pad0[3]; u8 lit; u8 r, g, b, a; } Shade;
/* A run of corners inside a model, starting at firstCorner. */
typedef struct { u16 pad0[3]; u16 firstCorner; u16 pad8[5]; } Group;
/* Static level geometry: the groups of corners, the vertices and the vertex count. */
typedef struct {
    u8 pad00[0x14];
    Group *groups;
    SVec *verts;
    u8 pad1C[4];
    Corner *corners;
    u8 pad24[0xE];
    u16 numVerts;
} Model;
/* One room of the level: the group it lights, its vertex/corner range, and the
 * bounding sphere (center, radius) used to reject rooms outside the light. */
typedef struct {
    u16 group, pad2;
    u16 firstVert, numVerts, numCorners;
    u8 padA[0xE];
    SVec center;
    u16 radius;
    u8 pad20[8];
} Room;
/* The current level: its rooms and how many there are. */
typedef struct { u8 pad0[8]; Room *rooms; u8 padC[0x14]; s16 numRooms; } Level;
/* A shade brightened by the light, saved with its original colour so it can be restored. */
typedef struct { Shade *shade; s32 color; } SavedShade;
u8 *alloc_buffer(s32);
void free_buffer(void *);
s32 set_active_model(s32, s32, s32);
extern Level *gCurrentLevel;
extern Shade *gShadeTable;
extern s32 gObjectList;
extern Vec gLevelOrigin;
extern Model *gActiveModel;
extern SavedShade gSavedShades[];
extern u32 gSavedShadeCount;
extern s8 gSceneObjectId;

/**
 * Lights the level's geometry with a cone spotlight.
 * Activates the scene object's model, then for every room inside the light's range it works
 * out a per-vertex brightness (cone falloff scaled to 0..255) into a scratch buffer and adds
 * those amounts to each corner's shade colour, saving a shade the first time it is touched so
 * its original colour can be restored later. Rooms outside the range or behind the light are
 * skipped, and the scratch buffer is released before returning.
 */
void apply_spot_light(Spot *spot)
{
    Vec dir, pos, d;
    Room *room;
    u8 *buf;
    f32 distSq, range, dot, slope, maxLight, inner, invRange;
    s32 roomsLeft;

    if (!set_active_model(gObjectList, gSceneObjectId, 0)) return;
    buf = alloc_buffer(gActiveModel->numVerts);
    if (buf == NULL) return;
    room = gCurrentLevel->rooms;
    slope = (spot->outer - spot->inner) / spot->range;
    range = spot->range;
    maxLight = spot->intensity * 255.0f;
    invRange = 1.0f / range;
    inner = spot->inner;
    dir.x = spot->m[0][2];
    dir.y = spot->m[1][2];
    dir.z = spot->m[2][2];
    pos.x = spot->pos.x - gLevelOrigin.x;
    pos.y = spot->pos.y - gLevelOrigin.y;
    pos.z = spot->pos.z - gLevelOrigin.z;
    roomsLeft = gCurrentLevel->numRooms;
    while (roomsLeft--) {
        Group *group = &gActiveModel->groups[room->group];
        Corner *corner = &gActiveModel->corners[group->firstCorner];
        SVec *vert = &gActiveModel->verts[room->firstVert];
        f32 roomRadius, limitSq;
        d.x = room->center.x - pos.x;
        d.y = room->center.y - pos.y;
        d.z = room->center.z - pos.z;
        dot = dir.x * d.x + dir.y * d.y + dir.z * d.z;
        roomRadius = room->radius;
        limitSq = roomRadius + range;
        limitSq *= limitSq;
        distSq = d.x * d.x + d.y * d.y + d.z * d.z;
        if (distSq > limitSq) goto next;
        if (dot < 0.0f) {
            distSq = dot * dot;
            limitSq = roomRadius * roomRadius;
            if (distSq > limitSq) goto next;
        }
        {
            u8 *lightBuf = buf + room->firstVert;
            s32 vertsLeft = room->numVerts;
            s32 litCount = 0;
            while (--vertsLeft != -1) {
                s32 amount;
                d.x = vert->x - pos.x;
                d.y = vert->y - pos.y;
                d.z = vert->z - pos.z;
                dot = dir.x * d.x + dir.y * d.y + dir.z * d.z;
                amount = 0;
                if (dot > 0.0f && dot < range) {
                    f32 perpDist2, coneRadius, falloff;
                    perpDist2 = d.x * d.x + d.y * d.y + d.z * d.z - dot * dot;
                    if (perpDist2 < 0.0f) perpDist2 = 0.0f;
                    coneRadius = inner + dot * slope;
                    if (perpDist2 < coneRadius * coneRadius) {
                        falloff = 1.0f - sqrtf(perpDist2) / coneRadius;
                        falloff *= falloff;
                        falloff *= 1.0f - dot * invRange;
                        falloff *= maxLight;
                        amount = falloff;
                        if (amount) litCount++;
                    }
                }
                *lightBuf++ = amount;
                vert++;
            }
            if (litCount) {
                s32 cornersLeft = room->numCorners;
                while (cornersLeft--) {
                    s32 amount = buf[corner->v];
                    if (amount) {
                        Shade *shade = &gShadeTable[corner->c];
                        s32 total;
                        if (gSavedShadeCount >= 4000) return;
                        if (!shade->lit) {
                            gSavedShades[gSavedShadeCount].shade = shade;
                            gSavedShades[gSavedShadeCount].color = *(s32 *)&shade->r;
                            gSavedShadeCount++;
                            shade->lit = 1;
                        }
                        total = shade->r + amount;
                        if (total > 255) total = 255;
                        shade->r = total;
                        total = shade->g + amount;
                        if (total > 255) total = 255;
                        shade->g = total;
                        total = shade->b + amount;
                        if (total > 255) total = 255;
                        shade->b = total;
                    }
                    corner++;
                }
            }
        }
    next:
        room++;
    }
    free_buffer(buf);
}
