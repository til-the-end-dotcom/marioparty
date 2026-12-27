// Slot Machine: the game.
// The player pulls the lever and jumps against the block to stop the three reels. Three equal pictures give coins, which roll out of the machine.
#include "common.h"
#include "SlotMachine.h"

u8 slotMachine_SpotPicture[] = { // how dark each point of a spotlight is; goes on in the next table
#include "../assets/textures/slotMachine_SpotPicture.inc.c"
};

s32 slotMachine_SpotPicture2[] = {
#include "../assets/textures/slotMachine_SpotPicture2.inc.c"
};

s16 slotMachine_WorkNum = 0;
s32 slotMachine_ReelTimer = 0;
s32 slotMachine_State = -1; // -1 to 7: the start, 8: play, 9 to 11: a win, 12: over, 13 to 17: the end
s32 slotMachine_TurnsLeft = 1;
s32 slotMachine_IsBlockHit = 0;
s32 slotMachine_LeverRot = 0;
s32 slotMachine_CoinNum = 0;
s32 slotMachine_EndTimer = 0;
s32 slotMachine_IsCoinReady = 0;
s32 slotMachine_CoinDoneNum = 0;
s32 slotMachine_EndMusicTime = 0;
s32 slotMachine_IsSkip = 0;
s8 slotMachine_IsBeamOn = 1; // only written
s16 slotMachine_BeamFiles[] = { 22, 23, 24, 0 };
f32 slotMachine_LightRate = 0.0f;
s32 slotMachine_IsLightStepNew = 1;
f32 slotMachine_SpotScale = 1.0f;
f32 slotMachine_BeamFade = 0.0f;
s32 slotMachine_IsSpotNew = 1;
f32 slotMachine_CurtainRate = 0.0f;
s32 slotMachine_RandSeed = 0x41C64E6D;

// Sets the camera.
void slotMachine_CameraInit(void) {
    CZoom = 1200.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 400.0f;
    Center.z = -100.0f;
}

// Unused in the game: returns the work data of an object.
SlotObjWork2 *slotMachine_WorkGet(s32 arg0, omObjData *obj) {
    return slotMachine_WorkPtrGet(obj);
}

// Runs the game: starts the reels, pays the coins, moves them, and ends the game.
void slotMachine_GameMain(omObjData *gameObj) {
    Coin *coin;
    omObjData *player;
    void *data;
    s32 anim;
    s32 symbol;
    s32 offset;
    s32 no;
    s32 i;
    s32 img;
    s32 mdl;

    slotMachine_DarkBufNo = (slotMachine_DarkBufNo + 1) % 3;
    player = *MgPlayerObjs;
    img = 0;
    switch (slotMachine_State) {
    case 0:
        if (slotMachine_IsCoinReady == 0) {
            slotMachine_RandSeedSet();
            data = DataRead(0x2A);
            anim = SprAnimRead(data);
            DataClose(data);
            no = SprCreate(0x14, 0);
            for (i = 0; i < 0x14; i++) {
                coin = &slotMachine_Coins[i];
                if (i == 0) {
                    HmfSprInit(0x20);
                    mdl = img = ReadImgPackand(0x21, 0x284, 8);
                } else {
                    mdl = (u16) HmfSprModelLink(img, 8);
                }
                coin->model = HmfSprData[mdl].model;
                HmfModelObjAttrSet(coin->model, 0x70000000, 0x70000000);
                Hu3DModelScaleSet(coin->model, 2.5f, 2.5f, 2.5f);
                coin->sprNo = no;
                SprAnimSet(no, i, anim, 0);
                SprAttrSet(no, i, 0x900C);
                HuSprAnmModeSet(no, i, 0);
                HuSprColorSet(no, i, 0xFF, 0xFF, 0xBE);
                SprScaleSet(no, i, 1.6f, 1.6f);
                coin->x = 0.0f;
                coin->y = 0.0f;
                coin->z = -300.0f;
                coin->isActive = 1;
                coin->step = 0;
                coin->unk_08 = 0;
                coin->unk_46 = 0;
                coin->timer = 0;
            }
            slotMachine_IsCoinReady = 1;
        }
        break;
    case 13:
    case 14:
    case 15:
    case 16:
        if (slotMachine_IsIsland != 0) {
            if (slotMachine_EndTimer == 0) {
                GwPlayer[slotMachine_PlayerNo].coins_mg += slotMachine_CoinNum;
                SprAttrSet(slotMachine_NumberSpr, 0, 0x8000);
                SprAttrSet(slotMachine_NumberSpr, 1, 0x8000);
                GMesCreate(2);
            } else if (slotMachine_EndTimer >= 0x3C) {
                slotMachine_State = 0x11;
            }
        } else {
            if (slotMachine_EndTimer == 0) {
                GwPlayer[slotMachine_PlayerNo].coins_mg += slotMachine_CoinNum;
                SprAttrSet(slotMachine_NumberSpr, 0, 0x8000);
                SprAttrSet(slotMachine_NumberSpr, 1, 0x8000);
                if (slotMachine_CoinNum != 0) {
                    GMesCreate(2);
                } else {
                    GMesCreate(0xE);
                }
            } else if (slotMachine_EndTimer > 0 && slotMachine_EndMusicTime == 0) {
                if (slotMachine_CoinNum == 0) {
                    if (slotMachine_EndTimer == 0x1E) {
                        PlayMusic(0x34);
                        MgPlayerMotionSet(player, 0xE);
                        slotMachine_EndMusicTime = slotMachine_EndTimer;
                    }
                } else if (GMesStatAllGet() & 2) {
                    PlayMusic((slotMachine_CoinNum == 0x14) ? 0x37 : 0x3B);
                    slotMachine_EndMusicTime = slotMachine_EndTimer;
                }
            } else {
                switch (slotMachine_CoinNum) {
                case 0:
                    if (slotMachine_EndTimer == slotMachine_EndMusicTime + 0x12) {
                        HuSndSePlayPlayer(GwPlayer[slotMachine_PlayerNo].character + 0x44A, 0);
                    } else if (slotMachine_EndTimer >= slotMachine_EndMusicTime + 0x5F) {
                        slotMachine_State = 0x11;
                    }
                    break;
                case 20:
                    if (slotMachine_EndTimer == slotMachine_EndMusicTime + 2) {
                        MgPlayerMotionSet(player, 0xD);
                    } else if (slotMachine_EndTimer == slotMachine_EndMusicTime + 0x26) {
                        HuSndSePlayPlayer(GwPlayer[slotMachine_PlayerNo].character + 0x451, 0);
                    } else if (slotMachine_EndTimer >= slotMachine_EndMusicTime + 0x5F) {
                        slotMachine_State = 0x11;
                    }
                    break;
                default:
                    if (slotMachine_EndTimer == slotMachine_EndMusicTime + 0x10) {
                        MgPlayerMotionSet(player, 0xD);
                    } else if (slotMachine_EndTimer == slotMachine_EndMusicTime + 0x24) {
                        if (slotMachine_CoinNum >= 0xA) {
                            HuSndSePlayPlayer(GwPlayer[slotMachine_PlayerNo].character + 0x451, 0);
                        }
                    } else if (slotMachine_EndTimer >= slotMachine_EndMusicTime + 0x5B) {
                        slotMachine_State = 0x11;
                    }
                    break;
                }
            }
            if (ContBtnTrg[GwPlayer[slotMachine_PlayerNo].port] & 0x9000) {
                slotMachine_IsSkip = 1;
            }
            if (slotMachine_IsSkip != 0 && slotMachine_EndTimer >= slotMachine_EndMusicTime + 0x3C) {
                HuSndSeFadeOut(0x5A);
                slotMachine_State = 0x11;
            }
        }
        slotMachine_EndTimer++;
        break;
    case 17:
        slotMachine_EndCount = -1;
        break;
    default:
        slotMachine_ReelResult = (s16) slotMachine_ReelMain();
        if (slotMachine_ReelTimer <= 0 && slotMachine_State == 8 && slotMachine_ReelResult == 0) {
            if (slotMachine_TurnsLeft > 0) {
                slotMachine_ReelStart();
                slotMachine_ReelTimer = 0x12C;
                slotMachine_TurnsLeft--;
                SprBankSet(slotMachine_NumberSpr, 0, slotMachine_TurnsLeft % 10);
                SprBankSet(slotMachine_NumberSpr, 1, slotMachine_TurnsLeft / 10);
            } else {
                if (slotMachine_CoinNum == 0) {
                    slotMachine_State = 0xC;
                }
                HuAudSeqFadeOut(0x5A);
            }
        }
        if ((slotMachine_ReelResult == 2 || slotMachine_ReelResult == 3) && slotMachine_ReelTimer <= 0) {
            slotMachine_ReelTimer += 0x1E;
            slotMachine_ReelStop();
        }
        if (slotMachine_ReelResult == 4) {
            symbol = (s16) slotMachine_ResultGet();
            if (symbol >= 0) {
                slotMachine_State = 0xA;
                switch (symbol) {
                case 1:
                    slotMachine_CoinNum += 3;
                    break;
                case 2:
                    slotMachine_CoinNum += 8;
                    break;
                case 3:
                    slotMachine_CoinNum += 5;
                    break;
                case 0:
                case 4:
                    slotMachine_CoinNum += 6;
                    break;
                case 5:
                    slotMachine_CoinNum++;
                    break;
                case 6:
                    slotMachine_CoinNum += 0xA;
                    slotMachine_State = 0xA;
                    break;
                case 7:
                    slotMachine_CoinNum += 0x14;
                    slotMachine_State = 0xB;
                    break;
                }
                PlaySound((symbol == 7) ? 0x1D9 : 0x1D7);
            }
            slotMachine_ReelTimer = 0x1E;
        }
        slotMachine_ReelTimer--;
        break;
    }
    slotMachine_LightMain();
    if (slotMachine_CoinNum != 0) {
        for (i = 0; i < slotMachine_CoinNum; i++) {
            coin = &slotMachine_Coins[i];
            if (coin->isActive != 0) {
                switch (coin->step) {
                case 0:
                    if (++coin->timer >= i * 4) {
                        offset = slotMachine_RandGet();
                        offset = offset % 480 - 0xF0;
                        coin->endX = offset;
                        coin->endY = coin->endZ = 0.0f;
                        coin->startX = coin->x;
                        coin->startY = coin->y;
                        coin->startZ = coin->z;
                        coin->step++;
                        coin->timer = 0;
                        Hu3DModelAttrChange(coin->model, 4, 0);
                    }
                    break;
                case 1:
                    coin->timer++;
                    coin->x = coin->timer * coin->endX / 16.0f;
                    coin->y = 0.0f;
                    coin->z = (0x10 - coin->timer) * coin->startZ / 16.0f;
                    if (coin->timer >= 0x10) {
                        coin->startX = coin->x;
                        coin->startY = coin->y;
                        coin->startZ = coin->z;
                        coin->timer = 0;
                        coin->step++;
                    }
                    break;
                case 2:
                    if (++coin->timer >= 0xF0) {
                        coin->timer = 0;
                        coin->step++;
                    }
                    break;
                case 3:
                    coin->timer++;
                    if (coin->timer & 1) {
                        Hu3DModelAttrChange(coin->model, 4, 4);
                    } else {
                        Hu3DModelAttrChange(coin->model, 4, 0);
                    }
                    if (coin->timer >= 0x3C) {
                        Hu3DModelAttrChange(coin->model, 4, 4);
                        coin->timer = 0;
                        coin->step++;
                        slotMachine_CoinDoneNum++;
                    }
                    break;
                }
                Hu3DModelPosSet(coin->model, coin->x, coin->y, coin->z);
                if ((s32) sqrtf((coin->x - player->trans.x) * (coin->x - player->trans.x) + (coin->y - player->trans.y) * (coin->y - player->trans.y) + (coin->z - player->trans.z) * (coin->z - player->trans.z)) <= 70.0 && coin->step != 4) {
                    coin->isActive = 0;
                    coin->step = 0;
                    Hu3DModelAttrChange(coin->model, 4, 4);
                    slotMachine_CoinDoneNum++;
                    SprAttrReset(coin->sprNo, i, 0x8000);
                    HuSprAnmModeSet(coin->sprNo, i, 1);
                    HuSprAnmSpeedSet(coin->sprNo, (s16) i, 2.0f);
                    HuSprAnmSet(coin->sprNo, i, 0, 0);
                    SprPos3DSet(coin->sprNo, (s16) i, 0, coin->x, coin->y, coin->z);
                    PlaySound(0xFC);
                }
            } else if (coin->step == 0) {
                if (HuSprAnmFlagsGet(coin->sprNo, (s16) i) & 4) {
                    SprAttrSet(coin->sprNo, i, 0x8000);
                    coin->step++;
                }
            }
        }
        if (slotMachine_CoinDoneNum == slotMachine_CoinNum && slotMachine_State == 8) {
            slotMachine_State = 0xC;
        }
    }
    if (omSysExitReq == 1 && slotMachine_State != -1) {
        slotMachine_MemFree();
        omOvlReturnEx(1);
        HuAudSeqStop();
    } else if (slotMachine_EndCount < 0) {
        if (slotMachine_IsIsland != 0) {
            HuAudFXAllFadeOut(0x28);
        }
        InitFadeOut(0, 0x14);
        gameObj->func_ptr = slotMachine_FadeWait;
    }
}

// Leaves after the picture is dark.
void slotMachine_FadeWait(void) {
    if (WipeStatGet() == 0) {
        slotMachine_GameExit();
    }
}

// Creates the two spotlights and the beam that follows the player.
void slotMachine_LightInit(void) {
    s32 sp18[3];
    s32 i;
    void *data;
    void *data2;
    void *data3;

    data = DataRead(0x14001A);
    slotMachine_DarkAnim = SprAnimRead(data);
    DataClose(data);
    slotMachine_DarkSpr = SprCreate(1, 0);
    SprAnimSet(slotMachine_DarkSpr, 0, slotMachine_DarkAnim, 0);
    SprAttrSet(slotMachine_DarkSpr, 0, 0x980C);
    HuSprAnmModeSet(slotMachine_DarkSpr, 0, 0);
    HuSprAlphaSet(slotMachine_DarkSpr, 0, 0xA0);
    SprPosSet(slotMachine_DarkSpr, 0, 0xA0, 0x78);
    for (i = 0; i < 3; i++) {
        slotMachine_DarkPictures[i] = HuMemDirectMalloc(0x9600);
    }
    data2 = DataRead(0x140019);
    sp18[0] = SprAnimRead(data2);
    DataClose(data2);
    slotMachine_SpotSpr = SprCreate(2, 0);
    for (i = 0; i < 2; i++) {
        SprAnimSet(slotMachine_SpotSpr, i, ((s16 *) sp18)[1], 0);
        SprAttrSet(slotMachine_SpotSpr, i, 0x28980C);
        HuSprAnmModeSet(slotMachine_SpotSpr, i, 0);
        SprScaleSet(slotMachine_SpotSpr, i, 1.2f, 1.2f);
        HuSprAlphaSet(slotMachine_SpotSpr, i, 0x48);
        HuSprTexMaskSet((s16) slotMachine_SpotSpr, (s16) i, 5, 5);
        HuSprTexScaleSet((s16) slotMachine_SpotSpr, (s16) i, 2.0f, 2.0f);
        SprPosSet(slotMachine_SpotSpr, i, 0x8C, 0x4A);
    }
    for (i = 0; i < 3; i++) {
        data3 = DataRead(slotMachine_BeamFiles[i] | 0x140000);
        sp18[i] = SprAnimRead(data3);
        DataClose(data3);
    }
    slotMachine_BeamSpr = SprCreate(2, 0);
    slotMachine_BeamSideSpr = SprCreate(2, 0);
    for (i = 0; i < 2; i++) {
        SprAnimSet(slotMachine_BeamSpr, i, ((s16 *) &sp18[i])[1], 0);
        SprAnimSet(slotMachine_BeamSideSpr, i, ((s16 *) sp18)[5], 0);
        SprAttrSet(slotMachine_BeamSpr, i, 0x9828);
        SprAttrSet(slotMachine_BeamSideSpr, i, 0x980C);
        HuSprAnmModeSet(slotMachine_BeamSpr, i, 0);
        HuSprAnmModeSet(slotMachine_BeamSideSpr, i, 0);
        SprScaleSet(slotMachine_BeamSpr, i, 0.001f, 1.0f);
        SprScaleSet(slotMachine_BeamSideSpr, i, 122.0f, 1.0f);
        SprPosSet(slotMachine_BeamSpr, i, 0x51, 0x78);
        HuSprAlphaSet(slotMachine_BeamSideSpr, i, 0xA0);
        SprPrioSet(slotMachine_BeamSpr, i, 0xFFFF);
        SprPrioSet(slotMachine_BeamSideSpr, i, 0xFFFF);
    }
    HuSprColorAlphaSet(slotMachine_BeamSpr, 0, 0xFF, 0xFF, 0x66, 0x76);
    HuSprAlphaSet(slotMachine_BeamSpr, 1, 0xA0);
    SprPosSet(slotMachine_BeamSideSpr, 0, 0xCB, 0x78);
    SprPosSet(slotMachine_BeamSideSpr, 1, -0x29, 0x78);
}

// The spotlights look for the player, then the beam opens; at the end it closes.
void slotMachine_LightMain(void) {
    f32 x;
    f32 y;
    s32 i;

    switch (slotMachine_State) {
    case 1:
        if (slotMachine_LightRate >= 680.0f) {
            slotMachine_SpotScale -= 0.05;
            if (slotMachine_SpotScale <= 0.0f) {
                slotMachine_SpotScale = 0.001f;
            }
            SprScaleSet(*(s32 *) &slotMachine_SpotSpr, 0, slotMachine_SpotScale, slotMachine_SpotScale);
            SprScaleSet(*(s32 *) &slotMachine_SpotSpr, 1, slotMachine_SpotScale, slotMachine_SpotScale);
        }
    case 0:
        if (slotMachine_LightRate >= 440.0f) {
            slotMachine_State = 1;
        }
        x = sindf(slotMachine_LightRate * 0.5) * 100.0f;
        y = sindf(slotMachine_LightRate) * 60.0f;
        SprPosSet(*(s32 *) &slotMachine_SpotSpr, 0, x + 160.0f, y + 100.0f);
        SprPosSet(*(s32 *) &slotMachine_SpotSpr, 1, 160.0f - x, 100.0f - y);
        ((void (*)(s32, s32, s32, s32, s32, s32, f32)) slotMachine_SpotDraw)(slotMachine_DarkSpr, 0x26, x + 160.0f, y + 100.0f, 160.0f - x, 100.0f - y, slotMachine_SpotScale - ((1.0f - slotMachine_SpotScale) * 0.4));
        slotMachine_LightRate += 8.0f;
        break;
    case 2:
        if (slotMachine_IsLightStepNew != 0) {
            slotMachine_LightRate = 0.0f;
            slotMachine_IsLightStepNew = 0;
            for (i = 0; i < 3; i++) {
                HuMemDirectFree(slotMachine_DarkPictures[i]);
            }
        }
        slotMachine_LightRate += 0.025;
        SprScaleSet(*(s32 *) &slotMachine_BeamSpr, 0, slotMachine_LightRate, 1.0f);
        SprScaleSet(*(s32 *) &slotMachine_BeamSpr, 1, slotMachine_LightRate, 1.0f);
        SprPosSet(*(s32 *) &slotMachine_BeamSideSpr, 0, (slotMachine_LightRate * 38.666) + 202.0, 0x78);
        SprPosSet(*(s32 *) &slotMachine_BeamSideSpr, 1, -42.0 - (slotMachine_LightRate * 37.9), 0x78);
        if (slotMachine_LightRate >= 1.0f) {
            SprScaleSet(*(s32 *) &slotMachine_BeamSpr, 0, 1.0f, 1.0f);
            SprScaleSet(*(s32 *) &slotMachine_BeamSpr, 1, 1.0f, 1.0f);
            slotMachine_State = 3;
            slotMachine_IsLightStepNew = 1;
        }
        break;
    case 13:
        if (slotMachine_IsLightStepNew != 0) {
            slotMachine_LightRate = 0.0f;
            slotMachine_IsLightStepNew = 0;
            SprAttrReset(*(s32 *) &slotMachine_BeamSpr, 1, 0x8000);
            SprAttrReset(*(s32 *) &slotMachine_BeamSideSpr, 0, 0x8000);
            SprAttrReset(*(s32 *) &slotMachine_BeamSideSpr, 1, 0x8000);
        }
        slotMachine_LightRate += 4.5;
        HuSprAlphaSet(*(s32 *) &slotMachine_BeamSpr, 1, slotMachine_LightRate);
        HuSprAlphaSet(*(s32 *) &slotMachine_BeamSideSpr, 0, slotMachine_LightRate);
        HuSprAlphaSet(*(s32 *) &slotMachine_BeamSideSpr, 1, slotMachine_LightRate);
        if (slotMachine_LightRate >= 160.0f) {
            slotMachine_LightRate = 1.0f;
            slotMachine_State = 0x10;
        }
        break;
    case 14:
        SprScaleSet(*(s32 *) &slotMachine_BeamSpr, 0, slotMachine_LightRate, 1.0f);
        SprScaleSet(*(s32 *) &slotMachine_BeamSpr, 1, slotMachine_LightRate, 1.0f);
        SprPosSet(*(s32 *) &slotMachine_BeamSideSpr, 0, (slotMachine_LightRate * 38.666) + 281.0 + (s32) slotMachine_LightRate, 0x78);
        SprPosSet(*(s32 *) &slotMachine_BeamSideSpr, 1, (160.0f - ((slotMachine_LightRate * 38.0f) + 122.0f)), 0x78);
        slotMachine_LightRate -= 0.05;
        if (slotMachine_LightRate <= 0.0f) {
            slotMachine_IsBeamOn = 0;
            SprAttrSet(*(s32 *) &slotMachine_BeamSpr, 0, 0x8000);
            SprAttrSet(*(s32 *) &slotMachine_BeamSpr, 1, 0x8000);
            SprAttrSet(*(s32 *) &slotMachine_BeamSideSpr, 1, 0x8000);
            SprPosSet(*(s32 *) &slotMachine_BeamSideSpr, 0, 0xA0, 0x78);
            SprScaleSet(*(s32 *) &slotMachine_BeamSideSpr, 0, 160.0f, 1.0f);
        }
        break;
    }
}

// Puts the beam over the player.
void slotMachine_LightPosSet(s32 state, s32 step, s32 x, s32 y, s32 z) {
    s16 *member;
    f32 screenX;
    s32 i;

    if (state != 0) {
        if (slotMachine_State < 0xD) {
            SprPos3DSet((s16) slotMachine_BeamSpr, 0, 0, x, y, z);
            ((s16 *) HuSprGet((s16) slotMachine_BeamSpr, 0))[0x21] = 0x78;
        }
    } else if (slotMachine_State >= 3) {
        if (step == 5) {
            slotMachine_BeamFade += 4.5;
            HuSprAlphaSet(slotMachine_BeamSpr, 1, 160.0f - slotMachine_BeamFade);
            HuSprAlphaSet(slotMachine_BeamSideSpr, 0, 160.0f - slotMachine_BeamFade);
            HuSprAlphaSet(slotMachine_BeamSideSpr, 1, 160.0f - slotMachine_BeamFade);
        }
        for (i = 0; i < 2; i++) {
            SprPos3DSet((s16) slotMachine_BeamSpr, (s16) i, 0, x, y, z);
            member = (s16 *) HuSprGet((s16) slotMachine_BeamSpr, (s16) i);
            member[0x21] = 0x78;
        }
        screenX = member[0x20];
        SprPosSet(slotMachine_BeamSideSpr, 0, screenX + 122.0f + 38.0f, 0x78);
        SprPosSet(slotMachine_BeamSideSpr, 1, (screenX - 122.0f) - 38.0f, 0x78);
    }
}

// Draws the two round spots into the dark picture.
void slotMachine_SpotDraw(s16 grpNo, s32 radius, s32 x1, s32 y1, s32 x2, s32 y2, f32 scale) {
    s32 anim;
    SlotMachine_Bitmap *bmp;
    s32 size;
    s32 size2;
    s32 i;
    s32 j;
    s32 k;
    s32 pos;
    s32 no;
    s32 ofs;
    s32 row1;
    s32 row2;
    s32 row3;
    f32 inv;
    f32 half;

    anim = HuSprGet(grpNo, 0);
    bmp = &(*((SlotMachine_Bitmap ***) anim)[19])[((s16 *) anim)[41]];
    size = radius * 2;
    if (slotMachine_IsSpotNew != 0) {
        for (i = 0; i < 3; i++) {
            pos = 0;
            for (j = 0; j < bmp->height; j++) {
                for (k = 0; k < bmp->width; k += 2, pos++) {
                    slotMachine_DarkPictures[i][pos] = 0xFF;
                }
            }
            slotMachine_SpotX1[i] = x1;
            slotMachine_SpotY1[i] = y1;
            slotMachine_SpotX2[i] = x2;
            slotMachine_SpotY2[i] = y2;
        }
        slotMachine_DarkPictureOld = bmp->data;
        slotMachine_IsSpotNew = 0;
    } else {
        for (j = 0; j < size; j++) {
            row1 = (j + slotMachine_SpotY1[slotMachine_DarkBufNo] - radius) * bmp->width;
            row2 = (j + slotMachine_SpotY2[slotMachine_DarkBufNo] - radius) * bmp->width;
            for (k = 0; k < size; k += 2) {
                pos = (row1 + (k + slotMachine_SpotX1[slotMachine_DarkBufNo] - radius)) * 0.5;
                slotMachine_DarkPictures[slotMachine_DarkBufNo][pos] = 0xFF;
                pos = (row2 + (k + slotMachine_SpotX2[slotMachine_DarkBufNo] - radius)) * 0.5;
                slotMachine_DarkPictures[slotMachine_DarkBufNo][pos] = 0xFF;
            }
        }
    }
    bmp->data = slotMachine_DarkPictures[slotMachine_DarkBufNo];
    inv = 1.0f / scale;
    half = inv * 0.5;
    ofs = radius * scale;
    size2 = size * scale;
    for (j = 0; j < size2; j++) {
        row1 = (y1 + j - ofs) * bmp->width;
        row2 = (y2 + j - ofs) * bmp->width;
        row3 = (s32) (j * inv) * radius;
        for (k = 0; k < size2; k += 2) {
            no = row3 + k * half;
            pos = (row1 + (x1 + k - ofs)) * 0.5;
            slotMachine_DarkPictures[slotMachine_DarkBufNo][pos] &= slotMachine_SpotPicture[no];
            pos = (row2 + (x2 + k - ofs)) * 0.5;
            slotMachine_DarkPictures[slotMachine_DarkBufNo][pos] &= slotMachine_SpotPicture[no];
        }
    }
    slotMachine_SpotX1[slotMachine_DarkBufNo] = x1;
    slotMachine_SpotY1[slotMachine_DarkBufNo] = y1;
    slotMachine_SpotX2[slotMachine_DarkBufNo] = x2;
    slotMachine_SpotY2[slotMachine_DarkBufNo] = y2;
}

// The stage: copies the picture of the background, opens the curtains, moves the lever and the block, and shows the lights of a win.
void slotMachine_StageMain(omObjData *obj) {
    SlotObjView *work;
    SlotMachine_BgWork *member;
    SlotMachine_BgCell *image;
    u16 *src;
    s32 i;
    f32 t;
    f32 rot;
    f32 x;
    f32 y;

    work = slotMachine_WorkPtrGet(obj);
    switch (slotMachine_State) {
    case -1:
        switch (work->work[0][0]) {
        case 0:
            slotMachine_BgPicture = HuMemDirectMalloc(0x25800);
            for (i = 0; i < 20; i++) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
            }
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            work->work[0][0]++;
            work->work[0][1] = 0;
            break;
        case 1:
            if (++work->work[0][1] >= 12) {
                work->work[0][0]++;
                Hu3DInitF = 0;
                InitFadeOut(0, 1);
            } else if (work->work[0][1] == 4) {
                SetFadeInTypeAndTime(0, 1);
            }
            break;
        case 2:
            if (++work->work[0][1] >= 3) {
                work->work[0][0]++;
            }
            break;
        case 3:
            src = (u16 *) 0x80360000;
            for (i = 0; i < 0x12C00; i++) {
                slotMachine_BgPicture[i] = src[i];
            }
            member = HuSprGet((s16) slotMachine_BgSpr, 0);
            image = &member->head->cell[member->no];
            slotMachine_BgPictureOld = image->data;
            member->head->unk_18 = 0x10;
            member->head->unk_1A = 0xFF;
            image->data = slotMachine_BgPicture;
            image->unk_4 = 320;
            image->unk_6 = 240;
            image->unk_8 = 160;
            image->unk_A = 120;
            SprScaleSet(slotMachine_BgSpr, 0, 1.0f, 1.0f);
            work->work[0][0]++;
            work->work[0][1] = 0;
            break;
        case 4:
            Hu3DInitF = 1;
            for (i = 0; i < 9; i++) {
                Hu3DModelAttrChange(obj->model[i], 4, 0);
            }
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[6], 4, 4);
            Hu3DModelAttrChange(obj->model[7], 4, 4);
            Hu3DModelAttrChange(obj->model[12], 4, 0);
            Hu3DModelAttrChange(obj->model[13], 4, 0);
            Hu3DModelAttrChange(obj->model[14], 4, 0);
            Hu3DModelAttrChange(obj->model[16], 4, 0);
            for (i = 0; i < 2; i++) {
                SprAttrReset(slotMachine_SpotSpr, i, 0x8000);
            }
            SprAttrReset(slotMachine_DarkSpr, 0, 0x8000);
            work->work[0][0]++;
            work->work[0][1] = 0;
            break;
        case 5:
            work->work[0][1]++;
            Hu3DModelVtxBlend(obj->model[14], obj->model[15], 0.0f);
            Hu3DModelVtxBlend(obj->model[16], obj->model[17], 0.0f);
            if (work->work[0][1] >= 3) {
                osViBlack(0);
                work->work[0][0] = 0;
                work->work[0][1] = 0;
                slotMachine_State = 0;
                slotMachine_CurtainRate = 0.0f;
                PlaySound(0x1AF);
                SetFadeInTypeAndTime(0, 16);
            }
            break;
        }
        break;
    case 1:
        if (slotMachine_CurtainRate <= 1.0) {
            Hu3DModelVtxBlend(obj->model[14], obj->model[15], slotMachine_CurtainRate);
            Hu3DModelVtxBlend(obj->model[16], obj->model[17], slotMachine_CurtainRate);
        } else {
            Hu3DModelVtxBlend(obj->model[14], obj->model[15], 1.0f);
            Hu3DModelVtxBlend(obj->model[16], obj->model[17], 1.0f);
        }
        if ((omPauseChk()) + omAllPauseF == 0) {
            slotMachine_CurtainRate += 0.025;
        }
        if (slotMachine_CurtainRate >= 1.5) {
            for (i = 0; i < 2; i++) {
                SprAttrReset(slotMachine_BeamSideSpr, i, 0x8000);
                SprAttrReset(slotMachine_BeamSpr, i, 0x8000);
                SprAttrSet(slotMachine_SpotSpr, i, 0x8000);
            }
            SprAttrSet(slotMachine_DarkSpr, 0, 0x8000);
            slotMachine_State = 2;
            slotMachine_CurtainRate = 1.0f;
        }
        break;
    case 3:
        if (slotMachine_LeverRot > 0.0) {
            slotMachine_LeverX = HmfModelData[obj->model[4]].hmf->nodes->mtx[3][0];
            slotMachine_LeverY = HmfModelData[obj->model[4]].hmf->nodes->mtx[3][1];
            slotMachine_LeverZ = HmfModelData[obj->model[4]].hmf->nodes->mtx[3][2];
            HmfModelData[obj->model[4]].hmf->nodes->mtx[3][0] = 0.0f;
            HmfModelData[obj->model[4]].hmf->nodes->mtx[3][1] = 0.0f;
            HmfModelData[obj->model[4]].hmf->nodes->mtx[3][2] = 0.0f;
            Hu3DModelPosSet(obj->model[4], slotMachine_LeverX * 20.0f * 0.05, slotMachine_LeverY * 20.0f * 0.05, slotMachine_LeverZ * 20.0f * 0.05);
            slotMachine_State = 4;
            PlayMusic(0x1E);
        }
        break;
    case 4:
        Hu3DModelRotSet(obj->model[4], slotMachine_LeverRot, 0.0f, 0.0f);
        if ((s32) (slotMachine_LeverRot / 3.6) == 1) {
            PlaySound(0x1D2);
        }
        if (slotMachine_LeverRot >= 80.0) {
            slotMachine_ReelStart();
            slotMachine_TurnsLeft--;
            SprBankSet(slotMachine_NumberSpr, 0, slotMachine_TurnsLeft % 10);
            SprBankSet(slotMachine_NumberSpr, 1, slotMachine_TurnsLeft / 10);
            slotMachine_ReelTimer = 600;
            slotMachine_State = 5;
        }
        break;
    case 5:
        if ((omPauseChk()) + omAllPauseF == 0) {
            slotMachine_LeverRot -= 10;
        }
        Hu3DModelRotSet(obj->model[4], slotMachine_LeverRot, 0.0f, 0.0f);
        if (slotMachine_LeverRot <= 0.0) {
            work->work[0][1] = 30;
            work->work[0][2] = 0;
            slotMachine_State = 6;
        }
        break;
    case 6:
        if ((omPauseChk()) + omAllPauseF == 0) {
            work->work[0][1]--;
            work->work[0][2] = (work->work[0][2] + 30) % 360;
        }
        rot = -work->work[0][1] * sindf(work->work[0][2]);
        Hu3DModelRotSet(obj->model[4], rot, 0.0f, 0.0f);
        if (work->work[0][1] <= 0) {
            work->work[0][1] = 0;
            work->work[0][2] = 0;
            HmfModelData[obj->model[4]].hmf->nodes->mtx[3][0] = slotMachine_LeverX;
            HmfModelData[obj->model[4]].hmf->nodes->mtx[3][1] = slotMachine_LeverY;
            HmfModelData[obj->model[4]].hmf->nodes->mtx[3][2] = slotMachine_LeverZ;
            Hu3DModelPosSet(obj->model[4], 0.0f, 0.0f, 0.0f);
            slotMachine_State = 7;
        }
        break;
    case 11:
        obj->rot.z = sindf((work->work[0][1] + 1) * 11.25) * 10.0f;
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, obj->rot.z);
    case 10:
        t = sindf((work->work[0][1] + 1) * 22.5) * 0.1;
        obj->scale.x = t + 1.0;
        t = -sindf((work->work[0][1] + 1) * 22.5) * 0.1;
        obj->scale.y = t + 1.0;
        Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelScaleSet(obj->model[4], obj->scale.x, obj->scale.y, obj->scale.z);
    case 9:
        if (work->work[0][1] <= 60) {
            if (work->work[0][1] == 0) {
                Hu3DModelAttrChange(obj->model[13], 4, 4);
                Hu3DModelAttrChange(obj->model[18], 4, 0);
                Hu3DModelAttrChange(obj->model[19], 4, 0);
                omVibrate(slotMachine_PlayerNo, 2, 2, 20);
            }
            x = sindf(work->work[0][1] * 9) * 12.0f * 20.0f;
            y = sindf(work->work[0][1] * 18) * 8.0f * 20.0f;
            slotMachine_RayVtxSet(obj->model[18], x, -y, 0);
            slotMachine_RayVtxSet(obj->model[19], -x, y, 0);
        } else {
            y = (80 - work->work[0][1]) * 0.05;
            slotMachine_RayVtxSet(obj->model[18], y, y, 1);
            slotMachine_RayVtxSet(obj->model[19], y, y, 1);
        }
        if ((omPauseChk()) + omAllPauseF == 0) {
            work->work[0][1]++;
            if (!(work->work[0][1] & 1)) {
                Hu3DModelAttrChange(obj->model[work->work[0][2] + 9], 4, 4);
                work->work[0][2] = (work->work[0][2] + 1) % 3;
                Hu3DModelAttrChange(obj->model[work->work[0][2] + 9], 4, 0);
                if (!(work->work[0][1] & 3)) {
                    Hu3DModelAttrChange(obj->model[work->work[0][3] + 6], 4, 4);
                    work->work[0][3] ^= 1;
                    Hu3DModelAttrChange(obj->model[work->work[0][3] + 6], 4, 0);
                    if (work->work[0][1] >= 80) {
                        work->work[0][1] = 0;
                        Hu3DModelAttrChange(obj->model[18], 4, 4);
                        Hu3DModelAttrChange(obj->model[19], 4, 4);
                        Hu3DModelAttrChange(obj->model[6], 4, 4);
                        Hu3DModelAttrChange(obj->model[7], 4, 4);
                        Hu3DModelAttrChange(obj->model[13], 4, 0);
                        Hu3DModelAttrChange(obj->model[8], 4, 0);
                        Hu3DModelAttrChange(obj->model[9], 4, 4);
                        Hu3DModelAttrChange(obj->model[10], 4, 4);
                        Hu3DModelAttrChange(obj->model[11], 4, 4);
                        if (slotMachine_State == 10 || slotMachine_State == 11) {
                            obj->scale.x = obj->scale.y = 1.0f;
                            obj->rot.z = 0.0f;
                            Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
                            Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, obj->rot.z);
                            Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
                            Hu3DModelScaleSet(obj->model[4], obj->scale.x, obj->scale.y, obj->scale.z);
                        }
                        slotMachine_State = 8;
                    }
                }
            }
        }
        break;
    case 14:
    case 15:
        if (slotMachine_CurtainRate == 1.0) {
            HuAudSeqFadeOut(0x5A);
        }
        if (slotMachine_CurtainRate > 0.0) {
            Hu3DModelVtxBlend(obj->model[14], obj->model[15], slotMachine_CurtainRate);
            Hu3DModelVtxBlend(obj->model[16], obj->model[17], slotMachine_CurtainRate);
        } else {
            Hu3DModelVtxBlend(obj->model[14], obj->model[15], 0.0f);
            Hu3DModelVtxBlend(obj->model[16], obj->model[17], 0.0f);
        }
        if ((omPauseChk()) + omAllPauseF == 0) {
            slotMachine_CurtainRate -= 0.02;
        }
        if (slotMachine_CurtainRate <= 0.65) {
            slotMachine_State = 14;
        }
        if (slotMachine_CurtainRate <= -0.5) {
            slotMachine_State = 16;
            slotMachine_CurtainRate = 0.0f;
        }
        break;
    }
    if (slotMachine_IsBlockHit != 0) {
        if ((omPauseChk()) + omAllPauseF == 0) {
            if (work->work[0][0] == 0 && (slotMachine_ReelResult == 2 || slotMachine_ReelResult == 3)) {
                slotMachine_ReelStop();
                slotMachine_ReelTimer = 300;
            }
            work->work[0][0] += 18;
        }
        Hu3DModelPosSet(obj->model[3], 0.0f, (cosdf(work->work[0][0]) * 2.0f + 14.0) * 20.0, -70.0f);
        Hu3DModelScaleSet(obj->model[5], 0.35 - cosdf(work->work[0][0]) * 0.1, 1.0f, 0.35 - cosdf(work->work[0][0]) * 0.1);
        if (work->work[0][0] >= 90) {
            work->work[0][0] = 0;
            Hu3DModelScaleSet(obj->model[5], 0.35f, 1.0f, 0.35f);
            slotMachine_IsBlockHit = 0;
        }
    }
}

// Moves or scales the points of a ray of light.
void slotMachine_RayVtxSet(s16 modelId, f32 x, f32 y, s32 mode) {
    s16 i;
    s16 num;
    HmfData *hmf2;
    HmfVtx *dst;
    HmfVtx *src;

    hmf2 = HmfModelData[modelId].hmf;
    src = hmf2->vtx;
    dst = hmf2->vtxBuf[Hu3DBufNo];
    num = hmf2->vtxNum;
    if (mode == 0) {
        for (i = 0; i < num; i++) {
            *dst = *src;
            if (i != 1) {
                dst->x = src->x + (x * 0.5);
                dst->z = src->z + (y * 0.5);
            }
            src++;
            dst++;
        }
    } else if (mode == 1) {
        for (i = 0; i < num; i++) {
            *dst = *src;
            if (i != 1) {
                dst->x = src->x * x;
                dst->z = src->z * y;
            }
            src++;
            dst++;
        }
    }
}

// The player: swings on the lever at the start, then plays, and walks to the middle at the end.
void slotMachine_PlayerMain(omObjData *obj) {
    PlayerWork *playerWork;
    SlotObjView *work;
    f32 scale;
    f32 height;
    s32 state;
    s8 port;

    scale = 0.0f;
    playerWork = obj->data;
    work = slotMachine_WorkPtrGet(obj);
    if (work->state >= 0) {
        work->state |= 0x80C0;
        work->flags = 1;
        ((s16 *) work)[2] = ((s16 *) work)[3] = 4;
        work->pos.x = HmfModelData[obj->model[0]].posX;
        work->pos.y = HmfModelData[obj->model[0]].posY;
        work->pos.z = HmfModelData[obj->model[0]].posZ;
        work->work[1][0] = 0;
        work->work[0][0] = 0;
        work->work[0][1] = 48;
        playerWork->velY = 0.0f;
        MgPlayerMotionSet(obj, 1);
        *(s32 *) &slotMachine_ComLevel = GwPlayer[playerWork->playerNo].cpu_difficulty;
        return;
    }
    port = playerWork->padNo;
    state = MgPlayerStateGet((s32) obj);
    switch (work->time) {
    case 0:
        work->rot.x = work->pos.x;
        work->rot.y = work->pos.y;
        switch (work->work[0][0]) {
        case 0:
            obj->rot.x = work->work[3][3];
            obj->rot.y = 180.0f;
            obj->rot.z = 0.0f;
            playerWork->angle = 0.0f;
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            if (slotMachine_State == 3) {
                Hu3DModelAttrChange(obj->model[1], 4, 0);
                MgPlayerMotionSet(obj, 0x23);
                work->work[0][0] = 1;
            }
            break;
        case 1:
            Hu3DMotionTimeSet(obj->model[0], 8.0f);
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            work->pos.y += -28.8;
            if (work->pos.y <= 350.0) {
                slotMachine_LeverRot = 0;
                work->work[0][0] = 2;
            }
            break;
        case 2:
            slotMachine_LeverRot += 3.6;
            work->pos.y = (cosdf(slotMachine_LeverRot) * 15.0f + 2.5) * 20.0;
            work->pos.z = (sindf(slotMachine_LeverRot) * 15.0f - 17.5) * 20.0;
            if (slotMachine_LeverRot >= 80.0) {
                slotMachine_LeverRot = 80;
                obj->rot.x = 0.0f;
                obj->rot.y = 45.0f;
                obj->rot.z = 0.0f;
                work->pos.y = 0.0f;
                playerWork->angle = 135.0f;
                Hu3DMotionAttrChange(obj->model[0], 1, 0);
                MgPlayerMotionSet(obj, 6);
                work->work[0][0] = 3;
                work->work[0][2] = 0;
            }
            break;
        case 3:
            work->work[0][2] += 3;
            work->pos.x = (sindf(work->work[0][2]) * 15.0f + -20.0f) * 20.0f;
            work->pos.y = (sindf(work->work[0][2] * 2) * 30.0f + 2.5 - sindf(work->work[0][2]) * 2.5) * 20.0;
            work->pos.z = (sindf(work->work[0][2]) * 2.5 + -2.5) * 20.0;
            if (work->work[0][2] == 45) {
                MgPlayerMotionSet(obj, 9);
            }
            if (work->work[0][2] >= 90) {
                HuSndSePlayPlayer(GwPlayer[playerWork->playerNo].character + 0x12E, 0);
                work->work[0][0] = 4;
                work->work[0][2] = 0;
            }
            break;
        case 4:
            work->work[0][2] += 6;
            work->pos.x = (sindf(work->work[0][2]) * 5.0f + -5.0f) * 20.0f;
            work->pos.y = sindf(work->work[0][2] * 2) * 5.0f * 20.0f;
            if (work->work[0][2] >= 90) {
                HuSndSePlayPlayer(GwPlayer[playerWork->playerNo].character + 0x12E, 0);
                MgPlayerMotionSet(obj, 0xB);
                work->work[0][0] = 5;
                work->work[0][2] = 0;
            }
            break;
        case 5:
            playerWork->angle += 1.0f;
            obj->rot.y -= 1.0f;
            if (obj->rot.y == 10.0) {
                SprAttrSet(slotMachine_BeamSpr, 1, 0x8000);
                SprAttrSet(slotMachine_BeamSideSpr, 0, 0x8000);
                SprAttrSet(slotMachine_BeamSideSpr, 1, 0x8000);
            }
            if (obj->rot.y <= 0.0) {
                MgPlayerMotionSet(obj, 0);
                work->time = 1;
                work->work[0][0] = 0;
                work->work[0][2] = 0;
                Hu3DModelAttrChange(D_800FFA22_SlotMachine, 4, 0);
                slotMachine_ReelTimer = 300;
                slotMachine_State = 8;
                D_800F64F2 = 0;
                playerWork->angle = 0.0f;
            }
            break;
        }
        break;
    case 1:
        work->rot.x = obj->trans.x;
        work->rot.y = obj->trans.y;
        if (GwPlayer[playerWork->playerNo].flags & 1) {
            ContStkY[port] = 0;
            ContStkX[port] = 0;
            ContBtnTrg[port] = 0;
            ContBtn[port] = 0;
            if (state & 2) {
                switch (work->work[0][0]) {
                case 0:
                    if (work->work[0][1] == 0) {
                        ContBtn[port] = ContBtnTrg[port] |= 0x8000;
                        work->work[0][0]++;
                    } else if (slotMachine_ReelResult == 2 && !(slotMachine_RandGet() & 0x1F)) {
                        ContBtn[port] = ContBtnTrg[port] |= 0x8000;
                        work->work[0][0]++;
                    } else {
                        work->work[0][1]--;
                    }
                    break;
                case 1:
                    work->work[0][1] = slotMachine_ComWaitGet();
                    if (work->work[0][1] != 0) {
                        work->work[0][0]++;
                        work->work[0][1] += rand8() % (12 - *(s32 *) &slotMachine_ComLevel * 2) - (6 - *(s32 *) &slotMachine_ComLevel);
                    }
                    break;
                case 2:
                    if (work->work[0][1] < 7) {
                        ContBtn[port] = ContBtnTrg[port] |= 0x8000;
                        work->work[0][0]++;
                        work->work[0][1] = 0;
                    } else {
                        work->work[0][1]--;
                    }
                    break;
                case 3:
                    work->work[0][1] = slotMachine_ComWaitGet();
                    if (work->work[0][1] != 0) {
                        work->work[0][0]++;
                        work->work[0][1] += rand8() % (24 - *(s32 *) &slotMachine_ComLevel * 2) - (12 - *(s32 *) &slotMachine_ComLevel);
                    }
                    break;
                case 4:
                    if (work->work[0][1] < 7) {
                        ContBtn[port] = ContBtnTrg[port] |= 0x8000;
                        work->work[0][0]++;
                        work->work[0][1] = 20;
                    } else {
                        work->work[0][1]--;
                    }
                    break;
                case 5:
                    if (work->work[0][1] == 0) {
                        work->work[0][0]++;
                    }
                    work->work[0][1]--;
                    break;
                case 6:
                    if (slotMachine_State != 12) {
                        ContStkX[port] = -60;
                        if (obj->trans.x <= -230.0) {
                            work->work[0][0]++;
                        }
                    }
                    break;
                }
            } else {
                switch (work->work[0][0]) {
                case 6:
                    if (slotMachine_State != 12) {
                        ContStkX[port] = -60;
                        if (obj->trans.x <= -230.0) {
                            work->work[0][0]++;
                        }
                    }
                    break;
                case 7:
                    if (slotMachine_State != 12) {
                        ContStkX[port] = 60;
                        if (obj->trans.x >= 230.0) {
                            work->work[0][0]--;
                        }
                    }
                    break;
                }
            }
        }
        if (slotMachine_State == 12) {
            ContBtn[port] &= 0x7FFF;
            ContBtnTrg[port] &= 0x7FFF;
        }
        MgPlayerMain(obj);
        obj->trans.z = 0.0f;
        if (fabs(obj->trans.x) > 245.0) {
            obj->trans.x = work->rot.x;
        }
        work->pos.x = obj->trans.x;
        work->pos.y = obj->trans.y;
        work->pos.z = obj->trans.z;
        if (state & 0x120) {
            if (fabs(work->pos.x) < 60.0 && fabs(work->pos.z) < 60.0) {
                if (work->pos.y + playerWork->height >= 280.0 && work->pos.y + playerWork->height <= 340.0 && playerWork->velY < 0.0) {
                    slotMachine_IsBlockHit = 1;
                    playerWork->velY = 0.0f;
                    HuAudFXPlayPlayerChecked(0x194, 0);
                } else if (work->pos.y + playerWork->height >= 290.0) {
                    work->pos.x = work->rot.x;
                }
            }
        } else if (obj->trans.y <= 10.0 && slotMachine_State == 12) {
            HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, 0.0f, 0.0f);
            obj->trans.y = 0.0f;
            work->time = 2;
        }
        break;
    case 2:
        work->rot.x = work->pos.x;
        work->rot.y = work->pos.y;
        MgPlayerMotionSet(obj, 1);
        if (work->pos.x >= 0.0f) {
            work->pos.x -= 8.0;
            playerWork->angle = 90.0f;
            obj->rot.x = 0.0f;
            obj->rot.y = 270.0f;
            obj->rot.z = 0.0f;
        } else {
            work->pos.x += 8.0;
            playerWork->angle = -90.0f;
            obj->rot.x = 0.0f;
            obj->rot.y = 90.0f;
            obj->rot.z = 0.0f;
        }
        if (work->rot.x * work->pos.x <= 0.0f) {
            MgPlayerMotionSet(obj, 0);
            work->pos.x = 0.0f;
            slotMachine_State = 13;
            playerWork->angle = 0.0f;
            obj->rot.x = 0.0f;
            obj->rot.y = 0.0f;
            obj->rot.z = 0.0f;
            work->time++;
        }
        break;
    }
    obj->trans.x = work->pos.x;
    obj->trans.y = work->pos.y;
    obj->trans.z = work->pos.z;
    height = work->pos.y / 20.0f;
    if (height > 0.0) {
        scale = 1.0 - height * 0.025;
    } else {
        scale = 1.0f;
    }
    Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 4.0f, obj->trans.z);
    slotMachine_LightPosSet(work->time, work->work[0][0], work->pos.x, work->pos.y, work->pos.z);
    if (work->time != 1) {
        MgPlayerMotionUpdate(obj);
    }
}

// Frees the memory and gives the pictures their own data back.
void slotMachine_MemFree(void) {
    s32 i;
    s16 *member;
    s32 **images;
    s32 *data;

    for (i = 0; i < 3; i++) {
        HuMemDirectFree((void *) D_800FFA3C_SlotMachine[i]);
        HuMemDirectFree((void *) D_800FFA48_SlotMachine[i]);
        if (slotMachine_State < 3) {
            HuMemDirectFree(slotMachine_DarkPictures[i]);
        }
    }
    HuMemDirectFree(slotMachine_BgPicture);
    member = HuSprGet((s16) slotMachine_BgSpr, 0);
    images = ((s32 ***) member)[0x13];
    data = &(*images)[member[0x29] * 3];
    *data = slotMachine_BgPictureOld;
    member = HuSprGet((s16) slotMachine_DarkSpr, 0);
    images = ((s32 ***) member)[0x13];
    data = &(*images)[member[0x29] * 3];
    *data = slotMachine_DarkPictureOld;
    slotMachine_WorkKill();
}

// Gives an object its work data.
SlotObjWork *slotMachine_WorkCreate(omObjData *obj) {
    SlotObjWork *work = slotMachine_Works[slotMachine_WorkNum++] = HuMemDirectMalloc(sizeof(SlotObjWork));

    obj->work[0] = (u32)work >> 24;
    obj->work[1] = (u32)work >> 16;
    obj->work[2] = (u32)work >> 8;
    obj->work[3] = (u32)work;
    work->isInit = 0;
    work->flags = 0;
    work->state = 0;
    work->obj = obj;
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    work->unk1C.x = work->unk1C.y = work->unk1C.z = 0.0f;
    work->unk28.x = work->unk28.y = work->unk28.z = 0.0f;
    work->unk40[0] = work->unk40[1] = work->unk40[2] = work->unk40[3] = 0;
    work->unk48[0] = work->unk48[1] = work->unk48[2] = work->unk48[3] = 0;
    work->unk50[0] = work->unk50[1] = work->unk50[2] = work->unk50[3] = 0;
    work->unk58[0] = work->unk58[1] = work->unk58[2] = work->unk58[3] = 0;
    return work;
}

// Frees all work data.
void slotMachine_WorkKill(void) {
    s16 i;

    for (i = 0; i < slotMachine_WorkNum; i++) {
        if (slotMachine_Works[i] != NULL) {
            HuMemDirectFree(slotMachine_Works[i]);
        }
    }
}

// Returns the pointer that is kept in the work bytes.
SlotObjView *slotMachine_WorkPtrGet(omObjData *obj) {
    return (SlotObjView *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

// Changes the seed of the random numbers.
void slotMachine_RandSeedSet(void) {
    slotMachine_RandSeed = rand8() * slotMachine_RandSeed;
}

// Returns a random number.
s32 slotMachine_RandGet(void) {
    u32 value;

    value = slotMachine_RandSeed = (slotMachine_RandSeed * 0x41C64E6D) + 0x3039;
    return (value >> 0x10) + ((value << 0x10) >> 0x1F);
}
