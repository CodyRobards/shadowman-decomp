typedef struct { f32 x, y, z, d; } FacePlaneNormal;
typedef struct { u16 vertexIndex; u16 pad[2]; } FaceVertexIndex;
typedef struct { u8 pad0[0x18]; s16 *vertexCoords; FacePlaneNormal *planes; FaceVertexIndex *vertexIndices; } ContactModelBA800;
typedef struct { u8 vertexCount; u8 pad1[5]; u16 firstVertex; u16 planeIndex; } FacePolygon;
extern ContactModelBA800 *gActiveModel;

/**
 * Tests whether a point projected onto a face's plane lies inside that
 * face's polygon. The dominant axis of the face normal is dropped, then
 * every polygon edge is walked (in reverse order when the dominant normal
 * component points the other way) and the point is rejected as soon as it
 * falls outside an edge. Returns 1 inside, 0 outside. Called by the camera
 * sweep collision code to confirm a contact actually hits the face it is near.
 */
s32 point_in_face_polygon(f32 pointX, f32 pointY, f32 pointZ, FacePolygon *face) {
    s16 *coordU;
    s16 *coordV;
    s32 reverseOrder;
    s32 dropAxis;
    s16 *vertexCoords;
    FacePlaneNormal *normal;
    f32 absNormalX;
    f32 absNormalY;
    f32 absNormalZ;
    s32 edgesLeft;
    FaceVertexIndex *edgeEnd;
    FaceVertexIndex *edgeStart;
    f32 edgeDeltaU;
    f32 edgeDeltaV;
    f32 startU;
    f32 startV;
    f32 crossU;
f32 __repair_phase_queryU;
    f32 crossV;
    f32 crossSum;
    s32 startVertOffset;
    s32 startVertOffsetRev;

    coordU = 0;
    coordV = coordU;
    reverseOrder = 0;
    vertexCoords = gActiveModel->vertexCoords;
    normal = &gActiveModel->planes[face->planeIndex];
    edgesLeft = face->vertexCount;
    absNormalX = __builtin_fabsf(normal->x);
    absNormalY = __builtin_fabsf(normal->y);
    absNormalZ = __builtin_fabsf(normal->z);
    if (absNormalY <= absNormalX) {
        if (absNormalZ < absNormalX) {
            dropAxis = 0;
            if (0.0f < normal->x) reverseOrder = 1;
        } else {
            dropAxis = 2;
            if (0.0f < normal->z) reverseOrder = 1;
        }
    } else {
        if (absNormalZ < absNormalY) {
            dropAxis = 1;
            if (normal->y < 0.0f) reverseOrder = 1;
        } else {
            dropAxis = 2;
            if (0.0f < normal->z) reverseOrder = 1;
        }
    }
    switch (dropAxis) {
    case 0:
        pointX = pointY;
        pointY = pointZ;
        coordU = vertexCoords + 1;
        coordV = vertexCoords + 2;
        break;
    case 1:
        pointY = pointZ;
        coordU = vertexCoords;
        coordV = vertexCoords + 2;
        break;
    case 2:
        coordU = vertexCoords;
        coordV = vertexCoords + 1;
        break;
    }
    if (!reverseOrder) {
        edgesLeft--;
        edgeEnd = &gActiveModel->vertexIndices[face->firstVertex];
        edgeStart = edgeEnd + (face->vertexCount - 1);
        for (; edgesLeft != -1; edgesLeft--) {
{ f32 crossU2, crossV2, crossSum2;            startVertOffset = edgeStart->vertexIndex * 3;
            startV = coordV[startVertOffset];
            edgeDeltaV = startV - (f32)coordV[(edgeEnd->vertexIndex * 3)];
            startU = coordU[startVertOffset];
            crossU2 = pointX * edgeDeltaV;
            edgeDeltaU = (f32)coordU[(edgeEnd->vertexIndex * 3)] - startU;
            crossV2 = pointY * edgeDeltaU;
            crossSum2 = crossU2 + crossV2;
            if ((startU * edgeDeltaV + startV * edgeDeltaU) < crossSum2) {
                return 0;
            }
}            edgeStart = edgeEnd;
            edgeEnd++;
        }
    } else {
        edgesLeft--;
        edgeStart = &gActiveModel->vertexIndices[face->firstVertex];
        edgeEnd = edgeStart + (face->vertexCount - 1);
        for (; edgesLeft != -1; edgesLeft--) {
            startVertOffsetRev = edgeStart->vertexIndex * 3;
            startV = coordV[startVertOffsetRev];
            edgeDeltaV = startV - (f32)coordV[(edgeEnd->vertexIndex * 3)];
            startU = coordU[startVertOffsetRev];
            __repair_phase_queryU = pointX * edgeDeltaV;
            edgeDeltaU = (f32)coordU[(edgeEnd->vertexIndex * 3)] - startU;
            crossV = pointY * edgeDeltaU;
            crossSum = __repair_phase_queryU + crossV;
            if ((startU * edgeDeltaV + startV * edgeDeltaU) < crossSum) {
                return 0;
            }
            edgeStart = edgeEnd;
            edgeEnd--;
        }
    }
    return 1;
}
