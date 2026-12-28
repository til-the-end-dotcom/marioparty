// The unused tongue minigame: the stage and the partners on the right side.
#include "common.h"
#include "UnusedMinigame1.h"

Vec unusedMinigame1_PartnerPos[] = {
    { 422.5f, 298.7f, -45.0f },
    { 422.5f, 298.7f, 155.0f },
    { 422.5f, 298.7f, 355.0f },
    { 422.5f, 298.7f, 555.0f },
};

PartnerFiles unusedMinigame1_PartnerFiles[] = { // the textures of a partner in each color
    { 0x1A0027, 0x1A0028, 0x1A0015, 0x1A0029, 0x1A002A, 0x1A002B },
    { 0x1A0010, 0x1A0011, 0x1A0015, 0x1A0012, 0x1A0013, 0x1A0014 },
    { 0x1A0021, 0x1A0022, 0x1A0026, 0x1A0023, 0x1A0024, 0x1A0025 },
    { 0x1A001B, 0x1A001C, 0x1A0020, 0x1A001D, 0x1A001E, 0x1A001F },
    { 0x1A0016, 0x1A0017, 0x1A0015, 0x1A0018, 0x1A0019, 0x1A001A },
};

// Adds the stage and the four partners.
void unusedMinigame1_StageCreate(void) {
    s32 i;

    unusedMinigame1_PartnerColorNo = 0;
    unusedMinigame1_PartnerShadowModel = -1;
    unusedMinigame1_EffSoundPlayer = -1;
    unusedMinigame1_FallSoundPlayer = -1;
    unusedMinigame1_StageObj = omAddObj(4, 3, 0, -1, unusedMinigame1_StageInit);
    omSetStatBit(unusedMinigame1_StageObj, 0xA0);
    unusedMinigame1_EffSprGroup = InitSprite(0x1A000D);
    unusedMinigame1_PartnerNo = 0;
    for (i = 0; i < 4; i++) {
        unusedMinigame1_PartnerObjs[i] = omAddObj(8, 1, 8, -1, unusedMinigame1_PartnerInit);
    }
}

// Moves the texture of the stage.
void unusedMinigame1_StageMain(omObjData *obj) {
    unusedMinigame1_StageTexScroll += 1.5f;
    Hu3DModelObjTexScrollSet(unusedMinigame1_StageTexModel, 0, unusedMinigame1_StageTexScroll, unusedMinigame1_StageTexSize.w, unusedMinigame1_StageTexSize.h, (s32) "11_sita-11m_003", 1);
}

// Loads the stage.
void unusedMinigame1_StageInit(omObjData *obj) {
    u16 model2;
    u16 model3;

    obj->model[0] = ModelRead(0x1A0000, 0x289);
    model2 = ModelRead(0x1A0001, 0x289);
    obj->model[1] = model2;
    Hu3DModelPosSet(model2, 0.0f, 0.0f, -25.0f);
    Hu3DModelVtxBufferCopy(model2);
    model3 = ModelRead(0x1A0002, 0x289);
    obj->model[2] = model3;
    HuTexSizeGet((s8 *) "47mt002_IA44", &unusedMinigame1_StageTexSize);
    Hu3DModelVtxBufferCopy(model3);
    unusedMinigame1_StageTexModel = model3;
    unusedMinigame1_StageTexScroll = 0.0f;
    obj->func_ptr = unusedMinigame1_StageMain;
}

// Loads a partner with the color of its player.
void unusedMinigame1_PartnerInit(omObjData *obj) {
    Partner *work;
    PartnerFiles *row;
    Vec3f *pos;
    void *data;
    s16 model;
    s16 tex;
    s32 no;
    u8 chr;

    obj->data = HuMemAllocTag(0x30, 0x7918);
    memset(obj->data, 0, 0x30);
    work = obj->data;
    no = unusedMinigame1_PartnerNo;
    chr = 4;
    if ((s8) GwPlayer[no].character != 3) {
        chr = unusedMinigame1_ColorOrder[unusedMinigame1_PartnerColorNo];
    }
    pos = &unusedMinigame1_PartnerPos[no];
    model = LoadFormFile(0x1A0006, 0x289);
    obj->model[0] = model;
    omSetTra(obj, pos->x, pos->y, pos->z);
    omSetSca(obj, 1.5f, 1.5f, 1.5f);
    omSetRot(obj, CRot.x, 0.0f, 0.0f);
    HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
    Hu3DMotionAttrChange(model, 2, 2);
    MotionRead(obj, 0, 0x1A0006);
    MotionRead(obj, 1, 0x1A0007);
    MotionRead(obj, 2, 0x1A0008);
    MotionRead(obj, 3, 0x1A0009);
    row = &unusedMinigame1_PartnerFiles[chr];
    data = DataRead(row->body1);
    HmfAnimCreate(HmfModelData[model].hmf, data, 0, (s8 *) "body1_DEF");
    HuMemDirectFree(data);
    data = DataRead(row->body2);
    HmfAnimCreate(HmfModelData[model].hmf, data, 0, (s8 *) "body2_DEF");
    HuMemDirectFree(data);
    data = DataRead(row->arm);
    HmfAnimCreate(HmfModelData[model].hmf, data, 0, (s8 *) "arm_DEF");
    HuMemDirectFree(data);
    data = DataRead(row->face);
    tex = HmfAnimCreate(HmfModelData[model].hmf, data, 0, (s8 *) "face1_DEF");
    HuMemDirectFree(data);
    work->faceAnim = tex;
    if (unusedMinigame1_NoTearsAnim < 0) {
        data = DataRead(0x1A000F);
        tex = HmfAnimCreate(HmfModelData[model].hmf, data, 0, (s8 *) "namida_IA44");
        unusedMinigame1_NoTearsAnim = tex;
        HuMemDirectFree(data);
    } else {
        tex = HmfAnimLink((s32) HmfModelData[model].hmf, unusedMinigame1_NoTearsAnim, 0, (s32) "namida_IA44");
    }
    work->tearsAnim = tex;
    Hu3DModelRemakeStatic(model);
    obj->work[0] = no;
    obj->work[1] = chr;
    if (unusedMinigame1_PartnerShadowModel < 0) {
        model = ModelRead2(6, 0x289);
        unusedMinigame1_PartnerShadowModel = model;
    } else {
        model = Hu3DModelLink(unusedMinigame1_PartnerShadowModel);
    }
    obj->model[1] = model;
    MgModelVtxBufCopy(model);
    Hu3DModelPosSet(model, pos->x + 10.0f, pos->y, pos->z + -80.0f);
    work->flags = 1;
    work->sprite = InitEspriteSlot(unusedMinigame1_EffSprGroup, 0, 1);
    espDispOff(work->sprite);
    work->posX = pos->x;
    work->posY = pos->y;
    work->posZ = pos->z;
    work->groundY = pos->y;
    work->speedX = 0.0f;
    work->speedY = 0.0f;
    work->rotZ = 0.0f;
    unusedMinigame1_PartnerNo++;
    unusedMinigame1_PartnerColorNo++;
    obj->func_ptr = unusedMinigame1_PartnerMain;
}

// A partner that was hit by a tongue turns and falls.
void unusedMinigame1_PartnerFall(omObjData *obj) {
    Partner *work;

    work = obj->data;
    work->rotZ -= 10.0f;
    if (work->rotZ < -180.0f) {
        work->rotZ += 360.0f;
    }
    omSetRot(obj, 0.0f, 0.0f, work->rotZ);
    work->speedY -= 2.0f;
    work->posY += work->speedY;
    work->posX += work->speedX;
    omSetTra(obj, work->posX, work->posY, work->posZ);
    Hu3DModelPosSet(obj->model[1], work->posX + 10.0f, work->groundY, work->posZ + -80.0f);
    if (work->posY < -20.0f) {
        work->flags = (work->flags & 0xFFEF) | 8;
    }
}

// Moves the sprite above a partner that was reached exactly.
void unusedMinigame1_PartnerEffMain(omObjData *obj) {
    Vec vec;
    Partner *work2;
    s16 x;
    u8 count;

    work2 = obj->data;
    if (work2->effTimer == 0) {
        switch (work2->effStep) {
        case 0:
            work2->effTimer = 0x1E;
            unusedMinigame1_ScreenPosGet(0, (Vec3f *) work2, &vec);
            work2->spriteX = (s32) vec.x + 0x90;
            work2->spriteY = (s32) vec.y + 0x58;
            work2->speedX = 0.5f;
            work2->spriteAlpha = 0x80;
            espPriSet(work2->sprite, 0x8000);
            ShowBasicSprite(work2->sprite);
            work2->effStep = 1;
            if (unusedMinigame1_EffSoundPlayer < 0) {
                unusedMinigame1_EffSoundPlayer = obj->work[0];
            }
            if (unusedMinigame1_EffSoundPlayer == obj->work[0]) {
                PlaySound(0);
            }
            break;
        case 1:
            work2->effStep = 2;
            espDispOff(work2->sprite);
            work2->effTimer = 0xF;
            break;
        case 2:
            unusedMinigame1_ScreenPosGet(0, (Vec3f *) work2, &vec);
            work2->spriteX = (s32) vec.x + 0x90;
            work2->spriteY = (s32) vec.y + 0x58;
            work2->speedX = 0.5f;
            work2->spriteAlpha = 0x80;
            work2->effStep = 1;
            work2->effTimer = 0x1E;
            if (unusedMinigame1_EffSoundPlayer < 0) {
                unusedMinigame1_EffSoundPlayer = obj->work[0];
            }
            if (unusedMinigame1_EffSoundPlayer == obj->work[0]) {
                PlaySound(0);
            }
            ShowBasicSprite(work2->sprite);
            break;
        }
    }
    work2->effTimer--;
    if (work2->effStep != 2) {
        if (work2->effFrame < 6) {
            work2->speedX += 0.05f;
            work2->spriteAlpha -= 8;
            if (work2->spriteAlpha >= 0x101) {
                work2->spriteAlpha = 0;
            }
        } else if (work2->effFrame < 8) {
            work2->speedX -= 0.05f;
            work2->spriteAlpha += 4;
        } else {
            work2->effFrame = 0;
        }
        work2->effFrame++;
        count = work2->effCount;
        if (count & 1) {
            if (count & 0x10) {
                x = work2->spriteX + 1;
            } else {
                x = work2->spriteX - 1;
            }
            work2->spriteX = x;
        }
        work2->spriteY--;
        work2->effCount++;
        SetBasicSpriteSize(work2->sprite, work2->speedX, work2->speedX);
        SetBasicSpritePos(work2->sprite, work2->spriteX, work2->spriteY);
        espTPLvlSet(work2->sprite, work2->spriteAlpha);
    }
}

// Runs a partner every frame: it is hit when the tongue is too long, and is glad or cries at the end.
void unusedMinigame1_PartnerMain(omObjData *obj) {
    Partner *work;
    f32 *other;
    omObjData *yoshi;
    void *data;
    s32 file;
    s32 d;
    s16 no;
    u16 model;

    work = obj->data;
    other = unusedMinigame1_PlayerObjs[obj->work[0]]->data;
    if (work->flags != 0) {
        switch (mgPlayStat) {
        case 1:
            if (work->flags & 1) {
                if (work->flags & 0x10) {
                    unusedMinigame1_PartnerFall(obj);
                } else if (work->flags & 8) {
                    work->flags = 0;
                } else if (other[4] > 346.0f) {
                    if (unusedMinigame1_FallSoundPlayer < 0) {
                        unusedMinigame1_FallSoundPlayer = obj->work[0];
                    }
                    if (unusedMinigame1_FallSoundPlayer == obj->work[0]) {
                        PlaySound(0);
                    }
                    work->speedY = 30.0f;
                    work->speedX = 12.0f;
                    work->flags |= 0x10;
                    Hu3DModelScaleSet(obj->model[1], 0.8f, 1.0f, 0.8f);
                    no = obj->model[0];
                    Hu3DMotionCopy(no, obj->motion[3]);
                    file = unusedMinigame1_PartnerFiles[obj->work[1]].faceSad;
                    HmfAnimKill(work->faceAnim);
                    data = DataRead(file);
                    HmfAnimCreate(HmfModelData[no].hmf, data, 0, (s8 *) "face1_DEF");
                    HuMemDirectFree(data);
                    Hu3DModelRemakeStatic(no);
                }
            }
            break;
        case 2:
            if (work->flags & 0x10) {
                unusedMinigame1_PartnerFall(obj);
            } else if (work->flags & 2) {
                unusedMinigame1_PartnerEffMain(obj);
            } else {
                if (work->flags & 8) {
                    work->flags = 0;
                } else {
                    work->flags = 0;
                    model = obj->model[0];
                    d = 344.0f - other[4];
                    if (d < 2) {
                        Hu3DMotionCopy(model, obj->motion[2]);
                        yoshi = unusedMinigame1_PlayerObjs[obj->work[0]];
                        Hu3DModelHookSet(yoshi->model[5], obj->model[0], (s32) "machi-poly1");
                        Hu3DModelAttrChange(yoshi->model[5], 0x4000, 0x4000);
                        file = unusedMinigame1_PartnerFiles[obj->work[1]].faceGlad;
                        work->effStep = 0;
                        work->effTimer = 0;
                        work->flags = 2;
                    } else if (d > 40) {
                        Hu3DMotionCopy(model, obj->motion[1]);
                        HmfAnimKill(work->tearsAnim);
                        if (unusedMinigame1_TearsAnim < 0) {
                            data = DataRead(0x1A000E);
                            unusedMinigame1_TearsAnim = HmfAnimCreate(HmfModelData[(s16) model].hmf, data, 0, (s8 *) "namida_IA44");
                            HuMemDirectFree(data);
                        } else {
                            HmfAnimLink((s32) HmfModelData[(s16) model].hmf, unusedMinigame1_TearsAnim, 0, (s32) "namida_IA44");
                        }
                        file = unusedMinigame1_PartnerFiles[obj->work[1]].faceSad;
                    } else {
                        file = unusedMinigame1_PartnerFiles[obj->work[1]].faceGlad;
                    }
                    HmfAnimKill(work->faceAnim);
                    data = DataRead(file);
                    HmfAnimCreate(HmfModelData[(s16) model].hmf, data, 0, (s8 *) "face1_DEF");
                    HuMemDirectFree(data);
                    Hu3DModelRemakeStatic(model);
                }
            }
            break;
        default:
            if (work->flags & 2) {
                unusedMinigame1_PartnerEffMain(obj);
            }
            break;
        }
    }
}

const char unusedMinigame1_TongueTexName4[] = "c012t004_DEF";

const char unusedMinigame1_TongueTexName5[] = "c012t005_DEF";

const char unusedMinigame1_TongueTexName3[] = "c012t003_DEF";

const char unusedMinigame1_TongueTexName2[] = "c012t002_DEF";

const char unusedMinigame1_TongueTexName1[] = "c012t001_DEF";

// "c003_sita_DEF" is the first string of 1127C0.c. The original linker placed the rodata of that file
// on a 4 byte boundary, but ours needs 8, so the string is split: the "F" is at the start of 1127C0.c.
const char unusedMinigame1_TongueTexName0[12] = "c003_sita_DE";
