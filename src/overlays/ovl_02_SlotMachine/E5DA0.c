// Slot Machine: the reels and the pictures that fly out of them.
// The counterpart in Mario Party 2 is Bowser Slots (ovl_01).
#include "common.h"
#include "SlotMachine.h"

f32 slotMachine_SymbolAngles[] = { 45.0f, 90.0f, 135.0f, 180.0f, 225.0f, 270.0f, 315.0f, 360.0f };

ReelRow slotMachine_ReelSymbols[] = {
    { { 3.0f, 7.0f, 5.0f, 1.0f, 4.0f, 2.0f, 6.0f, 4.0f } },
    { { 7.0f, 4.0f, 3.0f, 6.0f, 1.0f, 5.0f, 2.0f, 4.0f } },
    { { 6.0f, 5.0f, 7.0f, 1.0f, 2.0f, 4.0f, 3.0f, 4.0f } },
};

u8 slotMachine_DeckSymbols[][10] = {
    { 1, 2, 2, 3, 4, 4, 5, 6, 6, 7 },
};

u8 slotMachine_ReelWaits[][3] = {
    { 0 },
    { 0, 4, 8 },
    { 0, 8, 16 },
    { 0, 16, 32 },
};

Vec slotMachine_ReelPos1 = { -130.0f, 420.0f, -100.0f };
Vec slotMachine_ReelPos2 = { 0.0f, 420.0f, -100.0f };
Vec slotMachine_ReelPos3 = { 130.0f, 420.0f, -100.0f };

SlotItemSprite slotMachine_ItemSprites[] = {
    { 2, 2, 0, 0 },
    { 2, 2, 0, 1 },
    { 2, 3, 0, 2 },
    { 2, 4, 0, 3 },
    { 2, 3, 0, 4 },
    { 3, 2, 0, 5 },
    { 1, 1, 0, 6 },
    { 1, 1, 0, 7 },
};

SlotAppearParam slotMachine_AppearParams[] = {
    { 3, 0, 40, 40 },
    { 6, 0, 60, 60 },
    { 3, 0, 0, 0 },
    { 3, 0, 0, 80 },
};

SlotAppearPos slotMachine_AppearPos[][3] = {
    {
        { -10, -3 },
        { 0, -3 },
        { 10, -3 },
    },
    {
        { -10, -3 },
        { 0, -3 },
        { 10, -3 },
    },
    {
        { 127, 0 },
        { 0, 0 },
        { 0, 0 },
    },
    {
        { 127, 0 },
        { 0, 0 },
        { 0, 0 },
    },
    { 0 },
    { 0 },
};

// Sets the reels to random places and mixes the list of pictures.
void slotMachine_ReelInit(s32 modelId) {
    char names[3][8] = { "r1", "r2", "r3" };
    SlotReelWork *reel;
    s32 i;
    s32 no;
    u8 symbol;

    slotMachine_ReelModel = modelId;
    slotMachine_Symbol = slotMachine_ReachSymbol = -1;
    slotMachine_ReelState = 0;
    D_800FFC92_SlotMachine = 0;
    reel = slotMachine_Reels;
    for (i = 0; i < 3; i++, reel++) {
        reel->state = 0;
        reel->unk01[2] = reel->unk01[0] = ((rand8() << 8) | rand8()) >> 13;
        reel->unk01[1] = slotMachine_SymbolGet(i, (u8) reel->unk01[0]);
        reel->wait = 0;
        reel->rot = slotMachine_SymbolAngleGet((u8) reel->unk01[0]);
        ((s32 *) reel)[3] = 0;
        reel->speed = reel->accel = reel->maxSpeed = 0.0f;
        reel->obj = Hu3DModelObjGroupGet(slotMachine_ReelModel, names[i]);
    }
    for (i = 0; i < 10; i++) {
        (slotMachine_Deck)[i] = ((u8 *) slotMachine_DeckSymbols)[i % 10];
    }
    for (i = 0; i < 10; i++) {
        no = (((rand8() << 8) | rand8()) * 10) >> 16;
        symbol = (slotMachine_Deck)[no];
        (slotMachine_Deck)[no] = (slotMachine_Deck)[i];
        (slotMachine_Deck)[i] = symbol;
    }
    slotMachine_DeckNo = 0;
    slotMachine_ReelSound = -1;
    slotMachine_SpriteInit();
}

// Runs the reels. Returns 0: still, 1: starting, 2: turning, 3: turning with two equal, 4: just stopped.
s32 slotMachine_ReelMain(void) {
    s16 first;
    s16 i;
    u16 prev;
    s16 ret;

    prev = slotMachine_ReelState;
    slotMachine_ReelUpdate();
    ret = slotMachine_ReelState;
    if (slotMachine_ReelState == 0) if (prev != 0) {
        ret = 4;
        first = slotMachine_SymbolGet(0, (u8) slotMachine_Reels[0].unk01[0]);
        for (i = 1; i < 3; i++) {
            if (first != slotMachine_SymbolGet(i, (u8) slotMachine_Reels[i].unk01[0])) {
                break;
            }
        }
        if (i == 3) {
            slotMachine_Symbol = first;
        } else {
            slotMachine_Symbol = -1;
        }
        if (slotMachine_ReelSound >= 0) {
            HuAudFXStop(slotMachine_ReelSound);
            slotMachine_ReelSound = -1;
        }
    }
    slotMachine_SymbolSpriteMain();
    return ret;
}

// Starts the reels.
void slotMachine_ReelStart(void) {
    SlotReelWork *reel;
    s32 i;
    u16 deckNo;
    u8 rnd;
    s32 row;

    if (slotMachine_ReelState == 0) {
        slotMachine_ReelState = 1;
        deckNo = slotMachine_DeckNo;
        slotMachine_DeckNo = deckNo + 1;
        slotMachine_Symbol = slotMachine_Deck[(s16) deckNo];
        if (slotMachine_DeckNo >= 0xA) {
            slotMachine_DeckNo = 0;
        }
        slotMachine_Symbol = -1;
        i = 0;
        rnd = rand8();
        rand8();
        row = rnd >> 6;
        reel = slotMachine_Reels;
        do {
            reel->unk01[2] = slotMachine_SymbolFind(i, slotMachine_Symbol);
            reel->rot = slotMachine_SymbolAngleGet((u8) reel->unk01[0]);
            ((s32 *) reel)[4] = 0;
            reel->maxSpeed = 9.0f;
            reel->accel = ((s32) ((((rand8() << 8) | (rand8())) * 25U >> 0xF) + 0x32) * 0.01 * reel->maxSpeed * 0.2);
            reel->state = 1;
            reel->wait = slotMachine_ReelWaits[row][i];
            i++;
            reel++;
        } while (i < 3);
        if (slotMachine_ReelSound < 0) {
            slotMachine_ReelSound = HuAudFXPlayPlayerChecked(0x1D4, 3);
        }
    }
}

// Stops the next reel.
void slotMachine_ReelStop(void) {
    s32 i;

    if (slotMachine_ReelState == 2 || slotMachine_ReelState == 3) {
        for (i = 0; i < 3; i++) {
            if (slotMachine_Reels[i].state == 1) {
                slotMachine_Reels[i].state = 2;
                slotMachine_Reels[i].wait = -1;
                slotMachine_Reels[i].accel = -(slotMachine_Reels[i].maxSpeed * 0.2);
                break;
            }
        }
    }
}

// Returns the picture of three equal reels, or -1.
s32 slotMachine_ResultGet(void) {
    if (slotMachine_ReelState == 0) {
        return slotMachine_Symbol;
    } else {
        return -1;
    }
}

// Computer: returns how long to wait until the wanted picture comes.
s32 slotMachine_ComWaitGet(void) {
    s32 i;
    s32 symbol;
    s16 time;
    s32 found;

    found = 0;
    if (slotMachine_ReelState == 2 || slotMachine_ReelState == 3) {
        symbol = 0;
        time = 0;
        for (i = 0; i < 3; i++) {
            if (slotMachine_Reels[i].state == 0) {
                found = 1;
                symbol = slotMachine_Symbol;
            } else if ((slotMachine_Reels[i].state == 1) & (found != 0)) {
                time = ((slotMachine_SymbolAngleGet(slotMachine_SymbolFind(i, symbol)) + 360.0) - slotMachine_Reels[i].rot) / slotMachine_Reels[i].speed;
                break;
            }
        }
        if (found != 0) {
            return time;
        }
    }
    return 0;
}

// Returns the angle of a place on a reel.
f32 slotMachine_SymbolAngleGet(s16 no) {
    return slotMachine_SymbolAngles[no];
}

// Returns the place on a reel at an angle.
s32 slotMachine_AngleNoGet(f32 angle) {
    s16 i;

    for (i = 0; i < 8; i++) {
        if (angle <= slotMachine_SymbolAngles[i]) {
            return i;
        }
    }
    return 0;
}

// Returns the place on a reel before the nearest one at an angle.
s32 slotMachine_AngleNearNoGet(f32 angle) {
    s16 i;

    for (i = 0; i < 8; i++) {
        if (i == 0) {
            if (angle <= (f32) (slotMachine_SymbolAngles[i] * 0.5)) {
                return 7;
            }
        } else if (angle <= (f32) (((slotMachine_SymbolAngles[i] - slotMachine_SymbolAngles[i - 1]) * 0.5) + slotMachine_SymbolAngles[i - 1])) {
            return (s16) (i - 1);
        }
    }
    return 7;
}

// Returns the picture at a place on a reel.
s16 slotMachine_SymbolGet(s16 reelNo, s16 no) {
    return (slotMachine_ReelSymbols + reelNo)->symbols[no];
}

// Returns the place of a picture on a reel.
s32 slotMachine_SymbolFind(s16 reelNo, s16 symbol) {
    s16 i;
    u8 random;

    for (i = 0; i < 8; i++) {
        if (symbol == (slotMachine_ReelSymbols + reelNo)->symbols[i]) {
            return i;
        }
    }
    random = rand8();
    rand8();
    return random >> 5;
}

// Builds the matrix of an object.
void slotMachine_ObjMtxSet(HmfNodeData *obj) {
    f32 x = obj->mtx[3][0];
    f32 y = obj->mtx[3][1];
    f32 z = obj->mtx[3][2];

    HuMtxIdentF(obj->mtx);
    obj->mtx[3][0] = x;
    obj->mtx[3][1] = y;
    obj->mtx[3][2] = z;
    MtxRotate(obj->mtx, obj->rot.x, obj->rot.y, obj->rot.z);
    MtxScale(obj->mtx, obj->scale.x, obj->scale.y, obj->scale.z);
}

// Position on the screen of a point in the world.
void slotMachine_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos) {
    HuCamera *camera = &gCameraList[camNo];
    f32 view[3];
    f32 mtx[4][4];
    f32 rate;
    f32 depth;

    HuGuLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x,
                  camera->up.y, camera->up.z);
    slotMachine_MtxVecApply(mtx, pos->x, pos->y, pos->z, view);
    rate = sindf(camera->fov * 0.5);
    rate /= cosdf(camera->fov * 0.5);
    depth = rate * view[2];
    if (depth < 0.0f) {
        depth = -depth;
    }
    screenPos[0] = camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * view[0] / depth * 0.75;
    screenPos[1] = camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -view[1] / depth;
}

// Applies a matrix to a point.
void slotMachine_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

// Turns the reels and stops them on a picture.
void slotMachine_ReelUpdate(void) {
    SlotMachine_ReelWork *reel;
    s32 i;
    s32 j;
    s16 no;
    s16 n;
    s16 startNum;
    s16 stopNum;
    s16 sameNum;
    s16 last;
    f32 drawRot;

    startNum = 0;
    stopNum = 0;
    n = 0;
    for (reel = ((SlotMachine_ReelWork *) slotMachine_Reels), i = 0; i < 3; reel++, i++) {
        switch (reel->state) {
        case 0:
            reel->speed = 0.0f;
            stopNum++;
            break;
        case 1:
            if (reel->wait != 0) {
                reel->wait--;
            } else {
                reel->speed += reel->accel;
            }
            if (reel->speed >= reel->max) {
                reel->speed = reel->max;
            } else {
                startNum++;
            }
            reel->rot += reel->speed;
            reel->rot = (reel->rot >= 360.0) ? reel->rot - 360.0 : reel->rot;
            reel->rot = (reel->rot < 0.0) ? reel->rot + 360.0 : reel->rot;
            break;
        case 2:
            if (reel->wait < 0) {
                n = 0;
                if (slotMachine_Symbol >= 0) {
                    no = ((u16 (*)(f32)) slotMachine_AngleNearNoGet)(reel->rot);
                    for (n = (no == (s16) slotMachine_AngleNoGet(reel->rot)) ? 0 : -1; n < 2; n++) {
                        if (slotMachine_Symbol == slotMachine_SymbolGet(i, no)) {
                            break;
                        }
                        no++;
                        no = (no < 8) ? no : 0;
                    }
                    if (n < 2) {
                        reel->stopNo = no;
                        if (n < 0) {
                            n = 0;
                            reel->no = no;
                        }
                    } else {
                        n = 0;
                    }
                }
                reel->wait = n;
            }
            if (reel->wait == 0) {
                reel->stopNo = reel->no;
            }
            if (reel->stopNo == reel->no) {
                reel->wait = 0;
            }
            reel->rot += reel->speed;
            reel->rot = (reel->rot >= 360.0) ? reel->rot - 360.0 : reel->rot;
            reel->rot = (reel->rot < 0.0) ? reel->rot + 360.0 : reel->rot;
            n = ((u16 (*)(f32)) slotMachine_AngleNoGet)(reel->rot);
            if (n != reel->no) {
                if (reel->wait != 0) {
                    reel->wait--;
                } else {
                    reel->rot = slotMachine_SymbolAngleGet(reel->no);
                    reel->state = 0;
                    reel->accel = reel->speed = 0.0f;
                    PlaySound(0x1D5);
                    slotMachine_Symbol = slotMachine_SymbolGet(i, slotMachine_AngleNoGet(reel->rot));
                    stopNum++;
                    if (slotMachine_SymbolGet(0, (u8) slotMachine_Reels[0].unk01[0]) == slotMachine_SymbolGet(i, reel->no)) {
                        if (slotMachine_Symbol >= 6) {
                            for (j = i + 1; j < 3; j++) {
                                slotMachine_Reels[j].maxSpeed *= 1.2;
                            }
                        }
                    }
                }
            }
            break;
        }
        reel->no = slotMachine_AngleNoGet(reel->rot);
        reel->kind = slotMachine_SymbolGet(i, reel->no);
        drawRot = (f32) (reel->rot + -5.0 + reel->ofs) + 0.0f;
        drawRot = (drawRot >= 360.0) ? drawRot - 360.0 : drawRot;
        drawRot = (drawRot < 0.0) ? drawRot + 360.0 : drawRot;
        reel->obj->rot.x = drawRot;
        slotMachine_ObjMtxSet(reel->obj);
    }
    slotMachine_ReachSymbol = -1;
    if (startNum != 0) {
        slotMachine_ReelState = 1;
    } else if (stopNum == 3) {
        slotMachine_ReelState = 0;
    } else {
        slotMachine_ReelState = 2;
        if (stopNum == 2) {
            sameNum = 0;
            last = -1;
            for (i = 0; i < 3; i++) {
                if (slotMachine_Reels[i].state == 0) {
                    n = slotMachine_SymbolGet(i, (u8) slotMachine_Reels[i].unk01[0]);
                    if ((last >= 0) & (n != last)) {
                        break;
                    }
                    sameNum++;
                    last = n;
                }
            }
            if (sameNum == stopNum) {
                slotMachine_ReelState = 3;
                slotMachine_ReachSymbol = n;
            }
        }
    }
}

// Creates the pictures of the item on the screen.
void slotMachine_SpriteInit(void) {
    SlotSprite *sprite;
    void *data;
    s32 i;

    data = DataRead(0x140015);
    slotMachine_SpriteAnim = SprAnimRead(data);
    DataClose(data);
    slotMachine_SpriteGrp = SprCreate(SLOT_SPRITE_NUM, 0);
    sprite = slotMachine_Sprites;
    for (i = 0; i < SLOT_SPRITE_NUM; i++, sprite++) {
        sprite->flags = 0;
        sprite->bank = 0;
        sprite->kind = 0;
        sprite->state = 0;
        sprite->unk04 = sprite->unk08 = sprite->unk0C = 0.0f;
        sprite->x = sprite->y = 0.0f;
        sprite->scaleX = sprite->scaleY = 1.0f;
        sprite->rot = 0.0f;
        sprite->alpha = 1.0f;
        sprite->fromX = sprite->fromY = sprite->fromScaleX = sprite->fromScaleY = 0.0f;
        sprite->symbol = 0;
        sprite->timer = sprite->step = 0;
        sprite->delay = sprite->isStarted = sprite->unk42 = sprite->unk44 = 0;
        SprAnimSet(slotMachine_SpriteGrp, i, slotMachine_SpriteAnim, 0);
        SprPosSet(slotMachine_SpriteGrp, i, 160, 120);
        SprScaleSet(slotMachine_SpriteGrp, i, 1.0f, 1.0f);
        HuSprAlphaSet(slotMachine_SpriteGrp, i, 0x100);
        SprAttrSet(slotMachine_SpriteGrp, i, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        HuSprAnmModeSet(slotMachine_SpriteGrp, i, HUSPR_ANM_STOP);
    }
    slotMachine_LastReelState = slotMachine_ReelState;
    slotMachine_ReachSymbol = slotMachine_WonSymbol = -1;
    slotMachine_IsSymbolShown = slotMachine_BurstTimer = 0;
    slotMachine_IsSymbolGone = 0;
    slotMachine_SymbolTimer = -1;
}

// Updates the pictures of the item on the screen.
void slotMachine_SpriteUpdate(void) {
    SlotSprite *sprite = slotMachine_Sprites;
    s32 i;

    for (i = 0; i < SLOT_SPRITE_NUM; i++, sprite++) {
        if ((sprite->flags & 0xC0) == 0xC0) {
            SprAttrReset(slotMachine_SpriteGrp, i, HUSPR_ATTR_DISPOFF);
            SprBankSet(slotMachine_SpriteGrp, i, sprite->bank);
            SprPosSet(slotMachine_SpriteGrp, i, sprite->x + 160.0f, sprite->y + 120.0f);
            SprScaleSet(slotMachine_SpriteGrp, i, sprite->scaleX, sprite->scaleY);
            HuSprAlphaSet(slotMachine_SpriteGrp, i, (s32)(sprite->alpha * 256.0f));
            SprRotSet(slotMachine_SpriteGrp, i, sprite->rot);
        } else {
            SprAttrSet(slotMachine_SpriteGrp, i, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Shows the item in front of the reels: when two reels are equal, and when it was won.
void slotMachine_SymbolSpriteMain(void) {
    f32 pos[3][2];
    SlotSprite *sprite;
    SlotSprite *cur;
    SlotAppearPos *appearPos;
    SlotAppearPos (*table)[3];
    s32 row;
    f32 alpha;
    s16 isNew;
    s16 kind;
    s16 symbol;
    s32 bank;
    s32 no;
    s32 i;

    slotMachine_ScreenPosGet(0, &slotMachine_ReelPos1, pos[0]);
    slotMachine_ScreenPosGet(0, &slotMachine_ReelPos2, pos[1]);
    slotMachine_ScreenPosGet(0, &slotMachine_ReelPos3, pos[2]);
    isNew = 0;
    if (slotMachine_ReelState != slotMachine_LastReelState) {
        slotMachine_LastReelState = slotMachine_ReelState;
        switch (slotMachine_ReelState) {
            case 3:
                slotMachine_IsSymbolGone = 0;
                break;
            case 1:
            case 2:
                slotMachine_IsSymbolShown = 0;
                break;
            case 0:
                if (slotMachine_Symbol < 0) {
                    slotMachine_IsSymbolGone = -1;
                } else {
                    if (slotMachine_IsSymbolShown == 0) {
                        slotMachine_ReachSymbol = slotMachine_Symbol;
                    }
                    slotMachine_WonSymbol = slotMachine_Symbol;
                    slotMachine_BurstTimer = 20;
                }
                break;
        }
    }
    if (slotMachine_ReachSymbol >= 0 && slotMachine_IsSymbolShown == 0) {
        symbol = slotMachine_ReachSymbol;
        kind = slotMachine_ItemSprites[symbol].kind;
        bank = slotMachine_ItemSprites[symbol].bank;
        sprite = slotMachine_Sprites;
        for (i = 0; i < slotMachine_AppearParams[kind].num; sprite++, i++) {
            no = i % 3;
            sprite->flags = 0xC0;
            sprite->kind = kind;
            sprite->bank = bank;
            sprite->state = SLOT_SPRITE_APPEAR;
            sprite->symbol = symbol;
            if (slotMachine_AppearPos[kind][0].x == SLOT_POS_FROM_MODEL) {
                sprite->fromX = sprite->x = pos[no][0];
                sprite->fromY = sprite->y = pos[no][1];
            } else {
                row = kind;
                table = slotMachine_AppearPos;
                appearPos = table[row];
                sprite->fromX = sprite->x = appearPos[no].x * 10.0;
                sprite->fromY = sprite->y = appearPos[no].y * 10.0;
            }
            sprite->alpha = slotMachine_AppearParams[kind].alpha * 0.1;
            sprite->fromScaleX = sprite->scaleX = slotMachine_AppearParams[kind].scaleX * 0.1;
            sprite->fromScaleY = sprite->scaleY = slotMachine_AppearParams[kind].scaleY * 0.1;
            sprite->rot = 0.0f;
            sprite->timer = sprite->step = 0;
            sprite->delay = sprite->isStarted = sprite->unk42 = sprite->unk44 = 0;
        }
        for (; i < SLOT_SPRITE_NUM; i++) {
            slotMachine_Sprites[i].flags = 0;
        }
        isNew = 1;
        slotMachine_SymbolTimer = -1;
        slotMachine_IsSymbolShown = 1;
        PlaySound(0x1D6);
    } else if (slotMachine_BurstTimer != 0) {
        for (i = 0; i < 3; i++) {
            if (slotMachine_Sprites[i].state != SLOT_SPRITE_SHOW) {
                break;
            }
        }
        if (i >= 3 && --slotMachine_BurstTimer == 0) {
            if (slotMachine_SymbolTimer & 0x1F) {
                slotMachine_BurstTimer++;
            } else {
                sprite = slotMachine_Sprites;
                for (i = 0; i < 3; i++, sprite++) {
                    sprite->state = SLOT_SPRITE_BURST;
                    sprite->timer = sprite->step = 0;
                }
                for (; i < SLOT_SPRITE_NUM; i++) {
                    slotMachine_Sprites[i].flags = 0;
                }
                slotMachine_WonSymbol = -1;
            }
        }
    }
    if (slotMachine_SymbolTimer >= 0) {
        slotMachine_SymbolTimer = (slotMachine_SymbolTimer + 1) & 0x7FFF;
    }
    sprite = slotMachine_Sprites;
    for (i = 0; i < SLOT_SPRITE_NUM; i++) {
        cur = &sprite[i];
        if (cur->flags == 0) {
            continue;
        }
        cur->timer++;
        if (cur->state == SLOT_SPRITE_APPEAR) {
            kind = 0; /* 1 when the sprite has arrived */
            if ((cur->isStarted == 0 || cur->delay != 0) && slotMachine_IsSymbolGone < 0) {
                cur->flags = 0;
                continue;
            }
            if (!isNew) {
                if (cur->isStarted == 0) {
                    if (slotMachine_Reels[i % 3].state == 0) {
                        cur->isStarted++;
                    }
                    continue;
                }
                if (cur->delay != 0) {
                    cur->delay--;
                    continue;
                }
                alpha = cur->alpha + 0.1;
                if (alpha >= 1.0) {
                    alpha = 1.0f;
                    cur->step++;
                    kind = 1;
                }
                cur->alpha = alpha;
            }
            alpha = cur->alpha;
            switch (cur->kind) {
                case 0:
                case 1:
                    if (isNew) {
                        if (i >= 3) {
                            cur->delay = 5;
                        } else {
                            cur->delay = 0;
                        }
                        continue;
                    }
                    no = i % 3;
                    cur->x = (pos[no][0] - cur->fromX) * alpha + cur->fromX;
                    cur->y = (pos[no][1] - cur->fromY) * alpha + cur->fromY;
                    /* fallthrough */
                case 2:
                case 3:
                    cur->scaleX = cur->fromScaleX + (1.0 - cur->fromScaleX) * alpha;
                    cur->scaleY = cur->fromScaleY + (1.0 - cur->fromScaleY) * alpha;
                    break;
            }
            if (kind != 0) {
                cur->state = SLOT_SPRITE_SHOW;
                if (i < 3) {
                    cur->kind = slotMachine_ItemSprites[cur->symbol].showKind;
                } else {
                    cur->kind = 0;
                }
                if (slotMachine_SymbolTimer < 0) {
                    slotMachine_SymbolTimer = 0;
                }
                cur->timer = slotMachine_SymbolTimer;
                cur->step = 0;
            }
        } else if (cur->state == SLOT_SPRITE_SHOW) {
            if (cur->step == 0) {
                cur->alpha = 0.8f;
                cur->step++;
                cur->scaleX = cur->scaleY = 1.0f;
            }
            switch (cur->kind) {
                case 0:
                    cur->alpha = (f32)(slotMachine_SymbolTimer & 0xF) / 16.0 * 0.6 + 0.2;
                    cur->rot = sindf((slotMachine_SymbolTimer & 0x1F) * 360.0 / 32.0) * 15.0;
                    break;
                case 1:
                    cur->scaleX = cur->scaleY = sindf((slotMachine_SymbolTimer & 0xF) * 90.0 / 16.0) * 0.6 + 1.0;
                    cur->alpha = (1.0 - (f32)(slotMachine_SymbolTimer & 0xF) / 16.0) * 0.8;
                    cur->rot = sindf((slotMachine_SymbolTimer & 0x1F) * 360.0 / 32.0) * 15.0;
                    break;
                case 2:
                    cur->rot = sindf((slotMachine_SymbolTimer & 0xF) * 360.0 / 16.0) * 30.0;
                    break;
                case 4:
                    cur->rot = sindf((slotMachine_SymbolTimer & 0x1F) * 360.0 / 32.0) * 30.0;
                    cur->scaleY = (cosdf((slotMachine_SymbolTimer & 0xF) * 360.0 / 16.0 - 90.0) + 1.0) * 0.15 + 1.0;
                    break;
                case 3:
                    cur->scaleY = (cosdf((slotMachine_SymbolTimer & 0xF) * 360.0 / 16.0 - 90.0) + 1.0) * 0.15 + 1.0;
                    break;
            }
            if (slotMachine_IsSymbolGone < 0) {
                cur->state = SLOT_SPRITE_VANISH;
                cur->step = 0;
            }
        } else if (cur->state == SLOT_SPRITE_BURST) {
            if (cur->step == 0) {
                if (i >= 3) {
                    cur->flags = 0;
                }
                cur->step++;
                cur->alpha = 0.8f;
                cur->scaleX = cur->scaleY = 1.0f;
                cur->rot = 0.0f;
                cur->fromX = cur->fromY = 1.0f;
                cur->timer = 0;
            }
            if (cur->timer >= i * 2) {
                cur->scaleX = cur->scaleY = cur->fromY;
                cur->fromY += 0.2;
                cur->alpha = cur->fromX * 0.8;
                cur->fromX -= 0.1;
                if (cur->fromX <= 0.0f) {
                    cur->flags = 0;
                }
            }
        } else if (cur->state == SLOT_SPRITE_VANISH) {
            if (cur->step == 0) {
                if (i >= 3) {
                    cur->flags = 0;
                }
                cur->step++;
                cur->alpha = 0.8f;
                cur->scaleX = cur->scaleY = 1.0f;
                cur->rot = 0.0f;
                cur->fromX = 1.0f;
            }
            cur->alpha = cur->fromX * 0.8;
            cur->scaleY = cur->fromX;
            cur->fromX -= 0.2;
            if (cur->fromX <= 0.0f) {
                cur->flags = 0;
            }
        }
    }
    slotMachine_SpriteUpdate();
}
