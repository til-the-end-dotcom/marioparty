// Buried Treasure: the ground, the sprites and the treasure.
// The ground is a picture of 320 x 240 with a second picture of 4 bits for each point, which tells how hard the ground is there. 0 is open.
#include "common.h"
#include "BuriedTreasure.h"

// Sets the camera.
void buriedTreasure_CameraInit(void) {
    CZoom = 2000.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = -100.0f;
}

// Creates the work data of a player. Its address is kept in the four work numbers of the object.
DigPlayer* buriedTreasure_PlayerWorkCreate(omObjData* obj) {
    DigPlayer* work;

    buriedTreasure_PlayerWorks[buriedTreasure_PlayerWorkNum] = work = HuMemDirectMalloc(sizeof(DigPlayer));

    obj->work[0] = (u32) work >> 24;
    obj->work[1] = (u32) work >> 16;
    obj->work[2] = (u32) work >> 8;
    obj->work[3] = (u32) work;

    work->state = 0;
    work->flags = 0;
    work->step = 0;
    work->no = buriedTreasure_PlayerWorkNum;
    work->x = work->y = work->z = 0.0f;
    work->oldX = work->oldY = work->oldZ = 0.0f;
    work->unk_24 = work->unk_28 = work->dirtAngle = 0.0f;
    work->startTimer = work->goalAngle = work->playerNo = work->unk_42 = 0;
    work->goalX = work->goalY = work->comTimer = work->treasureNo = 0;
    work->digTimer = work->hitTimer = work->digPower = work->unk_52 = 0;
    work->vibrateTimer = work->lastBtn = work->unk_58 = work->dirtColor = 0;

    buriedTreasure_PlayerWorkNum++;
    return work;
}

// Frees the work data of all players.
void buriedTreasure_PlayerWorkKill(void) {
    s16 i;

    for (i = 0; i < buriedTreasure_PlayerWorkNum; i++) {
        if (buriedTreasure_PlayerWorks[i] != NULL) {
            HuMemDirectFree(buriedTreasure_PlayerWorks[i]);
        }
    }
}

// Returns the work data of a player.
DigPlayer* buriedTreasure_PlayerWorkGet(omObjData* obj) {
    return (DigPlayer*) ((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

// Random number from 0 to 65535.
u32 buriedTreasure_RandGet(void) {
    return (rand8() << 8) | rand8();
}

// Replaces a matrix by its inverse.
void buriedTreasure_MtxInverse(Matrix4f mtx) {
    f32 rate;
    f32 pivot;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 4; i++) {
        pivot = mtx[i][i];
        for (k = 0; k < 4; k++) {
            if (pivot != 0.0f) {
                mtx[i][k] /= pivot;
            } else {
                mtx[i][k] = 0.0f;
            }
        }

        if (pivot != 0.0f) {
            mtx[i][i] = 1.0f / pivot;
        } else {
            mtx[i][i] = 0.0f;
        }

        for (j = 0; j < 4; j++) {
            if (j == i) {
                continue;
            }

            rate = mtx[j][i];
            for (k = 0; k < 4; k++) {
                if (k != i) {
                    mtx[j][k] -= rate * mtx[i][k];
                } else if (pivot != 0.0f) {
                    mtx[j][k] = -rate / pivot;
                } else {
                    mtx[j][k] = 0.0f;
                }
            }
        }
    }
}

// Position on the screen of a point in the world.
void buriedTreasure_ScreenPosGet(f32* pos, f32* screenPos) {
    Matrix4f mtx;
    f32 absDepth;
    f32 depth;

    guTranslateF(mtx, pos[0], pos[1], pos[2]);
    guMtxCatF(mtx, buriedTreasure_ViewMtx, mtx);

    depth = mtx[3][2] * buriedTreasure_FovTan;
    absDepth = fabsf(depth);

    if (absDepth != 0.0) {
        screenPos[0] = mtx[3][0] * 160.0f / absDepth / 1.3333334f;
        screenPos[1] = -mtx[3][1] * 120.0f / absDepth;
    }
}

// Position in the world of a point on the screen.
void buriedTreasure_WorldPosGet(f32 x, f32 y, f32 z, Vec3f* pos) {
    Matrix4f mtx;
    f32 rate;
    f32 depth;

    depth = z + buriedTreasure_ViewMtx[3][2];
    rate = fabsf(depth * buriedTreasure_FovTan);

    guTranslateF(mtx, 2.0f * x * rate * 1.3333334f / 320.0f, -(2.0f * y * rate / 240.0f), depth);
    guMtxCatF(mtx, buriedTreasure_ViewMtxInv, mtx);

    pos->x = mtx[3][0];
    pos->y = mtx[3][1];
    pos->z = mtx[3][2];
}

// Keeps a player on the screen.
void buriedTreasure_PosLimit(s16 no, f32* x, f32* y, f32* z) {
    if (*x < -144.0f) {
        *x = -144.0f;
    }
    if (*x > 144.0f) {
        *x = 144.0f;
    }
    if (*y < -104.0f) {
        *y = -104.0f;
    }
    if (*y > 104.0f) {
        *y = 104.0f;
    }
}

// Pushes a player away from the others.
void buriedTreasure_PlayerCollide(DigPlayer *work) {
    DigPlayer *other;
    f32 dx;
    f32 dy;
    f32 radius;
    f32 otherRadius;
    f32 dist;
    f32 over;
    s16 i;

    if (work->radiusX > work->radiusY) {
        radius = work->radiusX;
    } else {
        radius = work->radiusY;
    }
    for (i = 0; i < MgPlayerNum; i++) {
        other = buriedTreasure_PlayerWorkGet((MgPlayerObjs)[i]);
        if ((other != work) && (other->step >= 0)) {
            dx = other->x - work->x;
            dy = other->y - work->y;
            if (other->radiusX > other->radiusY) {
                otherRadius = other->radiusX;
            } else {
                otherRadius = other->radiusY;
            }
            dist = sqrtf((dx * dx) + (dy * dy));
            if (dist < radius + otherRadius) {
                if (dist != 0.0) {
                    dx /= dist;
                    dy /= dist;
                }
                over = (radius + otherRadius) - dist;
                work->x -= dx * over;
                work->y -= dy * over;
            }
        }
    }
}

// Pushes a round object out of the nearest point of the ground. Returns 1 when it touched the ground.
s16 buriedTreasure_GroundPush(f32* x, f32* y, s16 radius) {
    DigBmp* bmp;
    u8* data;
    f64 incr;
    f32 dx;
    f32 dy;
    f32 nearY;
    f32 nearDist;
    f32 nearX;
    f32 dist;
    s16 odd;
    s16 num;
    s16 i;
    s16 j;

    num = 0;
    nearY = 0.0f;
    nearX = 0.0f;
    nearDist = 65535.0f;
    bmp = HuSprResTbl[buriedTreasure_Anims[3]]->bmp;
    data = bmp->data + ((s16) *x + 148) / 2 + ((s16) *y + 108) * bmp->w / 2;

    dy = -12.0f;
    for (i = 0, odd = ((s16) *x) & 1; i < 24; i++) {
        dx = -12.0f;
        for (j = 0; j < 24; j++) {
            if ((*(data + (j + odd) / 2 + i * bmp->w / 2) & buriedTreasure_PointMasks[(j + odd) & 1])
                && !(buriedTreasure_HoleMask[i * 12 + j / 2] & buriedTreasure_PointMasks[j & 1])) {
                dist = sqrtf(SQ(dx) + SQ(dy));
                num++;
                if (dist < nearDist) {
                    nearX = dx;
                    nearY = dy;
                    nearDist = dist;
                }
            }
            dx += incr = 1.0; // necessary to match
        }
        dy += incr;
    }

    if (num != 0 && nearDist < radius) {
        dist = sqrtf(SQ(nearX) + SQ(nearY));
        if (dist != 0.0) {
            nearX /= dist;
            nearY /= dist;
            *x -= nearX * (radius - nearDist);
            *y -= nearY * (radius - nearDist);
        }
        return 1;
    }

    return 0;
}

// Repeats GroundPush up to 8 times, until the object is free.
s16 buriedTreasure_GroundCollide(f32* x, f32* y, s16 radius) {
    s16 i;

    for (i = 0; buriedTreasure_GroundPush(x, y, radius) != 0 && i < 8; i++);

    return 1;
}

// Digs a round hole. Returns 0: no ground, 1: ground, 3: hard ground.
u16 buriedTreasure_GroundDig(f32 x, f32 y, s16 power, void* color, s16* openNum) {
    DigBmp* picture;
    DigBmp* map;
    s16 colors[574];
    s32 temp_a0;
    s32 temp_a1;
    s16 k;
    s16 hardness;
    s16 ret;
    s16 temp_f0;
    u8* pictureData;
    u8* mapData;
    u8* mapPtr;
    s16* temp_s5;
    s16* var_a0;
    s16 i;
    s16 j;

    mapPtr = color;
    ret = 0;
    k = 0;
    picture = HuSprResTbl[buriedTreasure_Anims[1]]->bmp;
    map = HuSprResTbl[buriedTreasure_Anims[3]]->bmp;
    mapData = map->data + ((s16) x + 148 + ((s16) y + 108) * map->w) / 2;
    pictureData = picture->data + ((s16) x + 148 + ((s16) y + 108) * picture->w) * 2;
    temp_f0 = x;
    *openNum = 0;

    for (i = 0; i < 24; i++) {
        for (j = 0; j < 24; j++) {
            if (x + j - 12.0f >= -160.0f && x + j - 12.0f < 160.0f
                && y + i - 12.0f >= -120.0f && y + i - 12.0f < 120.0f) {
                if (!(buriedTreasure_HoleMask[i * 12 + j / 2] & buriedTreasure_PointMasks2[j & 1])) {
                    temp_a1 = j + (temp_f0 & 1);
                    mapPtr = mapData + temp_a1 / 2 + i * map->w / 2;
                    if (*mapPtr & buriedTreasure_PointMasks2[temp_a1 & 1]) {
                        if (!(temp_a1 & 1)) {
                            hardness = *mapPtr >> 4;
                        } else {
                            hardness = *mapPtr & 0xF;
                        }
                        if (hardness == 4) {
                            ret |= 2;
                        }
                        hardness -= power;
                        if (hardness <= 0) {
                            hardness = 0;
                            (*openNum)++;
                        }
                        temp_a0 = (j + (temp_f0 & 1)) & 1;
                        *mapPtr &= buriedTreasure_PointMasks2[temp_a0 ^ 1];
                        *mapPtr |= (temp_a0 == 0) ? (hardness << 4) : hardness;
                        ret |= 1;
                    }
                }

                if (buriedTreasure_RimMask[i * 12 + j / 2] & buriedTreasure_PointMasks2[j & 1]) {
                    colors[k++] = (pictureData[(j + i * picture->w) * 2] << 8) + pictureData[(j + i * picture->w) * 2 + 1];
                    pictureData[(j + i * picture->w) * 2 + 1] &= 0xFE;
                }
            }
        }
    }

    if (ret != 0) {
        *((s16*) color) = colors[(buriedTreasure_RandGet() * k) >> 16];
    } else {
        *((s16*) color) = 0;
    }

    return ret;
}

// Creates the display list that draws the picture of the ground, in 61 strips of 4 lines.
void buriedTreasure_GroundDlCreate(Gfx* gfx) {
    u8* timg = HuSprResTbl[buriedTreasure_Anims[1]]->bmp->data;
    s16 i;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPSetGeometryMode(gfx++, G_TEXTURE_GEN_LINEAR);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetTextureFilter(gfx++, G_TF_POINT);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetColorDither(gfx++, G_CD_DISABLE);

    for (i = 0; i < 61; i++) {
        gDPLoadTextureTile(gfx++, timg, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0, 0, i * 4, 319, i * 4 + 3, 0,
            G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, 2, G_TX_NOLOD, G_TX_NOLOD);
        gSPTextureRectangle(gfx++, 0, (i * 4) * 4, 320 * 4, (i * 4 + 4) * 4, G_TX_RENDERTILE, 0, 0, 0x0400, 0x0400);
    }

    gSPEndDisplayList(gfx++);
}

// Loads the pictures and creates the sprites.
void buriedTreasure_SpriteInit(void) {
    s16 i;

    buriedTreasure_Anims[0] = InitSprite(0x150000);
    buriedTreasure_Anims[1] = InitSprite(0x150001);
    buriedTreasure_Anims[2] = InitSprite(0x150002);
    buriedTreasure_Anims[3] = InitSprite(0x150003);
    buriedTreasure_Anims[4] = InitSprite(0x150004);
    buriedTreasure_Anims[5] = InitSprite(0x34);

    for (i = 0; i < ARRAY_COUNT(buriedTreasure_BackSprites); i++) {
        buriedTreasure_BackSprites[i] = SprCreate(1, 0);

        SprAnimSet(buriedTreasure_BackSprites[i], 0, buriedTreasure_Anims[2 - i], 0);
        HuSprAnmModeSet(buriedTreasure_BackSprites[i], 0, 0);

        if (i == 0) {
            SprAttrSet(buriedTreasure_BackSprites[i], 0, 0x4000);
        } else {
            SprAttrSet(buriedTreasure_BackSprites[i], 0, 0x1000);
        }

        SprPosSet(buriedTreasure_BackSprites[i], 0, 0xA0, 0x78);
        SprScaleSet(buriedTreasure_BackSprites[i], 0, 1.0f, 1.0f);
        SprBankSet(buriedTreasure_BackSprites[i], 0, 0);
        SprPrioSet(buriedTreasure_BackSprites[i], 0, 0x8000);
    }

    buriedTreasure_GroundDl = HuMemDirectMalloc(1024 * sizeof(Gfx));
    buriedTreasure_GroundDlCreate(buriedTreasure_GroundDl);
    Hu3DDisplayListModelCreate(0xC0, buriedTreasure_GroundDl, 4);

    for (i = 0; i < ARRAY_COUNT(buriedTreasure_Sprites); i++) {
        buriedTreasure_Sprites[i].state = 0;
        buriedTreasure_Sprites[i].type = 0;
        buriedTreasure_Sprites[i].spr = SprCreate(1, 0);

        SprAttrReset(buriedTreasure_Sprites[i].spr, 0, -1);
        SprAttrSet(buriedTreasure_Sprites[i].spr, 0, 0xC000);

        buriedTreasure_Sprites[i].param = 0;
        buriedTreasure_Sprites[i].x = 0.0f;
        buriedTreasure_Sprites[i].y = 0.0f;
        buriedTreasure_Sprites[i].timer = buriedTreasure_Sprites[i].unk_12 = buriedTreasure_Sprites[i].unk_14 = buriedTreasure_Sprites[i].unk_16 = 0;
        buriedTreasure_Sprites[i].unk_18 = buriedTreasure_Sprites[i].unk_1A = buriedTreasure_Sprites[i].unk_1C = buriedTreasure_Sprites[i].unk_1E = 0;
    }
}

// Starts a free sprite and returns its number, -1 when there is none.
s16 buriedTreasure_SpriteCreate(s16 type, f32 x, f32 y, s16 param) {
    s16 i;

    for (i = 0; i < ARRAY_COUNT(buriedTreasure_Sprites); i++) {
        if (buriedTreasure_Sprites[i].state != 0) {
            continue;
        }

        buriedTreasure_Sprites[i].state = 1;
        buriedTreasure_Sprites[i].type = type;
        buriedTreasure_Sprites[i].param = param;
        buriedTreasure_Sprites[i].x = x;
        buriedTreasure_Sprites[i].y = y;

        if (buriedTreasure_Sprites[i].spr >= 0) {
            HuSprAlphaSet(buriedTreasure_Sprites[i].spr, 0, 0x100);
            SprAttrReset(buriedTreasure_Sprites[i].spr, 0, 0xFFFF);
            SprAttrSet(buriedTreasure_Sprites[i].spr, 0, 0x1000);
            SprScaleSet(buriedTreasure_Sprites[i].spr, 0, 1.0f, 1.0f);
            HuSprAnmModeSet(buriedTreasure_Sprites[i].spr, 0, 1);
            SprRotSet(buriedTreasure_Sprites[i].spr, 0, 0.0f);
        }

        buriedTreasure_Sprites[i].timer = buriedTreasure_Sprites[i].unk_12 = buriedTreasure_Sprites[i].unk_14 = buriedTreasure_Sprites[i].unk_16 = 0;
        buriedTreasure_Sprites[i].unk_18 = buriedTreasure_Sprites[i].unk_1A = buriedTreasure_Sprites[i].unk_1C = buriedTreasure_Sprites[i].unk_1E = 0;

        return i;
    }

    return -1;
}

// Hides a sprite and makes it free again.
void buriedTreasure_SpriteKill(s16 no) {
    buriedTreasure_Sprites[no].state = 0;

    if (buriedTreasure_Sprites[no].spr >= 0) {
        SprAttrSet(buriedTreasure_Sprites[no].spr, 0, 0x8000);
    }
}

// Runs all sprites every frame.
void buriedTreasure_SpriteMain(void) {
    s16 i;

    for (i = 0; i < ARRAY_COUNT(buriedTreasure_Sprites); i++) {
        if (buriedTreasure_Sprites[i].state == 0) {
            continue;
        }

        switch (buriedTreasure_Sprites[i].type) {
            case 0:
                buriedTreasure_IconSprMain(i);
                break;
            case 1:
                buriedTreasure_DirtSprMain(i);
                break;
            case 2:
                buriedTreasure_CoinSprMain(i);
                break;
            case 3:
                buriedTreasure_ArrowSprMain(i);
                break;
            case 4:
                buriedTreasure_HitSprMain(i);
                break;
        }

        if (buriedTreasure_Sprites[i].state != 0 && buriedTreasure_Sprites[i].spr >= 0) {
            SprPosSet(buriedTreasure_Sprites[i].spr, 0, buriedTreasure_Sprites[i].x + 160.0, buriedTreasure_Sprites[i].y + 120.0);
        }
    }
}

// Adds the treasure and loads its sprites.
void buriedTreasure_TreasureCreate(void) {
    DigBmp* bmp;
    u16 i;

    buriedTreasure_TreasureMainObj = omAddObj(5, 0, 0, -1, &buriedTreasure_TreasureInit);
    buriedTreasure_RandInit(rand8());

    buriedTreasure_TreasureAnims[0] = InitSprite(0x150000);
    buriedTreasure_TreasureAnims[1] = InitSprite(0x150004);
    buriedTreasure_TreasureAnims[2] = InitSprite(0x21);
    buriedTreasure_TreasureAnims[3] = InitSprite(0x2A);

    bmp = HuSprResTbl[buriedTreasure_TreasureAnims[2]]->bmp;
    for (i = 0; i < HuSprResTbl[buriedTreasure_TreasureAnims[2]]->bmpNum; i++) {
        bmp->unk_08 = 16;
        bmp->unk_0A = 16;
        bmp++;
    }

    buriedTreasure_Finder = -1;
}

// Places the treasure.
void buriedTreasure_TreasureInit(omObjData* obj) {
    obj->func_ptr = &buriedTreasure_TreasureMain;
    buriedTreasure_TreasurePlace();
}

// Runs the treasure and gives 10 coins to the finder.
void buriedTreasure_TreasureMain(void) {
    buriedTreasure_TreasureUpdate();

    if (buriedTreasure_Finder < 0 && buriedTreasure_TreasureFindCheck() == 2) {
        GwPlayer[buriedTreasure_Finder].coins_mg += 10;
        omVibrate(buriedTreasure_Finder, 20, 0, 20);
    }
}

// Places the treasure and the two arrows by chance. The arrows point to the treasure.
void buriedTreasure_TreasurePlace(void) {
    Vec3f vec;
    DigTreasure* treasure;
    f32 dy;
    f32 dx;
    s16 spr;
    s16 dir;
    s16 i;
    s16 j;

    buriedTreasure_TreasureObj = omAddObj(0, 3, 2, -1, NULL);

    treasure = buriedTreasure_Treasures;
    for (i = 0; i < ARRAY_COUNT(buriedTreasure_Treasures); i++) {
        if (buriedTreasure_RandModGet(0) & 1) {
            treasure->x = buriedTreasure_RandModGet(64) + 128;
            treasure->y = buriedTreasure_RandModGet(176) + 32;
        } else {
            treasure->x = buriedTreasure_RandModGet(256) + 32;
            treasure->y = buriedTreasure_RandModGet(40) + 100;
        }

        treasure->size = 16;
        treasure->unk_09 = 0;
        treasure->state = 1;

        if (buriedTreasure_PlaceCheck(treasure->x, treasure->y) == 0) {
            i--;
            continue;
        }

        treasure->kind = 0;
        treasure->openNum = 0;
        treasure->finder = NULL;

        if (i & 1) {
            treasure->sprIds = HuMemDirectMalloc(sizeof(u16));
            treasure->sprNum = 1;

            *treasure->sprIds = buriedTreasure_SpriteCreate(2, treasure->x - 160, treasure->y - 120, 0);
            spr = buriedTreasure_Sprites[*treasure->sprIds].spr;

            SprPrioSet(spr, 0, 0x7FFE);
            SprAnimSet(spr, 0, buriedTreasure_TreasureAnims[0], 3);
            HuSprAnmModeSet(spr, 0, 0);
            SprAttrSet(spr, 0, 0x4000);
            SprBankSet(spr, 0, 2);
            SprScaleSet(spr, 0, 0.65f, 0.65f);
        } else {
            treasure->sprIds = HuMemDirectMalloc(10 * sizeof(u16));
            treasure->sprNum = 10;

            for (j = 0; j < treasure->sprNum; j++) {
                treasure->sprIds[j] = buriedTreasure_SpriteCreate(2, treasure->x - 160, treasure->y - 120, 0);
                spr = buriedTreasure_Sprites[treasure->sprIds[j]].spr;

                SprPrioSet(spr, 0, 0x7FFE);
                SprAnimSet(spr, 0, buriedTreasure_TreasureAnims[0], 3);
                HuSprAnmModeSet(spr, 0, 0);
                SprAttrSet(spr, 0, 0x4000);
                SprAnimSet(spr, 0, buriedTreasure_TreasureAnims[2], 0);
                HuSprAnmModeSet(spr, 0, 0);
                SprScaleSet(spr, 0, 0.65f, 0.65f);
                SprAttrSet(spr, 0, 0xC80C);
            }

            treasure->shownNum = 0;
            treasure->leftNum = treasure->sprNum;

            buriedTreasure_TreasureObj->model[0] = LoadFormFile(0x150005, 0x99);
            buriedTreasure_TreasureObj->model[1] = LoadFormFile(0x150006, 0x9D);
            buriedTreasure_TreasureObj->model[2] = LoadFormFile(0x150005, 0x49D);

            HmfModelData[buriedTreasure_TreasureObj->model[0]].motionSpeed = 0.0f;
            HmfModelData[buriedTreasure_TreasureObj->model[2]].motionSpeed = 0.0f;

            buriedTreasure_WorldPosGet(treasure->x - 160, treasure->y - 120, -400.0f, &vec);

            buriedTreasure_TreasureObj->trans.x = vec.x;
            buriedTreasure_TreasureObj->trans.y = vec.y;
            buriedTreasure_TreasureObj->trans.z = vec.z;
            buriedTreasure_TreasureObj->scale.z = 0.25f;
            buriedTreasure_TreasureObj->scale.y = 0.25f;
            buriedTreasure_TreasureObj->scale.x = 0.25f;
            buriedTreasure_TreasureObj->rot.x = 0.0f;
            buriedTreasure_TreasureObj->rot.y = -30.0f;
            buriedTreasure_TreasureObj->rot.z = 0.0f;

            for (j = 0; j < 2; j++) {
                if (j == 0) {
                    Hu3DModelPosSet(buriedTreasure_TreasureObj->model[1], buriedTreasure_TreasureObj->trans.x, buriedTreasure_TreasureObj->trans.y, buriedTreasure_TreasureObj->trans.z);
                } else {
                    buriedTreasure_WorldPosGet(treasure->x - 160, treasure->y - 120, 0.0f, &vec);
                    Hu3DModelPosSet(buriedTreasure_TreasureObj->model[j + 1], vec.x, vec.y, vec.z);
                }
                Hu3DModelScaleSet(buriedTreasure_TreasureObj->model[j + 1], buriedTreasure_TreasureObj->scale.x, buriedTreasure_TreasureObj->scale.y, buriedTreasure_TreasureObj->scale.z);
                Hu3DModelRotSet(buriedTreasure_TreasureObj->model[j + 1], buriedTreasure_TreasureObj->rot.x, buriedTreasure_TreasureObj->rot.y, buriedTreasure_TreasureObj->rot.z);
            }

            treasure->obj = buriedTreasure_TreasureObj;
            buriedTreasure_TreasureObj->work[0] = 0;
            treasure->modelNo = buriedTreasure_TreasureObj->model[0];
            treasure->kind = 2;
        }

        treasure++;
    }

    treasure = buriedTreasure_Arrows;
    for (i = 0; i < ARRAY_COUNT(buriedTreasure_Arrows); i++) {
        treasure->x = buriedTreasure_RandModGet(208) + 56;
        treasure->y = buriedTreasure_RandModGet(128) + 56;

        if (buriedTreasure_PlaceCheck(treasure->x, treasure->y) == 0) {
            i--;
            continue;
        }

        treasure->sprIds = HuMemDirectMalloc(sizeof(u16));
        treasure->sprNum = 1;

        *treasure->sprIds = buriedTreasure_SpriteCreate(3, treasure->x - 160, treasure->y - 120, 0);
        treasure->kind = 0;
        spr = buriedTreasure_Sprites[*treasure->sprIds].spr;

        SprPrioSet(spr, 0, 0x7FFE);
        SprAnimSet(spr, 0, buriedTreasure_Anims[0], 0);
        HuSprAnmModeSet(spr, 0, 0);
        SprAttrSet(spr, 0, 0x4008);
        SprScaleSet(spr, 0, 0.65f, 0.65f);

        dy = treasure->y - buriedTreasure_Treasures[0].y;
        dx = buriedTreasure_Treasures[0].x - treasure->x;
        treasure++;

        dir = fmod(atan2df(dy, dx) + 360.0 + 22.5, 360.0) / 45.0;
        SprRotSet(spr, 0, dir / 2 * 90.0 - 90.0);
        SprBankSet(spr, 0, dir & 1);
    }
}

// The chest opens and its coins fly to the finder.
void buriedTreasure_TreasureUpdate(void) {
    Vec screen;
    Vec pos;
    DigPlayer *work;
    DigTreasure *treasure;
    omObjData *obj;
    u16 i;
    u16 j;
    u16 id;
    f32 rate;
    f32 dx;
    f32 dy;
    f32 angle;

    work = NULL;
    treasure = buriedTreasure_Treasures;
    for (i = 0; i < 1; treasure++, i++) {
        if (treasure->finder != NULL) {
            work = buriedTreasure_PlayerWorkGet(treasure->finder);
        }
        switch (i) {
            case 0:
                if (treasure->state == 1) {
                    obj = treasure->obj;
                    if (obj->work[0] & 7) {
                        HmfModelData[obj->model[0]].attr &= ~4;
                        HmfModelData[obj->model[1]].attr |= 4;
                    } else {
                        HmfModelData[obj->model[0]].attr |= 4;
                        HmfModelData[obj->model[1]].attr &= ~4;
                    }
                    obj->work[0]++;
                }
                if (treasure->state >= 2 && treasure->state < 32) {
                    if (treasure->state == 2) {
                        PlaySound(0x196);
                    }
                    treasure->state++;
                    obj = treasure->obj;
                    rate = sindf((treasure->state - 2) * 5.625) * 0.1;
                    Hu3DModelScaleSet(obj->model[2], rate + obj->scale.x, rate + obj->scale.y, rate + obj->scale.z);
                } else if (treasure->state >= 32) {
                    if (treasure->state == 32) {
                        dx = treasure->x - 160 - work->x;
                        dy = treasure->y - 120 - 46.0 - work->y;
                        treasure->dist = sqrtf(dx * dx + dy * dy);
                        treasure->angle = atan2df(dx, dy) - 90.0;
                        if (treasure->angle < 0.0f) {
                            treasure->angle += 360.0f;
                        }
                    }
                    if ((treasure->state & 1) == 0 && treasure->shownNum < treasure->sprNum) {
                        for (j = 0; j < treasure->shownNum + 1; j++) {
                            id = treasure->sprIds[j];
                            SprAttrReset(buriedTreasure_Sprites[id].spr, 0, 0xC000);
                            HuSprAnmModeSet(buriedTreasure_Sprites[id].spr, 0, 1);
                            HuSprAnmSpeedSet(buriedTreasure_Sprites[id].spr, 0, 1.0f);
                        }
                        treasure->shownNum++;
                    }
                    for (j = 0; j < treasure->shownNum; j++) {
                        id = treasure->sprIds[j];
                        if ((buriedTreasure_Sprites[id].state & 0x80) == 0) {
                            if (buriedTreasure_Sprites[id].timer < 16) {
                                rate = buriedTreasure_Sprites[id].timer / 16.0;
                                SprScaleSet(buriedTreasure_Sprites[id].spr, 0, rate * 0.25 + 0.5, rate * 0.25 + 0.5);
                                buriedTreasure_Sprites[id].x = treasure->x - 160;
                                buriedTreasure_Sprites[id].y = treasure->y - 120 - rate * 46.0;
                            } else if (buriedTreasure_Sprites[id].timer < 32) {
                                rate = (buriedTreasure_Sprites[id].timer - 16) / 16.0;
                                SprScaleSet(buriedTreasure_Sprites[id].spr, 0, 0.75 - rate * 0.25, 0.75 - rate * 0.25);
                                buriedTreasure_Sprites[id].x = cosdf(rate * 360.0 - treasure->angle) * (treasure->dist - rate * treasure->dist) + work->x;
                                buriedTreasure_Sprites[id].y = sindf(rate * 360.0 - treasure->angle) * (treasure->dist - rate * treasure->dist) + work->y;
                            }
                            buriedTreasure_Sprites[id].timer++;
                            if (buriedTreasure_Sprites[id].timer == 32) {
                                SprAnimSet(buriedTreasure_Sprites[id].spr, 0, buriedTreasure_SparkleAnim, 0);
                                HuSprColorSet(buriedTreasure_Sprites[id].spr, 0, 255, 255, 190);
                                HuSprAnmModeSet(buriedTreasure_Sprites[id].spr, 0, 2);
                                SprScaleSet(buriedTreasure_Sprites[id].spr, 0, 2.0f, 2.0f);
                                PlaySound(0xFC);
                            } else if (buriedTreasure_Sprites[id].timer > 32 && (HuSprAnmFlagsGet(buriedTreasure_Sprites[id].spr, 0) & 4)) {
                                SprAttrSet(buriedTreasure_Sprites[id].spr, 0, 0x8000);
                                buriedTreasure_Sprites[id].state |= 0x80;
                                treasure->leftNum--;
                            }
                        }
                    }
                    if (treasure->state < 63) {
                        obj = treasure->obj;
                        HmfModelData[obj->model[2]].attr ^= 4;
                    }
                    treasure->state++;
                    if (treasure->leftNum == 0) {
                        treasure->state = 0;
                        for (j = 0; j < treasure->sprNum; j++) {
                            buriedTreasure_SpriteKill(treasure->sprIds[j]);
                        }
                    }
                }
                break;
            // Only case 0 exists in the game. This was a second item that made a player larger
            case 1:
                if (treasure->state >= 2) {
                    SprAttrReset(buriedTreasure_Sprites[treasure->sprIds[0]].spr, 0, 0x4000);
                    work = buriedTreasure_PlayerWorkGet(treasure->finder);
                    pos.x = work->x;
                    pos.y = work->y;
                    pos.z = work->z;
                    buriedTreasure_ScreenPosGet(&pos.x, &screen.x);
                    if (treasure->state >= 2 && treasure->state < 17) {
                        rate = (treasure->state - 2) * 0.07;
                        if (rate > 1.0) {
                            rate = 1.0f;
                        }
                        SprScaleSet(buriedTreasure_Sprites[treasure->sprIds[0]].spr, 0, rate + 1.0, rate + 1.0);
                        buriedTreasure_Sprites[treasure->sprIds[0]].x = (treasure->x - 160) + rate * (pos.x - (treasure->x - 160));
                        buriedTreasure_Sprites[treasure->sprIds[0]].y = (treasure->y - 120) + rate * (pos.y - 32.0f - (treasure->y - 120));
                        treasure->state++;
                    } else if (treasure->state >= 17 && treasure->state < 32) {
                        rate = (treasure->state - 17) * 0.0666;
                        SprScaleSet(buriedTreasure_Sprites[treasure->sprIds[0]].spr, 0, 1.966 - rate * 2.0f, 1.966 - rate * 2.0f);
                        angle = rate * 360.0 - 90.0;
                        buriedTreasure_Sprites[treasure->sprIds[0]].x = cosdf(angle) * (32.0f - rate * 32.0f) + pos.x;
                        buriedTreasure_Sprites[treasure->sprIds[0]].y = sindf(angle) * (32.0f - rate * 32.0f) + pos.y;
                        treasure->state++;
                    } else if (treasure->state >= 32) {
                        treasure->state = 0;
                        buriedTreasure_SpriteKill(treasure->sprIds[0]);
                    }
                }
                break;
        }
    }
}

// Counts how many of 9 points of the treasure are free of ground. Returns 1 when there are more than 6.
s16 buriedTreasure_TreasureOpenCheck(u16 no, u8* map) {
    DigTreasure* treasure;
    u32 mapNo;
    s16 x;
    s16 y;
    s16 openNum;
    s16 i;

    treasure = &buriedTreasure_Treasures[no];
    openNum = 0;

    if (treasure->state != 1) {
        return 0;
    }

    for (i = 0; i < 9; i++) {
        x = treasure->x + buriedTreasure_CheckOffsets[i].x * (treasure->size / 2 - 1);
        y = treasure->y + buriedTreasure_CheckOffsets[i].y * (treasure->size / 2 - 1);

        if (x < 0) {
            x = 0;
        } else if (x > 319) {
            x = 319;
        }

        if (y < 0) {
            y = 0;
        } else if (y > 239) {
            y = 239;
        }

        mapNo = x + y * 320;

        if (mapNo & 1) {
            if ((map[mapNo / 2] & 0xF) == 0) {
                openNum++;
            }
        } else {
            if (map[mapNo / 2] >> 4 == 0) {
                openNum++;
            }
        }

    }

    if (openNum > 3 && no == 1) {
        treasure->state = 0;
        treasure->openNum = 0;
        return 1;
    }

    if (openNum > 6 && no == 0) {
        treasure->state = 0;
        treasure->openNum = 0;
        return 1;
    }

    treasure->openNum = openNum;
    return 0;
}

// Returns 1 and keeps the place when it is far enough from the others.
s16 buriedTreasure_PlaceCheck(u16 x, u16 y) {
    s32 dx;
    s32 dy;
    s16 absY;
    s16 absX;
    u16 i;

    for (i = 0; i < buriedTreasure_PlaceNum; i++) {
        dx = buriedTreasure_Places[i].x - x;
        absX = (dx >= 0) ? dx : -dx;

        dy = buriedTreasure_Places[i].y - y;
        absY = (dy >= 0) ? dy : -dy;

        if (absX < 16) {
            return 0;
        }

        if (absY < 16) {
            return 0;
        }

        if (SQ(absX) + SQ(absY) < 2500) {
            return 0;
        }
    }

    buriedTreasure_Places[i].x = x;
    buriedTreasure_Places[i].y = y;

    buriedTreasure_PlaceNum++;
    return 1;
}

// Returns the player nearest to the treasure.
omObjData* buriedTreasure_NearestPlayerGet(DigTreasure* treasure) {
    DigPlayer* work;
    omObjData* nearest;
    s32 dist;
    s32 minDist;
    s16 i;

    minDist = 9999;
    nearest = NULL;

    for (i = 0; i < MgPlayerNum; i++) {
        work = buriedTreasure_PlayerWorkGet(MgPlayerObjs[i]);
        dist = sqrtf(SQ(treasure->x - 160.0 - work->x)
            + SQ(treasure->y - 120.0 - work->y));

        if (dist < minDist) {
            minDist = dist;
            nearest = MgPlayerObjs[i];
        }
    }

    return nearest;
}

// Returns 2 when the treasure has been found. The nearest player gets it.
s16 buriedTreasure_TreasureFindCheck(void) {
    DigPlayer* work;
    omObjData* player;
    u8* map;
    s16 i;

    map = HuSprResTbl[buriedTreasure_Anims[3]]->bmp->data;

    for (i = 0; i < 1; i++) {
        if (buriedTreasure_TreasureOpenCheck(i, map) != 1) {
            continue;
        }

        player = buriedTreasure_NearestPlayerGet(&buriedTreasure_Treasures[i]);
        work = buriedTreasure_PlayerWorkGet(player);

        if (i == 0) {
            buriedTreasure_Treasures[i].state = 2;
            buriedTreasure_Treasures[i].finder = player;
            HmfModelData[buriedTreasure_TreasureObj->model[0]].attr |= 4;
            HmfModelData[buriedTreasure_TreasureObj->model[1]].attr |= 4;
            HmfModelData[buriedTreasure_TreasureObj->model[2]].attr &= ~4;
            HmfModelData[buriedTreasure_TreasureObj->model[2]].motionSpeed = 1.0f;
            buriedTreasure_Finder = work->playerNo;
            return 2;
        }
    }

    return 0;
}

// The coins are moved by TreasureUpdate.
void buriedTreasure_CoinSprMain(s16 no) {
}

// The arrows do not move.
void buriedTreasure_ArrowSprMain(s16 no) {
}

// Random number from 0 to max - 1, or any number when max is 0.
u16 buriedTreasure_RandModGet(u16 max) { //shared overlay func
    buriedTreasure_RandSeed = (buriedTreasure_RandSeed * 0x19971204 + 0x19760831) >> 16;

    if (max == 0) {
        return buriedTreasure_RandSeed;
    } else {
        return (buriedTreasure_RandSeed % max);
    }
}

// Skips some random numbers, so that each game is different.
void buriedTreasure_RandInit(u16 randByte) {
    u16 i;

    for (i = 0; i < randByte; i++) {
        buriedTreasure_RandModGet(0); //pass 0 to getRand function to shuffle rng
    }
}

// Frees the memory of the treasure and the arrows.
void buriedTreasure_TreasureKill(void) {
    DigTreasure* treasure;
    s16 i;

    treasure = buriedTreasure_Treasures;
    for (i = 0; i < ARRAY_COUNT(buriedTreasure_Treasures); i++) {
        HuMemDirectFree(treasure->sprIds);
        treasure++;
    }

    treasure = buriedTreasure_Arrows;
    for (i = 0; i < ARRAY_COUNT(buriedTreasure_Arrows); i++) {
        HuMemDirectFree(treasure->sprIds);
        treasure++;
    }
}
