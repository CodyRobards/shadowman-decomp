typedef struct { f32 x, y, z; } ContactPoint;
typedef struct { f32 a, b, c, d; } ContactPlane;
typedef struct { u8 count; u8 flags; u8 pad2[4]; u16 first; u16 plane; } ContactFace;
typedef struct { u8 pad00[0x1C]; ContactPlane *planes; u8 pad20[0x1C]; u16 flags; } ContactMesh;
typedef struct { u8 pad00[0x24]; ContactPoint translation; u8 pad30[4]; f32 matrix[3][3]; ContactPoint origin; } ContactTransform;
typedef struct { ContactMesh *model; ContactTransform *transform; ContactFace *face; } ContactEntry;
s32 transform_point_to_local();
s32 sphere_hits_face(ContactFace *, ContactPoint *, f32);
extern f32 gPlaneNormalY;
extern u16 gSweepProbeFlags;
extern ContactEntry gContactEntries[];
extern s32 gContactEntryCount;
extern f32 gSweepHitT;
extern f32 gSweepClosestT;
extern s32 gSweepHitIndex;
extern s32 gSweepContactId;
extern ContactMesh *gActiveModel;
/**
 * Sweep a sphere of the given radius from start to end through every contact
 * face in gContactEntries and return 1 if it touched one. Faces are filtered
 * by the current probe's flags (gSweepProbeFlags) and by the hit plane's
 * normal Y (gPlaneNormalY), and start/end are cached per transform so each
 * object's local frame is only built once. The closest hit found updates
 * gSweepClosestT/gSweepHitT and records the contact entry index (gSweepHitIndex)
 * and probe id (gSweepContactId) that the caller's sweep loop reads back.
 */
s32 sweep_sphere_contacts(ContactPoint *start, ContactPoint *end, f32 radius, u16 id) {
    ContactPoint hit, localStart, localEnd;
    ContactTransform *lastObj;
    s16 found;
    s32 i;
    ContactFace *face; ContactTransform *transform; ContactPlane *plane;
    f32 t, startDist, endDist, distDelta;

    found = 0; lastObj = NULL;
    for (i = 0; i < gContactEntryCount; i++) {
        face = gContactEntries[i].face; transform = gContactEntries[i].transform; gActiveModel = gContactEntries[i].model; plane = &gActiveModel->planes[face->plane];
        if ((gSweepProbeFlags & 0x10) && !(face->flags & 0x22)) continue;
        if ((gSweepProbeFlags & 0x20) && !(face->flags & 0x10)) continue;
        if (gActiveModel->flags & 2) {
            gPlaneNormalY = -plane->b * transform->matrix[1][1];
        } else {
            gPlaneNormalY = -plane->b;
        }
        if (!(gSweepProbeFlags & 1)) { if ((gSweepProbeFlags & 4) && gPlaneNormalY > 0.05f) continue; }
        if (lastObj != transform) {
            lastObj = transform;
            if (gActiveModel->flags & 2) {
                transform_point_to_local(start, &localStart, transform->matrix);
                transform_point_to_local(end, &localEnd, transform->matrix);
            } else {
                localStart.x = start->x - transform->translation.x;
                localStart.y = start->y - transform->translation.y;
                localStart.z = start->z - transform->translation.z;
                localEnd.x = end->x - transform->translation.x;
                localEnd.y = end->y - transform->translation.y;
                localEnd.z = end->z - transform->translation.z;
            }
        }
        startDist = -(plane->a * localStart.x + plane->b * localStart.y + plane->c * localStart.z + plane->d);
        if (startDist < 0.0f) continue;
        endDist = -(plane->a * localEnd.x + plane->b * localEnd.y + plane->c * localEnd.z + plane->d);
        if (endDist > radius) continue;
        distDelta = startDist - endDist;
        if (distDelta < 0.1f) continue;
        t = (startDist - radius) / distDelta;
        if (t > 0.0f) {
            hit.x = localStart.x + (localEnd.x - localStart.x) * t;
            hit.y = localStart.y + (localEnd.y - localStart.y) * t;
            hit.z = localStart.z + (localEnd.z - localStart.z) * t;
        } else {
            t = 0.0f;
            hit = localStart;
        }
        if (sphere_hits_face(face, &hit, radius - 0.1f)) {
            found = 1;
            if (gSweepProbeFlags & 8) {
                gSweepHitIndex = i;
                break;
            }
            if (gSweepClosestT <= t) continue; gSweepClosestT = t; gSweepHitT = t; gSweepHitIndex = i; gSweepContactId = (s16) id; if (t == 0.0f) break;
        }
    }
    return found;
}
