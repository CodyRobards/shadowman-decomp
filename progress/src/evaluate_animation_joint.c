typedef struct { f32 x, y, z, w; } Quat;

typedef struct {
    f32 m[12];
    s16 rot[4];
    s16 pos[3];
    s16 pad3E;
} Joint;

typedef struct {
    s32 time;
    Quat q;
    f32 euler[3];
    f32 euler2[3];
    f32 weight;
} Blend;

typedef struct {
    s16 lastKey;
    s16 lastTime;
    u16 pad4;
    u16 stride;
    u8 *rotKeys;
    u8 *posKeys;
    s32 *rotTable;
    s32 *posTable;
    f32 offset[3];
} Track;

typedef struct {
    s32 unk0;
    s32 unk4;
    Track *track;
} TrackRef;

typedef struct {
    u8 pad[0x2C];
    s16 track;
    u8 pad2E[0xA];
} Bone;

typedef struct {
    s16 bone[3];
    s16 frame[3];
    s16 length[3];
    s16 time[3];
    u8 pad18[0x18];
    Bone *bones;
    TrackRef *tracks;
} AnimSet;

typedef struct {
    s32 unk0;
    u16 time;
    u16 pad6;
    u8 pad8[4];
    f32 m[12];
} Frame3C;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 count;
    u16 unk8;
    u16 first;
} Range;

typedef struct {
    s32 unk0;
    s32 unk4;
    Range *ranges;
    Frame3C *frames;
} Skeleton;

typedef struct { s32 indices[3]; } ChannelOrder;

void load_texture_entry_with_eviction_retries(TrackRef *);
void multiply_3x4_matrices(f32 *, f32 *, f32 *);
void build_euler_rotation_matrix(f32 *, f32 *);
void euler_triple_to_quaternion(Quat *, f32 *);
void quaternion_to_rotation_matrix(Quat *, f32 *);
void rotation_matrix_to_quaternion(f32 *, Quat *);
void quat_slerp(Quat *, Quat *, Quat *, f32);
void quat_slerp_from_identity(Quat *, Quat *, f32);
extern ChannelOrder D_2025F0;
extern u8 D_8002D444[];
extern s32 D_8006A504;

typedef struct { s16 *from; s16 *to; } KeyPair;

/**
 * Evaluates one animation joint for the current frame: picks the joint's rotation and position keys
 * from the active animation track, slerps/lerps between bracketing keys (falling back to the joint's
 * stored pose), applies any blend/euler override, writes the joint's local 3x4 matrix from the parent
 * matrix, then refreshes the skeleton frame records for this joint range.
 */
void evaluate_animation_joint(s32 jointIndex, AnimSet *animSet, Joint *joint, Blend *blend, f32 *parentMatrix, Skeleton *skeleton) {
    s32 cond;
    f32 blendMatrix[12];
    ChannelOrder channelOrder;
    Quat jointQuat;
    KeyPair rotKeyPair;
    KeyPair posKeyPair;
    s16 keyTimes[2];
    f32 jointMatrix[12];
    Quat quatA;
    Quat quatB;
    Quat quatC;
    s32 i;
    s32 channel;
    s32 channelIndex;
    s16 *channelBone;
    s32 channelFrame;
    s32 channelLength;
    s32 channelTime;
    Track *animTrack;
    s32 *rotTablePtr;
    s32 keyBase;
    u8 *rotKeysCursor;
    s32 tableWord;
    s32 nextIndex;
    s32 bit;
    s32 t;
    s32 found;
    s32 *posTablePtr;
    u8 *posKeysCursor;
    s32 tt;
    s32 *kp;
    s32 cur;
    s32 last;
    f32 interpFrac;
    s16 *srcKeys;
    s16 fromValue;
    s32 blendRemaining;
    Range *jointRange;
    s32 frameCount;
    Frame3C *frameRecord;

    channelTime = 0;
    channelFrame = 0;
    animTrack = NULL;
    i = 0;
    channelLength = 0;
    channelOrder = D_2025F0;
    for (i = 0; i < 3; i++) {
        if (D_8002D444[jointIndex] != 0) {
            channelIndex = channelOrder.indices[i];
        } else {
            channelIndex = i;
        }
        channelBone = &animSet->bone[channelIndex];
        if (channelBone[0] == -1) {
            continue;
        }
        if (animSet->bones[channelBone[0]].track == -1) {
            continue;
        }
        channelFrame = channelBone[3];
        channelLength = channelBone[6];
        channelTime = channelBone[9];
        load_texture_entry_with_eviction_retries(&animSet->tracks[animSet->bones[channelBone[0]].track]);
        animTrack = animSet->tracks[animSet->bones[channelBone[0]].track].track;
        if (animTrack->rotTable[jointIndex] != 0) {
            break;
        }
    }
    channel = i;
    rotTablePtr = animTrack->rotTable;
    tableWord = rotTablePtr[jointIndex];
    if (tableWord != 0) {
        rotKeysCursor = animTrack->rotKeys;
        for (i = 0; cond = i < jointIndex, keyBase = tableWord & ~1, cond; i++) {
            if (rotTablePtr[i] != 0 && !(rotTablePtr[i] & 1)) {
                rotKeysCursor += animTrack->stride;
            }
        }
        if (channelFrame == 0) {
            rotKeyPair.from = NULL;
        } else {
            rotKeyPair.from = joint->rot;
        }
        rotKeyPair.to = NULL;
        if ((animTrack->rotTable[jointIndex] & 1) || channelTime < 11) {
            if (rotKeyPair.from == NULL) {
                rotKeyPair.from = (s16 *)keyBase;
            } else {
                rotKeyPair.to = (s16 *)keyBase;
            }
        } else if (channelTime == animTrack->lastKey) {
            nextIndex = jointIndex + 1;
            if (rotKeyPair.from == NULL) {
                s32 nextEntry;
                do {
                    nextEntry = animTrack->rotTable[nextIndex & 0xFF] & ~1;
                    nextIndex++;
                    rotKeyPair.from = (s16 *)nextEntry;
                } while (nextEntry == 0);
                rotKeyPair.from = (s16 *)(nextEntry - 8);
            } else {
                s32 nextEntry;
                do {
                    nextEntry = animTrack->rotTable[nextIndex & 0xFF] & ~1;
                    nextIndex++;
                    rotKeyPair.to = (s16 *)nextEntry;
                } while (nextEntry == 0);
                rotKeyPair.to = (s16 *)(nextEntry - 8);
            }
        } else if (rotKeyPair.from == NULL) {
            s32 cur = keyBase;
            s32 bit = 1;
            s32 *kp = (s32 *)rotKeysCursor + 1;
            s32 t = 10;
            s16 last = animTrack->lastTime;
            s32 w = *(s32 *)rotKeysCursor;
            s32 found = 0;
            if (last >= 10) {
                s32 tt = channelTime;
                do {
                    if (!found) {
                        if (w & bit) {
                            rotKeyPair.from = (s16 *)cur;
                            cur += 8;
                            keyTimes[0] = t;
                        }
                        if (t >= tt && rotKeyPair.from != NULL) {
                            found = 1;
                        }
                    } else if (w & bit) {
                        keyTimes[1] = t;
                        rotKeyPair.to = (s16 *)cur;
                        break;
                    }
                    bit *= 2;
                    t += 10;
                    if (bit == 0) {
                        bit = 1;
                        w = *kp++;
                    }
                } while (last >= t);
            }
        } else {
            s32 *kp = (s32 *)rotKeysCursor;
            s32 cur;
            s32 bit;
            s32 w;
            s16 last;
            s32 t;
            cur = keyBase;
            bit = 1;
            w = *kp;
            kp++;
            last = animTrack->lastTime;
            t = 10;
            if (last >= 10) {
                s32 tt = channelTime;
                do {
                    if (w & bit) {
                        rotKeyPair.to = (s16 *)cur;
                        cur += 8;
                    }
                    if (t >= tt) {
                        break;
                    }
                    bit *= 2;
                    t += 10;
                    if (bit == 0) {
                        bit = 1;
                        w = *kp++;
                    }
                } while (last >= t);
            }
        }
        if (rotKeyPair.to == NULL) {
            srcKeys = rotKeyPair.from;
            jointQuat.x = srcKeys[0] * 0.000244140625f;
            jointQuat.y = srcKeys[1] * 0.000244140625f;
            jointQuat.z = srcKeys[2] * 0.000244140625f;
            jointQuat.w = srcKeys[3] * 0.000244140625f;
        } else {
            if (channelFrame == 0) {
                interpFrac = (f32)(channelTime - keyTimes[0]) / (f32)(keyTimes[1] - keyTimes[0]);
            } else {
                interpFrac = (f32)(channelLength - channelFrame) / (f32)channelLength;
            }
            quatA.x = rotKeyPair.from[0] * 0.000244140625f;
            quatA.y = rotKeyPair.from[1] * 0.000244140625f;
            quatA.z = rotKeyPair.from[2] * 0.000244140625f;
            quatA.w = rotKeyPair.from[3] * 0.000244140625f;
            quatB.x = rotKeyPair.to[0] * 0.000244140625f;
            quatB.y = rotKeyPair.to[1] * 0.000244140625f;
            quatB.z = rotKeyPair.to[2] * 0.000244140625f;
            quatB.w = rotKeyPair.to[3] * 0.000244140625f;
            quat_slerp(&quatA, &quatB, &jointQuat, interpFrac);
            if (channel == 2 && blend != NULL && blend->time > 0) {
                blendRemaining = (f32)blend->time - gFrameDelta * (f32)(D_8006A504 + 5);
                blend->time = blendRemaining;
                if (blendRemaining > 0) {
                    quat_slerp(&jointQuat, &blend->q, &jointQuat, blendRemaining * 0.0125f);
                } else {
                    blend->time = 0;
                }
            }
        }
    } else {
        srcKeys = joint->rot;
        jointQuat.x = srcKeys[0] * 0.000244140625f;
        jointQuat.y = srcKeys[1] * 0.000244140625f;
        jointQuat.z = srcKeys[2] * 0.000244140625f;
        jointQuat.w = srcKeys[3] * 0.000244140625f;
    }
    if (channelFrame == 0) {
        srcKeys = joint->rot;
        srcKeys[0] = jointQuat.x * 4096.0f;
        srcKeys[1] = jointQuat.y * 4096.0f;
        srcKeys[2] = jointQuat.z * 4096.0f;
        srcKeys[3] = jointQuat.w * 4096.0f;
    }
    quaternion_to_rotation_matrix(&jointQuat, jointMatrix);
    jointMatrix[9] = jointMatrix[10] = jointMatrix[11] = 0.0f;
    if (blend != NULL) {
        if (channel != 2) {
            blend->q = jointQuat;
            blend->time = 80;
        }
        if (blend->euler[0] != 0.0f || blend->euler[1] != 0.0f || blend->euler[2] != 0.0f) {
            build_euler_rotation_matrix(blend->euler, blendMatrix);
            multiply_3x4_matrices(blendMatrix, jointMatrix, blendMatrix);
            blendMatrix[0] = jointMatrix[0];
        }
    }

    posTablePtr = animTrack->posTable;
    tableWord = posTablePtr[jointIndex];
    if (tableWord != 0) {
        posKeysCursor = animTrack->posKeys;
        for (i = 0; cond = i < jointIndex, keyBase = tableWord & ~1, cond; i++) {
            if (posTablePtr[i] != 0 && !(posTablePtr[i] & 1)) {
                posKeysCursor += animTrack->stride;
            }
        }
        if (channelFrame == 0) {
            posKeyPair.from = NULL;
        } else {
            posKeyPair.from = joint->pos;
        }
        posKeyPair.to = NULL;
        if ((animTrack->posTable[jointIndex] & 1) || channelTime < 11) {
            if (posKeyPair.from == NULL) {
                posKeyPair.from = (s16 *)keyBase;
            } else {
                posKeyPair.to = (s16 *)keyBase;
            }
        } else if (channelTime == animTrack->lastKey) {
            nextIndex = jointIndex + 1;
            if (posKeyPair.from == NULL) {
                s32 nextEntry;
                do {
                    nextEntry = animTrack->posTable[nextIndex & 0xFF] & ~1;
                    nextIndex++;
                    posKeyPair.from = (s16 *)nextEntry;
                } while (nextEntry == 0);
                posKeyPair.from = (s16 *)(nextEntry - 6);
            } else {
                s32 nextEntry;
                do {
                    nextEntry = animTrack->posTable[nextIndex & 0xFF] & ~1;
                    nextIndex++;
                    posKeyPair.to = (s16 *)nextEntry;
                } while (nextEntry == 0);
                posKeyPair.to = (s16 *)((u8 *)posKeyPair.from - 6);
            }
        } else if (posKeyPair.from == NULL) {
            s32 cur = keyBase;
            s32 bit = 1;
            s32 *kp = (s32 *)posKeysCursor + 1;
            s32 t = 10;
            s16 last = animTrack->lastTime;
            s32 w = *(s32 *)posKeysCursor;
            s32 found = 0;
            if (last >= 10) {
                s32 tt = channelTime;
                do {
                    if (!found) {
                        if (w & bit) {
                            posKeyPair.from = (s16 *)cur;
                            cur += 6;
                            keyTimes[0] = t;
                        }
                        if (t >= tt && posKeyPair.from != NULL) {
                            found = 1;
                        }
                    } else if (w & bit) {
                        keyTimes[1] = t;
                        posKeyPair.to = (s16 *)cur;
                        break;
                    }
                    bit *= 2;
                    t += 10;
                    if (bit == 0) {
                        bit = 1;
                        w = *kp++;
                    }
                } while (last >= t);
            }
        } else {
            s32 *kp = (s32 *)posKeysCursor;
            s32 cur;
            s32 bit;
            s32 w;
            s16 last;
            s32 t;
            cur = keyBase;
            bit = 1;
            w = *kp;
            kp++;
            last = animTrack->lastTime;
            t = 10;
            if (last >= 10) {
                s32 tt = channelTime;
                do {
                    if (w & bit) {
                        posKeyPair.to = (s16 *)cur;
                        cur += 6;
                    }
                    if (t >= tt) {
                        break;
                    }
                    bit *= 2;
                    t += 10;
                    if (bit == 0) {
                        bit = 1;
                        w = *kp++;
                    }
                } while (last >= t);
            }
        }
        if (posKeyPair.to == NULL) {
            jointMatrix[9] = posKeyPair.from[0] * 0.0625f;
            jointMatrix[10] = posKeyPair.from[1] * 0.0625f;
            jointMatrix[11] = posKeyPair.from[2] * 0.0625f;
        } else {
            if (channelFrame == 0) {
                interpFrac = (f32)(channelTime - keyTimes[0]) / (f32)(keyTimes[1] - keyTimes[0]);
            } else {
                interpFrac = (f32)(channelLength - channelFrame) / (f32)channelLength;
            }
            fromValue = posKeyPair.from[0];
            jointMatrix[9] = (fromValue + (posKeyPair.to[0] - fromValue) * interpFrac) * 0.0625f;
            fromValue = posKeyPair.from[1];
            jointMatrix[10] = (fromValue + (posKeyPair.to[1] - fromValue) * interpFrac) * 0.0625f;
            fromValue = posKeyPair.from[2];
            jointMatrix[11] = (fromValue + (posKeyPair.to[2] - fromValue) * interpFrac) * 0.0625f;
        }
    } else {
        jointMatrix[9] = joint->pos[0] * 0.0625f;
        jointMatrix[10] = joint->pos[1] * 0.0625f;
        jointMatrix[11] = joint->pos[2] * 0.0625f;
    }
    if (channelFrame == 0) {
        joint->pos[0] = jointMatrix[9] * 16.0f;
        joint->pos[1] = jointMatrix[10] * 16.0f;
        joint->pos[2] = jointMatrix[11] * 16.0f;
    }
    if (jointIndex == 0) {
        jointMatrix[9] += animTrack->offset[0];
        jointMatrix[10] += animTrack->offset[1];
        jointMatrix[11] += animTrack->offset[2];
    }
    multiply_3x4_matrices(parentMatrix, jointMatrix, joint->m);
    if (blend != NULL && blend->weight != 0.0f) {
        rotation_matrix_to_quaternion(joint->m, &quatA);
        euler_triple_to_quaternion(&quatB, blend->euler2);
        quat_slerp(&quatA, &quatB, &quatC, blend->weight);
        quaternion_to_rotation_matrix(&quatC, joint->m);
    }
    jointRange = &skeleton->ranges[jointIndex];
    frameCount = jointRange->count;
    frameRecord = &skeleton->frames[jointRange->first];
    for (i = 0; i < frameCount; i++) {
        interpFrac = frameRecord->time * 1.52587890625e-05f;
        quat_slerp_from_identity(&jointQuat, &quatA, interpFrac);
        quaternion_to_rotation_matrix(&quatA, jointMatrix);
        multiply_3x4_matrices(parentMatrix, jointMatrix, frameRecord->m);
        frameRecord++;
    }
}
