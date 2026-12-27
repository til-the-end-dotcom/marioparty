#include "common.h"

#include "common.h"

extern char D_800CB110[];
extern char D_800CB11C[];
extern omObjData* mbFlagObj;
extern s32 mbFlagModel;
extern u16 D_800C524E;
extern omObjData* mbTweenObj[32];

s32 CreateTextWindow(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s1;

    temp_s1 = HuWinCreate(arg0, arg1, ((arg2 * 0xB) + 8), ((arg3 * 0xE) + 6), 0, 0);
    HuWinBGTPLvlSet(temp_s1, 0xC8);
    HuWinColorTblSet(temp_s1);
    HuWinAttrChange(temp_s1, 0x40, 0x40);
    return temp_s1;
}

void ShowTextWindow(s32 arg0) {
    s32 i;

    PlaySound(0x36);
    HuWinInputLockSet(arg0, 1);
    HuWinCenterPointSet(arg0, 0, 0);
    HuWinZRotSet(arg0, 180.0f);
    HuWinScaleSet(arg0, 0.0f, 0.0f);
    
    for (i = 0; i < 0xB5; i += 0x14) {
        HuPrcVSleep();
        HuWinZRotSet(arg0, 180.0f - i);
        HuWinScaleSet(arg0, i / 180.0f, i / 180.0f);        
    }
    
    HuWinInputLockSet(arg0, 0);
}

void HideTextWindow(s32 arg0) {
    s32 i;

    PlaySound(0x37);
    
    for (i = 0xB4; i >= 0; i -= 0x14) {
        HuPrcVSleep();
        HuWinZRotSet(arg0, (0xB4 - i) * 2);
        HuWinScaleSet(arg0, i / 180.0f, i / 180.0f);
    }
    
    HuWinKill(arg0);
    HuPrcVSleep();
}

void MBWinComWaitSet(s32 arg0) {
    mbWinComWaitSetting = arg0;
    MBWinComWaitNextSet(arg0);
}

s32 MBWinComWaitGet(void) {
    return mbWinComWaitSetting;
}

void MBWinComWaitNextSet(s32 arg0) {
    mbWinComWait = arg0;
}

INCLUDE_ASM("asm/nonmatchings/4E530", sMBWinInputExec);

INCLUDE_ASM("asm/nonmatchings/4E530", WaitForTextConfirmation);

void MBDlgWinChoiceWait(s32 arg0) {
    HuWinPadMaskSet(arg0, 0xF);
    HuWinComKeyGet(-1, -1, -1, -1);
    
    while ((HuWinStatGet(arg0)) != 0) {
        HuPrcVSleep();
    }
}

void MBTweenInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbTweenObj); i++) {
        mbTweenObj[i] = 0;
    }

}

INCLUDE_ASM("asm/nonmatchings/4E530", MBTweenStoppedKill);

void sMBTweenMoveMain(omObjData* arg0) {
    Object* temp_v0;
    unkGlobalStruct_00* temp_v1;

    temp_v1 = arg0->data;
    arg0->work[1]--;
    
    if (temp_v1 == NULL) {
        if (arg0->work[1] == 0) {
            GwPlayer[arg0->work[0]].player_obj->coords.x = arg0->trans.x;
            GwPlayer[arg0->work[0]].player_obj->coords.y = arg0->trans.y;
            GwPlayer[arg0->work[0]].player_obj->coords.z = arg0->trans.z;
            omDelObj(arg0);
            return;
        }
        temp_v0 = GwPlayer[arg0->work[0]].player_obj;
        temp_v0->coords.x = temp_v0->coords.x + arg0->scale.x;
        temp_v0 = GwPlayer[arg0->work[0]].player_obj;
        temp_v0->coords.y = temp_v0->coords.y + arg0->scale.y;
        temp_v0 = GwPlayer[arg0->work[0]].player_obj;
        temp_v0->coords.z = temp_v0->coords.z + arg0->scale.z;
        return;
    }
    
    if (arg0->work[1] == 0) {
        temp_v1->unk_0C = arg0->trans.x;
        temp_v1->unk_10 = arg0->trans.y;
        temp_v1->unk_14 = arg0->trans.z;
        arg0->data = NULL;
        omDelObj(arg0);
        return;
    }
    
    temp_v1->unk_0C += arg0->scale.x;
    temp_v1->unk_10 += arg0->scale.y;
    temp_v1->unk_14 += arg0->scale.z;
}

omObjData* MBTweenMoveCreate(s32 arg0, Vec3f* arg1, s32 arg2, void* arg3) { //fix arg3 type later
    omObjData* obj;
    s32 i;
    arg3 = (Object*)arg3;

    obj = omAddObj(0x1000, 0, 0, -1, &sMBTweenMoveMain);
    obj->work[0] = arg0;
    obj->work[1] = arg2;
    obj->trans.x = arg1->x;
    obj->trans.y = arg1->y;
    obj->trans.z = arg1->z;
    if (arg3 == NULL) {
        obj->scale.x = (arg1->x - GwPlayer[arg0].player_obj->coords.x) / arg2;
        obj->scale.y = (arg1->y - GwPlayer[arg0].player_obj->coords.y) / arg2;
        obj->scale.z = (arg1->z - GwPlayer[arg0].player_obj->coords.z) / arg2;
    } else {
        obj->scale.x = (arg1->x - ((unkGlobalStruct_00*)arg3)->unk_0C) / arg2;
        obj->scale.y = (arg1->y - ((unkGlobalStruct_00*)arg3)->unk_10) / arg2;
        obj->scale.z = (arg1->z - ((unkGlobalStruct_00*)arg3)->unk_14) / arg2;
    }
    
    obj->data = (unkGlobalStruct_00* )arg3;

    for (i = 0; i < ARRAY_COUNT(mbTweenObj); i++) {
        if (mbTweenObj[i] == NULL) {
            mbTweenObj[i] = obj;
            return obj;
            break;
        }
    }
    return obj;
}

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB090);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB094);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB09C);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0A4);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0AC);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0B4);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0BC);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0C4);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0CC);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0D4);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0DC);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0E4);

INCLUDE_RODATA("asm/nonmatchings/4E530", D_800CB0EC);
f32 fsin(f32);
void sMBTweenArcMain(omObjData* arg0) { //matches, needs rodata support
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    Object* var_s0;
    Object* temp_v0;
    Object *new_var;

    var_s0 = (Object*)arg0->data;
    arg0->work[1]--;
    
    if (var_s0 == NULL) {
        if (arg0->work[1] == 0) {
            GwPlayer[arg0->work[0]].player_obj->coords.x = arg0->trans.x;
            GwPlayer[arg0->work[0]].player_obj->coords.y = arg0->trans.y;
            GwPlayer[arg0->work[0]].player_obj->coords.z = arg0->trans.z;
            omDelObj(arg0);
            return;
        }
        
        GwPlayer[arg0->work[0]].player_obj->coords.x = GwPlayer[arg0->work[0]].player_obj->coords.x + arg0->scale.x;
        GwPlayer[arg0->work[0]].player_obj->coords.y = GwPlayer[arg0->work[0]].player_obj->coords.y + arg0->scale.y;
        GwPlayer[arg0->work[0]].player_obj->coords.z = GwPlayer[arg0->work[0]].player_obj->coords.z + arg0->scale.z;   
        new_var = GwPlayer[arg0->work[0]].player_obj;
        temp_v0 = new_var;
        temp_f20 = fsin(arg0->work[1] * 180.0f / arg0->work[2] * (M_PI/180)) * arg0->rot.x;
        temp_v0->coords.x += temp_f20 - (fsin((arg0->work[1] + 1) * 180.0f / arg0->work[2] * (M_PI/180)) * arg0->rot.x);
        temp_v0 = GwPlayer[arg0->work[0]].player_obj;
        temp_f20_2 = fsin(arg0->work[1] * 180.0f / arg0->work[2] * (M_PI/180)) * arg0->rot.y;
        temp_v0->coords.y += temp_f20_2 - (fsin((arg0->work[1] + 1) * 180.0f / arg0->work[2] * (M_PI/180)) * arg0->rot.y);
        var_s0 = GwPlayer[arg0->work[0]].player_obj;
        temp_f20_5 = fsin(arg0->work[1] * 180.0f / arg0->work[2] * (M_PI/180))* arg0->rot.z;
        temp_f20_5 = temp_f20_5 - (fsin(( (((arg0->work[1] + 1) * 180.0f) / arg0->work[2]) * (M_PI/180))) * arg0->rot.z);
        temp_f20_5 += var_s0->coords.z;
        var_s0->coords.z = temp_f20_5;
    } else if (arg0->work[1] == 0) {
        var_s0->coords.x = arg0->trans.x;
        var_s0->coords.y = arg0->trans.y;
        var_s0->coords.z = arg0->trans.z;
        arg0->data = NULL;
        omDelObj(arg0);
        return;
    } else {
        var_s0->coords.x += arg0->scale.x;
        var_s0->coords.y += arg0->scale.y;
        var_s0->coords.z += arg0->scale.z;

        temp_f20_3 = fsin(arg0->work[1] * 180.0f / arg0->work[2] * (M_PI/180))* arg0->rot.x;
        var_s0->coords.x += temp_f20_3 - (fsin(( (((arg0->work[1] + 1) * 180.0f) / arg0->work[2]) * (M_PI/180))) * arg0->rot.x);
        temp_f20_4 = fsin(arg0->work[1] * 180.0f / arg0->work[2] * (M_PI/180))* arg0->rot.y;
        var_s0->coords.y += temp_f20_4 - (fsin(( (((arg0->work[1] + 1) * 180.0f) / arg0->work[2]) * (M_PI/180))) * arg0->rot.y);
        temp_f20_5 = fsin(arg0->work[1] * 180.0f / arg0->work[2] * (M_PI/180))* arg0->rot.z;
        temp_f20_5 = temp_f20_5 - (fsin(( (((arg0->work[1] + 1) * 180.0f) / arg0->work[2]) * (M_PI/180))) * arg0->rot.z);
        temp_f20_5 += var_s0->coords.z;
        var_s0->coords.z = temp_f20_5;
    }
}

INCLUDE_ASM("asm/nonmatchings/4E530", MBTweenArcCreate);

INCLUDE_ASM("asm/nonmatchings/4E530", sMBTweenTurnMain);

INCLUDE_ASM("asm/nonmatchings/4E530", MBTweenTurnCreate);

void MBModelVelYZSet(Object* arg0, f32 arg1, f32 arg2) {
    arg0->velY = arg1;
    arg0->gravity = arg2;
}

s32 MBModelJumpCheck(Object* arg0) {
    if (!(arg0->gravity != 0.0f)) {
        return 0;
    } else {
        return 1;
    }
}

void MBModelJumpWait(Object* arg0) {
    while (MBModelJumpCheck(arg0) != 0) {
        HuPrcVSleep();
    }
}

void sMBFlagMain(omObjData* arg0) {
    f32 temp_f0;

    Hu3DModelObjVtxBlendEx(arg0->mdlcnt, arg0->mtncnt, (fsin((f32) (arg0->trans.x * (M_PI/180))) / 2.0f) + 0.5f, (u8*)"030-hata1", (u8*)"hata2", 0);
    arg0->trans.x += 20.0f;
    if (arg0->trans.x >= 360.0f) {
        arg0->trans.x -= 360.0f;
    }
}

void MBFlagCreate(s32 arg0) {
    omObjData* temp_v0;

    mbFlagModel = LoadFormFile(0xA0076, 0x2AD);
    Hu3DModelVtxBufferCopy(arg0);
    temp_v0 = omAddObj(0x1000, 0, 0, -1, &sMBFlagMain);
    mbFlagObj = temp_v0;
    temp_v0->trans.x = 0.0f;
    temp_v0->mdlcnt = arg0;
    temp_v0->mtncnt = D_800C524E;
    omSetStatBit(temp_v0, 0xA0);
}

INCLUDE_ASM("asm/nonmatchings/4E530", MBCameraProcKill);

INCLUDE_ASM("asm/nonmatchings/4E530", MBStarModelCreate);

INCLUDE_ASM("asm/nonmatchings/4E530", MBStarModelBigCreate);

void MBEventEnd(void) {
}

INCLUDE_ASM("asm/nonmatchings/4E530", MBEventReturnCall);

INCLUDE_ASM("asm/nonmatchings/4E530", MBMotionEndShiftInit);

INCLUDE_ASM("asm/nonmatchings/4E530", MBMotionEndShiftClose);

INCLUDE_ASM("asm/nonmatchings/4E530", sMBMotionEndShiftMain);

INCLUDE_ASM("asm/nonmatchings/4E530", MBMotionEndShiftSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBMotionShiftSetQuick);

INCLUDE_ASM("asm/nonmatchings/4E530", MBModelMotionWait);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotInit);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotKill);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotKillAll);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotCreate);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotPosSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotTPLvlSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotScaleSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotAttrSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotAttrReset);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotAnmSpeedSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBSprSlotColorSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBEffSlotInit);

INCLUDE_ASM("asm/nonmatchings/4E530", sMBEffSlotMain);

INCLUDE_ASM("asm/nonmatchings/4E530", MBEffSlotCreate);

INCLUDE_ASM("asm/nonmatchings/4E530", MBEffSlotStart);

INCLUDE_ASM("asm/nonmatchings/4E530", MBEffSlotStartCamera);

INCLUDE_ASM("asm/nonmatchings/4E530", MBEffSlotScaleSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBEffSlotKill);

INCLUDE_ASM("asm/nonmatchings/4E530", MBTexAnimSlotInit);

INCLUDE_ASM("asm/nonmatchings/4E530", MBTexAnimSlotKill);

INCLUDE_ASM("asm/nonmatchings/4E530", MBTexAnimSlotKillAll);

INCLUDE_ASM("asm/nonmatchings/4E530", MBTexAnimSlotCreate);

INCLUDE_ASM("asm/nonmatchings/4E530", sMBCameraPosMoveMain);

INCLUDE_ASM("asm/nonmatchings/4E530", MBCameraPosMoveStart);

INCLUDE_ASM("asm/nonmatchings/4E530", MBCameraPosMoveFast);

INCLUDE_ASM("asm/nonmatchings/4E530", MBPlayerRankGet);

INCLUDE_ASM("asm/nonmatchings/4E530", sMBPlayerScoreGet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBPlayerButtonWait);

INCLUDE_ASM("asm/nonmatchings/4E530", MBMusicPauseFadeDown);

INCLUDE_ASM("asm/nonmatchings/4E530", MBMusicPauseFadeUp);

INCLUDE_ASM("asm/nonmatchings/4E530", MBRand);

INCLUDE_ASM("asm/nonmatchings/4E530", MBWipeSprCreate);

INCLUDE_ASM("asm/nonmatchings/4E530", MBWipeSprKill);

INCLUDE_ASM("asm/nonmatchings/4E530", MBMovieSprDispOff);

INCLUDE_ASM("asm/nonmatchings/4E530", MBMovieSprDispOn);

INCLUDE_ASM("asm/nonmatchings/4E530", MBPlayerVibrateSet);

INCLUDE_ASM("asm/nonmatchings/4E530", MBBoardBackCreate);
