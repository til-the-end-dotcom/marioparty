#include "common.h"

extern Vec3f mgPlayerPosOld;
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern f32 MgSpeedSlow;
extern f32 MgSpeedStop;

void MgPlayerThrow(void*, f32);
void HmfSprAttrChange(u8, s32, s32);
void HmfSprRestart(u8);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DMotionShiftTimeGet(s16);

INCLUDE_ASM("asm/nonmatchings/1130", MgTriHeightGet);

INCLUDE_ASM("asm/nonmatchings/1130", MgFloorHeightSelect);

INCLUDE_ASM("asm/nonmatchings/1130", MgTriSideCheck);

INCLUDE_ASM("asm/nonmatchings/1130", MgSphereFaceHitSide);

INCLUDE_ASM("asm/nonmatchings/1130", MgEdgeSideGet);

INCLUDE_ASM("asm/nonmatchings/1130", MgFaceInsideCheck);

INCLUDE_ASM("asm/nonmatchings/1130", MgFaceInsideCheckXZ);

INCLUDE_ASM("asm/nonmatchings/1130", MgPlayerPlayerCollide);

INCLUDE_ASM("asm/nonmatchings/1130", MgPlayerPushFace);

INCLUDE_ASM("asm/nonmatchings/1130", MgFaceCallInsideCheck);

INCLUDE_ASM("asm/nonmatchings/1130", MgMeshWallCollide);

INCLUDE_ASM("asm/nonmatchings/1130", MgMeshWallCollideMtx);

INCLUDE_ASM("asm/nonmatchings/1130", MgFloorStandCheck);

INCLUDE_ASM("asm/nonmatchings/1130", MgBoxCollide);

INCLUDE_ASM("asm/nonmatchings/1130", MgBoxCornerCheck);

INCLUDE_ASM("asm/nonmatchings/1130", MgBoxWallCollide);

INCLUDE_ASM("asm/nonmatchings/1130", MgPlayerBump);

INCLUDE_ASM("asm/nonmatchings/1130", MgFloorFallCheck);

INCLUDE_ASM("asm/nonmatchings/1130", MgPlayerWallCheck);

INCLUDE_ASM("asm/nonmatchings/1130", MgFloorHeightGet);

INCLUDE_ASM("asm/nonmatchings/1130", MgPlayerTiltUpdate);

void MgPlayerPosSave(Object* arg0) {
    mgPlayerPosOld.x = arg0->rot.x;
    mgPlayerPosOld.y = arg0->rot.y;
    mgPlayerPosOld.z = arg0->rot.z;
}

INCLUDE_ASM("asm/nonmatchings/1130", MgPlayerMain);

INCLUDE_ASM("asm/nonmatchings/1130", MgPlayerPushAdd);

f32 MgPlayerSpeedStepGet(f32 arg0) {
    if (arg0 < MgSpeedSlow)
        return MgSpeedSlow;

    if (!(arg0 < MgSpeedWalk)) {
        if (!(arg0 < MgSpeedRun)) {
            return arg0;
        } else {
            return MgSpeedRun;
        }
    } else {
        return MgSpeedWalk;
    }
}

void MgPlayerSink(omObjData* arg0, f32 arg1, f32 arg2, f32 arg3) {
    u8 temp_s0;
    unkGlobalStruct_00* temp_s2;

    temp_s2 = arg0->data;
    MgPlayerMotionSet(arg0, 0x10);
    temp_s0 = temp_s2->unk_20.b[3];
    HmfSprRestart(temp_s0);
    HmfSprAttrChange(temp_s0, 4, 4);
    Hu3DModelPosSet(arg0->model[2], arg1, arg2, arg3);
    temp_s2->unk_40 = MgSpeedStop;
    MgPlayStatFinishSet();
}

void MgPlayerHitDownUpdate(omObjData* arg0) {
    unkGlobalStruct_00* temp_s1 = arg0->data;
    f32 var_f2 = Hu3DMotionShiftTimeGet(arg0->model[0]);
    s32 var_v0, var_v1;

    if (var_f2 == -1.0f) {
        var_f2 = Hu3DMotionTimeGet(arg0->model[0]);
    }
    
    var_v0 = !(var_f2 >= 28.0f) ? 0 : 1;
    var_v1 = !(var_f2 <= 29.0f) ? 0 : 1;
    
    if (var_v0 & var_v1) {
        MgPlayerThrow(arg0, (temp_s1->unk_40 + MgSpeedWalk) * temp_s1->unk_BC);
    }
}

INCLUDE_ASM("asm/nonmatchings/1130", MgPlayerPunchHitCheck);

INCLUDE_ASM("asm/nonmatchings/1130", MgDebugCamera);
