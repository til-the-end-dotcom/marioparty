// Slot Machine, a minigame for one player: loads the stage and the player.
#include "common.h"
#include "SlotMachine.h"

s32 slotMachine_IsIsland = 0;
s16 slotMachine_ModelFiles[] = { 1, 0, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 0, 0, 0, 0, 0 };

// Sets up the minigame.
void slotMachine_OvlEntry(void) {
    omObjData *obj;
    omObjData *newObj;
    s16 i;
    u16 temp_v1;
    u16 playerNum;
    u8 view;

    Hu3DAnimInit(0x32);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    mgPlayStat = 1;
    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    slotMachine_EndCount = 0;
    D_800FFCB0_SlotMachine = 0xE10;
    slotMachine_IsIsland = _CheckFlag(FLAG_ISLAND);
    for (i = 0; i < 4; i++) {
        slotMachine_Works[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    slotMachine_PlayerNo = i;
    MgAccelDiv = 15.0f;
    MgFriction = 0.5f;
    MgJumpSpeed = 1.47f;
    MgGravity = 0.15f;
    MgAirStickDiv = 7.0f;
    MgTurnDiv = 30.0f;
    MgStickSpeedDiv = 3.3333333f;
    MgSpeedMax = 18.0f;
    MgSpeedRun = 13.5f;
    MgSpeedWalk = 9.0f;
    MgSpeedSlow = 4.5f;
    MgSpeedStop = 0;
    MgFallTimeMax = 1.7f;
    mgAirSpeedScaleDef = 0.5f;
    MgFallSpeedStart = 0.147f;
    MgStageObjSet(0);
    MgFloorObjNum = 0;
    MgPlayerNum = 0;
    slotMachine_GameObj = omAddObj(1, 0, 0, -1, slotMachine_GameInit);
    obj = omAddObj(2, 0x14, 0, -1, slotMachine_StageInit);
    temp_v1 = MgFloorObjNum;
    MgFloorObjNum = temp_v1 + 1;
    MgFloorObjs[temp_v1] = obj;
    newObj = omAddObj(3, 0xA, 0x3C, -1, slotMachine_PlayerInit);
    playerNum = MgPlayerNum;
    MgPlayerNum = playerNum + 1;
    MgPlayerObjs[playerNum] = newObj;
    slotMachine_CameraInit();
    slotMachine_LightInit();
    osViBlack(1);
}

// Starts the main object.
void slotMachine_GameInit(omObjData *obj) {
    obj->func_ptr = slotMachine_GameMain;
    obj->work[0] = 0;
    obj->work[1] = 0x30;
}

// Leaves when the end counter is below zero.
void slotMachine_GameExit(void) {
    if (slotMachine_EndCount < 0) {
        slotMachine_MemFree();
        omOvlReturnEx(1);
    }
}

// Loads the machine, the curtains, the light and the number of turns left.
void slotMachine_StageInit(omObjData *obj) {
    PlayerWork *work;
    void *data;
    s16 i;

    obj->func_ptr = slotMachine_StageMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    omSetStatBit(obj, 0xA0);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->unk_00[4] = 1;
    work->unk_00[5] = 0;
    slotMachine_WorkCreate(obj);
    Hu3DLightWork.params[0].r = Hu3DLightWork.params[0].g = Hu3DLightWork.params[0].b = 0xFF;
    Hu3DLightWork.params[1].r = Hu3DLightWork.params[1].g = Hu3DLightWork.params[1].b = 0xFF;
    Hu3DLightWork.params[1].dirX = 1;
    Hu3DLightWork.params[1].dirY = 0x40;
    Hu3DLightWork.params[1].dirZ = 0x40;
    data = DataRead(0x140013);
    (*(s32 *) &slotMachine_BgAnim) = SprAnimRead(data);
    DataClose(data);
    (*(s32 *) &slotMachine_BgSpr) = SprCreate(1, 0);
    SprAnimSet((*(s32 *) &slotMachine_BgSpr), 0, *(s32 *) &slotMachine_BgAnim, 0);
    SprAttrSet((*(s32 *) &slotMachine_BgSpr), 0, 0x404000);
    SprScaleSet((*(s32 *) &slotMachine_BgSpr), 0, 45.0f, 1.0f);
    SprPosSet((*(s32 *) &slotMachine_BgSpr), 0, 0xA0, 0x78);
    data = DataRead(0x7E);
    (*(s32 *) &slotMachine_NumberAnim) = SprAnimRead(data);
    DataClose(data);
    (*(s32 *) &slotMachine_NumberSpr) = SprCreate(2, 0);
    for (i = 0; i < 2; i++) {
        SprAnimSet((*(s32 *) &slotMachine_NumberSpr), i, *(s32 *) &slotMachine_NumberAnim, 0);
        SprAttrSet((*(s32 *) &slotMachine_NumberSpr), i, 0x9000);
        SprScaleSet((*(s32 *) &slotMachine_NumberSpr), i, 1.0f, 1.0f);
        SprPosSet((*(s32 *) &slotMachine_NumberSpr), i, 0x116 - (i * 0x16), 0xC0);
        HuSprAnmModeSet((*(s32 *) &slotMachine_NumberSpr), i, 0);
    }
    for (i = 0; i < 14; i++) {
        obj->model[i] = ModelRead(slotMachine_ModelFiles[i] | 0x140000, 0xB9);
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    for (i = 14; i < 16; i++) {
        obj->model[i] = ModelRead(slotMachine_ModelFiles[i] | 0x140000, 0x419);
        obj->model[i + 2] = ModelRead(slotMachine_ModelFiles[i] | 0x140000, 0x419);
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[i + 2], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelScaleSet(obj->model[i + 2], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    obj->model[18] = ModelRead(slotMachine_ModelFiles[16] | 0x140000, 0xD9);
    obj->model[19] = ModelRead(slotMachine_ModelFiles[16] | 0x140000, 0xD9);
    MgObjBoxSet(obj, 1.0f, -450.0f, -1000.0f, 450.0f, 1000.0f);
    MgObjNoBounceSet(obj);
    slotMachine_ReelInit(obj->model[1]);
    Hu3DModelPosSet(obj->model[3], 0.0f, 280.0f, -70.0f);
    Hu3DModelScaleSet(obj->model[3], 1.2f, 1.2f, 1.0f);
    Hu3DModelPosSet(obj->model[5], 0.0f, 1.25f, 0.0f);
    Hu3DModelScaleSet(obj->model[5], 0.35f, 1.0f, 0.35f);
    Hu3DModelPosSet(obj->model[12], 0.0f, 0.0f, 50.0f);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    Hu3DModelAttrChange(obj->model[7], 4, 4);
    Hu3DModelAttrChange(obj->model[9], 4, 4);
    Hu3DModelAttrChange(obj->model[10], 4, 4);
    Hu3DModelAttrChange(obj->model[11], 4, 4);
    Hu3DModelVtxBufferCopy(obj->model[14]);
    Hu3DModelVtxBufferCopy(obj->model[16]);
    Hu3DModelAttrChange(obj->model[15], 4, 4);
    Hu3DModelAttrChange(obj->model[17], 4, 4);
    Hu3DModelVtxBlend(obj->model[14], obj->model[15], 0.0f);
    Hu3DModelVtxBlend(obj->model[16], obj->model[17], 0.0f);
    Hu3DModelRotSet(obj->model[14], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(obj->model[16], 500.0f, 0.0f, 300.0f);
    Hu3DModelPosSet(obj->model[14], -500.0f, 0.0f, 300.0f);
    Hu3DModelVtxBufferCopy(obj->model[18]);
    Hu3DModelVtxBufferCopy(obj->model[19]);
    Hu3DModelAttrChange(obj->model[18], 4, 4);
    Hu3DModelAttrChange(obj->model[19], 4, 4);
    Hu3DModelPosSet(obj->model[18], 400.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(obj->model[19], -400.0f, 0.0f, -450.0f);
    Hu3DModelScaleSet(obj->model[18], 1.0f, 1.375f, 1.0f);
    Hu3DModelScaleSet(obj->model[19], 1.0f, 1.375f, 1.0f);
    slotMachine_TexBrighten(obj->model[18], 1.5f);
}

// Makes the picture of a model stronger.
void slotMachine_TexBrighten(s32 modelId, f32 scale) {
    typedef struct { char unk_00[0x1A]; u8 w; u8 h; char unk_1C[8]; u8 *data; void *obj; char unk_2C[4]; } SlotMachine_Tex;
    SlotMachine_Tex *tex;
    void *obj;
    u8 *pixel;
    s32 i;
    u8 color;
    u8 alpha;

    obj = HmfModelData[modelId].hmf;
    for (i = 0; i < 0x80; i++) {
        if (((SlotMachine_Tex *) HuTexTbl)[i].obj == obj) {
            break;
        }
    }
    tex = &((SlotMachine_Tex *) HuTexTbl)[i];
    pixel = tex->data;
    for (i = 0; i < tex->w * tex->h; i++, pixel++) {
        color = *pixel >> 4;
        alpha = (*pixel & 0xF) * scale;
        if (alpha >= 0xF) {
            alpha = 0xF;
        }
        *pixel = alpha + (color << 4);
    }
}

// Loads the player.
void slotMachine_PlayerInit(omObjData *obj) {
    s32 winFiles[5] = { 15, 56, 57, 58, 59 };
    s32 loseFiles[5] = { 16, 60, 61, 62, 63 };
    SlotObjWork *objWork;
    PlayerWork *work;
    s32 modelFile;
    s32 file;
    u8 charNo;

    charNo = GwPlayer[slotMachine_PlayerNo].character;
    file = CharFileNoTbl[charNo].motionDir;
    modelFile = CharFileNoTbl[charNo].model[0];
    objWork = slotMachine_WorkCreate(obj);
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, file, modelFile, slotMachine_PlayerNo, 0x6D9, 0x2D9);
    obj->func_ptr = slotMachine_PlayerMain;
    work = obj->data;
    work->hitFunc = 0;
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    obj->model[6] = LoadFormFile(0x1B, 0x68D);
    obj->model[5] = LoadFormFile(0x1C, 0x68D);
    obj->model[7] = LoadFormFile(0x1E, 0x68D);
    obj->model[8] = LoadFormFile(0x1D, 0x68D);
    MgPlayerMotionRegisterData(obj, 0, file, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, file | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, file | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, file | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 9, file | 0xA, 1, 0x27);
    MgPlayerMotionRegister(obj, 0xB, file | 0xB, 1, 0);
    MgPlayerMotionRegister(obj, 0xD, file | winFiles[rand8() & 1], 1, 0x78);
    MgPlayerMotionRegister(obj, 0xE, file | loseFiles[1], 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x11, file | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, file | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x13, file | 0x1D, 2, 0);
    MgPlayerMotionRegisterData(obj, 0xA, file | 0x1E, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0x16, file | 0x24, 1, 0);
    MgPlayerMotionRegister(obj, 0x14, file | 0x5F, 2, 0);
    MgPlayerMotionRegister(obj, 3, file | 0x60, 1, 0);
    MgPlayerMotionRegister(obj, 4, file | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x15, file | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 0x1E, file | 0x63, 0, 0);
    MgPlayerMotionRegister(obj, 0x1F, file | 0x64, 0, 0);
    MgPlayerMotionRegister(obj, 0x20, file | 0x67, 0, 0);
    MgPlayerMotionRegister(obj, 0x21, file | 0x68, 2, 0);
    MgPlayerMotionRegister(obj, 0x22, file | 0x69, 2, 0);
    switch ((u32) file >> 16) {
    case 4:
        MgPlayerMotionRegister(obj, 0x23, file | 0x24, 1, 0);
        break;
    case 5:
        MgPlayerMotionRegister(obj, 0x23, file | 0x28, 1, 0);
        objWork->unk58[3] = -90;
        work->height = 220.0f;
        break;
    case 1:
    case 2:
        MgPlayerMotionRegister(obj, 0x23, file | 0x24, 1, 0);
        break;
    case 3:
    case 6:
        MgPlayerMotionRegister(obj, 0x23, file | 0x5F, 1, 0);
        break;
    }
    obj->trans.x = -400.0f;
    obj->trans.y = 1400.0f;
    obj->trans.z = -350.0f;
    objWork->pos.x = obj->trans.x;
    objWork->pos.y = obj->trans.y;
    objWork->pos.z = obj->trans.z;
    MgPlayerHitFlagSet((s32) obj, 0, 2);
}
