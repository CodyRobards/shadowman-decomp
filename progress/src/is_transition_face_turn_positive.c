/* Short 3D position used by the transition/face tests; only x and y
 * are read here. */
typedef struct {
    s16 x, y, z;
} TransitionPosition;

/* One vertex reference in a mesh's reference table: a transition
 * position index. A face's first three references are consecutive. */
typedef struct {
    u16 vertexIndex;
    u16 nextVertexIndex;
    u16 thirdVertexIndex;
} TransitionVertexRef;

extern TransitionPosition *gTransitionPositions;

/**
 * Tests the turn made by a face's first three vertices in the x/y
 * plane. mesh+0x20 points at the mesh's vertex-reference table and
 * face+6 is the face's first reference index; the three referenced
 * transition positions form points A, B and C. Returns 1 when the
 * cross product (B-A) x (C-B) is >= 0, else 0.
 */
s32 is_transition_face_turn_positive(void *mesh, void *face)
{
    TransitionVertexRef *vertexRef;
    u16 firstIndex, secondIndex, thirdIndex;
    f32 firstX, firstY, secondX, secondY, thirdX, thirdY;

    vertexRef = *(TransitionVertexRef **)((char *)mesh + 0x20) + *(u16 *)((char *)face + 6);
    firstIndex = vertexRef->vertexIndex;
    vertexRef++;
    secondIndex = vertexRef->vertexIndex;
    vertexRef++;
    thirdIndex = vertexRef->vertexIndex;
    firstX = gTransitionPositions[firstIndex].x;
    firstY = gTransitionPositions[firstIndex].y;
    secondX = gTransitionPositions[secondIndex].x;
    secondY = gTransitionPositions[secondIndex].y;
    thirdX = gTransitionPositions[thirdIndex].x;
    thirdY = gTransitionPositions[thirdIndex].y;
    return (secondX - firstX) * (thirdY - secondY) - (thirdX - secondX) * (secondY - firstY) >= 0.0f;
}
