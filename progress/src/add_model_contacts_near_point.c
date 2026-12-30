typedef struct { f32 x, y, z; } Vec47;
typedef struct { s16 x, y, z; u16 r; } Sph47;
typedef struct { f32 a, b, c, d; } Pln47;
typedef struct { u8 pad0; u8 flags; u8 pad2[6]; u16 plane; Sph47 s; } Node47;
typedef struct { u8 pad0[0xC]; Sph47 s; Node47 *nodes; u8 pad18[4]; Pln47 *planes; u8 pad20[0x10]; u16 count; } Obj47;
typedef struct { u8 pad0[0x34]; s32 m34; u8 pad38[0x2C]; Obj47 *obj; } Owner47;
typedef struct { Obj47 *obj; void *owner; Node47 *node; } Hit47;
void transform_point_to_local(s32, Vec47 *, void *);
extern Hit47 gContactEntries[];
extern s32 gContactEntryCount;
extern Obj47 *gActiveModel;
/**
 * Collision broadphase for one model: transforms the query point into the
 * owner's local space and sphere-tests it against the model's bounding
 * sphere grown by the query radius; if inside, tests each unflagged
 * collision node by plane distance and node sphere, appending hits
 * (model, owner, node) to gContactEntries (capped at 1000).
 */
void add_model_contacts_near_point(s32 worldPoint, f32 radius, Owner47 *owner) {
    Vec47 localPos;
    Sph47 *boundsSphere;
    f32 radiusSqScaled, localX, localY, localZ, boundsRadiusSq, boundsDx, boundsDy, boundsDz, boundsDistSq;

    transform_point_to_local(worldPoint, &localPos, &owner->m34);
    boundsSphere = &owner->obj->s;
    radiusSqScaled = radius * radius * *(f32 *)0x2023AC;
    boundsRadiusSq = (f32)boundsSphere->r * (f32)boundsSphere->r;
    localX = localPos.x;
    boundsDx = boundsSphere->x - localX;
    localY = localPos.y;
    boundsDy = boundsSphere->y - localY;
    localZ = localPos.z;
    boundsDz = boundsSphere->z - localZ;
    boundsDistSq = boundsDx * boundsDx + boundsDy * boundsDy + boundsDz * boundsDz;
    if (boundsDistSq < boundsRadiusSq + radiusSqScaled) {
        f32 searchRadius = radius;
        s32 contactCount = gContactEntryCount;
        Hit47 *contactOut = &gContactEntries[contactCount];
        Node47 *node;
        Pln47 *planes;
        s32 nodesLeft;

        gActiveModel = owner->obj;
        node = gActiveModel->nodes;
        nodesLeft = gActiveModel->count;
        planes = gActiveModel->planes;
        while (--nodesLeft != -1) {
            if (!(node->flags & 1)) {
                Pln47 *plane = &planes[node->plane];
                boundsDistSq = plane->a * localX + plane->b * localY + plane->c * localZ + plane->d;
                if (__builtin_fabsf(boundsDistSq) < searchRadius) {
                    f32 nodeRadiusSq = (f32)node->s.r * (f32)node->s.r;
                    f32 nodeDx = localX - node->s.x;
                    f32 nodeDy = localY - node->s.y;
                    f32 nodeDz = localZ - node->s.z;
                    if (nodeDx * nodeDx + nodeDy * nodeDy + nodeDz * nodeDz < nodeRadiusSq + radiusSqScaled) {
                        if (contactCount >= 1000) {
                            break;
                        }
                        contactOut->obj = gActiveModel;
                        contactOut->node = node;
                        contactOut->owner = owner;
                        contactOut++;
                        contactCount++;
                    }
                }
            }
            node++;
        }
        gContactEntryCount = contactCount;
    }
}
