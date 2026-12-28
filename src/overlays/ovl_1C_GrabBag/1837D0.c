// Grab Bag, a battle minigame for four players: start, clock, result and the mushrooms that fly from bag to bag.
// Each player carries the own coins as mushrooms in a bag. Who grabs another player from behind with B, and presses the button fast enough, steals
// one mushroom or a golden one, which counts as five.
// After 60 seconds each player wins or loses the difference in coins. Mario Party 2 has it as ovl_07_GrabBag.
#include "GrabBag.h"

u8 grabBag_IsMusicStarted = 0;
u32 grabBag_IntroTime = 0; // frames before the start, two per call
s32 grabBag_OutroTime = 0; // frames after the end, two per call
s32 grabBag_PlayTime = 0;
s32 grabBag_FadeTime = 0;
s32 grabBag_EndTimer = 0;
u8 grabBag_ItemFiles[] = { 33, 55, 35, 33, 55, 35, 0, 0 };
s32 grabBag_ItemCount = 0;

// Starts the minigame and adds its objects.
void grabBag_OvlEntry(void) {
    Hu3DAnimInit(0x10);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x10);
    omInitObjMan(0x14, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    MgPlayStatInitSet();
    Center.x = -10.0f;
    Center.y = 0.0f;
    Center.z = -105.0f;
    CRot.x = -36.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1880.0f;
    grabBag_CameraInit();
    grabBag_StageCreate();
    grabBag_DoNothing();
    grabBag_ItemCreate();
    grabBag_PlayerCreate();
    Hu3DBGColorSet(0, 0, 0);
    SetFadeInTypeAndTime(0, 0x10);
}

// Sets up the view and the lens of the camera.
void grabBag_CameraInit(void) {
    s16 view;

    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(view, 30.0f, 80.0f, 8000.0f);
}

// Has no code in it.
void grabBag_DoNothing(void) {
}

// Shows the texts, counts the time down and starts the music of the result.
void grabBag_TimeUpdate(omObjData *obj, s32 time) {
    s32 timeLeft;

    timeLeft = 0x708;
    switch (mgPlayStat) {
    case 0:
        if (time == 0xF0) {
            GMesCreate(0);
            if (GMesStatAllGet() != 0) {
                GMesStatAllGet();
                return;
            }
        } else {
            if ((u32) time >= 0x168) {
                MgPlayStatGameSet();
                return;
            }
            return;
        }
        break;
    case 1:
        if (time == 0) {
            GMesCreate(8, 0x3C, 0xA0, 0x20);
            if (GMesStatAllGet() != 0) {
                GMesStatAllGet();
            }
        }
        if (((omPauseChk()) + omAllPauseF) == 0) {
            timeLeft = 0x708 - time;
        }
        if (timeLeft == 0) {
            GMesTimerEnd();
            HuAudSeqFadeOut(0x28);
            MgPlayStatFinishSet();
            return;
        }
        GMesTimerValueSet((u32) timeLeft / 30);
        return;
    case 2:
        if (time == 0) {
            MgSeStopAll();
            GMesTimerEnd();
            GMesCreate(2);
            return;
        }
        if (((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) && (grabBag_IsMusicStarted == 0) && (_CheckFlag(FLAG_ISLAND) == 0)) {
            switch (grabBag_Result) {
            case 0:
                PlayMusic(0x32);
                break;
            case 1:
                PlayMusic(0x3C);
                break;
            case 2:
                PlayMusic(0x35);
                break;
            }
            grabBag_IsMusicStarted = 1;
        }
        break;
    }
}

// The rules: start, 60 seconds of play, result and end.
void grabBag_Main(omObjData *obj) {
    MgPlayStatUpdate();
    switch (mgPlayStat) {
    case 0:
        if (grabBag_IntroTime >= 0x169) {
            MgPlayStatGameSet();
        }
        grabBag_TimeUpdate(obj, grabBag_IntroTime);
        grabBag_IntroTime += 2;
        return;
    case 1:
        grabBag_TimeUpdate(obj, grabBag_PlayTime);
        if (((omPauseChk()) + omAllPauseF) == 0) {
            grabBag_PlayTime++;
            return;
        }
        return;
    case 2:
        if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
            grabBag_EndTimer++;
        }
        if (grabBag_EndTimer == 0x1E) {
            if (_CheckFlag(FLAG_ISLAND) != 0) {
                InitFadeOut(0, 0x14);
                MgPlayStatExitSet();
            }
        }
        if (((grabBag_EndTimer == 0x69) && (grabBag_Result == 0)) || ((grabBag_EndTimer == 0x78) && (grabBag_Result == 1)) || ((grabBag_EndTimer == 0x5A) && (grabBag_Result == 2))) {
            InitFadeOut(0, 0x14);
            MgPlayStatExitSet();
        }
        grabBag_TimeUpdate(obj, grabBag_OutroTime);
        grabBag_OutroTime += 2;
        return;
    case 3:
        if (WipeStatGet() == 0) {
            omOvlReturnEx(1);
        }
        grabBag_FadeTime += 2;
        break;
    }
}

// Adds the mushrooms that fly from bag to bag.
void grabBag_ItemCreate(void) {
    s32 i;

    MgObjNum = 0;
    for (i = 0; i < ARRAY_COUNT(MgObjs); i++) {
        MgObjs[MgObjNum++] = omAddObj(3, 2, 0, -1, grabBag_ItemInit);
    }
}

// Loads a flying mushroom.
void grabBag_ItemInit(omObjData *obj) {
    ItemInitWork *work;
    s32 no;

    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.z = 2.0f;
    obj->scale.y = 2.0f;
    obj->scale.x = 2.0f;
    obj->func_ptr = grabBag_ItemMain;
    obj->data = HuMemAllocTag(0x70, 0x7918);
    memset(obj->data, 0, 0x70);
    work = obj->data;
    no = grabBag_ItemCount;
    grabBag_ItemCount = no + 1;
    MgObjSpriteModelSet((s32) obj, grabBag_ItemFiles[no], 0x28D, 8);
    MgObjSpriteModelAdd(obj, 1, 0x2A, 0x28D, 8);
    work->unk_60 = 0;
    work->timer = 0;
    work->rotY = 0.0f;
    work->unk_54 = 0;
    work->unk_44 = 0.1f;
    work->radius = 30.0f;
    work->height = 500.0f;
    work->speed = MgSpeedWalk;
    work->velY = 0.0f;
    work->unk_52 = grabBag_ItemCount % 3;
    work->unk_4C = 0.5f;
    work->flags = 0;
    work->holdSpeedScale = 0.5f;
    work->to = 0;
    work->from = 0;
    work->type = -1;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], 4.0f, 4.0f, 4.0f);
    HmfSprColorSet(work->sprite, 0xFF, 0xFF, 0xBE);
}

// Moves a stolen mushroom in an arc to the thief.
void grabBag_ItemMain(omObjData *obj) {
    f32 dx;
    f32 dz;
    f32 speed;
    HmfModel *model;

    grabBag_Item = obj->data;
    model = &HmfModelData[obj->model[0]];
    if (model->attr & 4) {
        grabBag_Item->base.timer = 0;
        grabBag_Item->base.rotY = 0.0f;
        grabBag_Item->base.unk44 = 0.1f;
        grabBag_Item->base.radius = 30.0f;
        grabBag_Item->base.height = 500.0f;
        grabBag_Item->base.speed = MgSpeedWalk;
        grabBag_Item->base.velY = 0.0f;
        grabBag_Item->base.unk4C = 0.5f;
        grabBag_Item->base.flags = 0;
        grabBag_Item->base.holdSpeedScale = 0.5f;
        grabBag_Item->from = grabBag_Item->to = -1;
        grabBag_Item->type = -1;
        return;
    }
    if (MgPlayerObjs[grabBag_Item->to] == NULL) {
        return;
    }
    grabBag_Item->base.timer++;
    HmfSprFrameSet(grabBag_Item->base.sprites[1], grabBag_Item->base.timer % 8);
    dx = obj->trans.x - MgPlayerObjs[grabBag_Item->to]->trans.x;
    dz = obj->trans.z - MgPlayerObjs[grabBag_Item->to]->trans.z;
    if (dx > MgSpeedWalk) {
        obj->trans.x -= MgSpeedWalk;
    } else if (dx < -MgSpeedWalk) {
        obj->trans.x += MgSpeedWalk;
    }
    if (dz > MgSpeedWalk) {
        obj->trans.z -= MgSpeedWalk;
    } else if (dz < -MgSpeedWalk) {
        obj->trans.z += MgSpeedWalk;
    }
    speed = grabBag_Item->base.velY;
    if (speed > 0.9f) {
        speed = 0.9f;
    } else if (speed < -0.9f) {
        speed = -0.9f;
    }
    if (grabBag_Item->base.timer < 15) {
        obj->trans.y += speed * speed * 35.0f;
        grabBag_Item->base.velY += 0.3f;
    } else {
        obj->trans.y -= speed * speed * 35.0f;
        grabBag_Item->base.velY -= 0.1f;
        if (obj->trans.y < 20.0f) {
            obj->trans.y = 20.0f;
        }
    }
    if (grabBag_Item->base.timer > 20) {
        if (grabBag_Item->type == 0) {
            PlaySound(0xFC);
        } else if (grabBag_Item->type == 1) {
            PlaySound(0x109);
        }
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        grabBag_Item->base.timer = 0;
        grabBag_Item->from = grabBag_Item->to = -1;
        grabBag_Item->type = -1;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 24.0f, obj->trans.z);
}
