// Bombs Away: the ship, the shells, the water and the effects.
#include "common.h"
#include "BombsAway.h"

u16 bombsAway_IntroStep = 0;
u16 bombsAway_IntroTime = 0;
s16 bombsAway_BackY = 54;
Vec3f bombsAway_IntroSplashPos1 = { 1000.0f, 0.0f, -1000.0f };
Vec3f bombsAway_IntroSplashPos2 = { 800.0f, 0.0f, -800.0f };

u8 bombsAway_SplashVtx[] = {
    0xFF, 0x83, 0x00, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x83,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x7D, 0x00, 0xFA,
    0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x7D, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x08, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0xFF,
};

s16 bombsAway_SplashBufNo = 0;
u16 bombsAway_WaterWaveTime = 0;
f32 bombsAway_WaterTexX = 0.0f;
f32 bombsAway_WaterTexY = 0.0f;
u32 bombsAway_RandomSeed = 0x19971204;
u16 bombsAway_ShipBobAngle = 0;
u16 bombsAway_ShipSwayAngle = 180; // counted, but not used

// Makes the water, the ship and the effects.
void bombsAway_SeaInit(void) {
    void *data;
    s16 anim;

    bombsAway_EffectSpriteInit();
    HmfLightColorSet(0, 100, 100, 100);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightDirSet(1, 0.0f, 1000.0f, 5000.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 6000.0f);
    omAddObj(19, 0, 0, -1, bombsAway_EffectInit);
    omAddObj(12, 2, 0, -1, bombsAway_ShipInit);
    omSetStatBit(omAddObj(12, 1, 0, -1, bombsAway_WaterInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    bombsAway_CloudInit();
    bombsAway_ShellInit();
    bombsAway_SplashInit();
    bombsAway_CameraIntroSet();
    data = DataRead(0x350013);
    anim = SprAnimRead(data);
    DataClose(data);
    bombsAway_BackSprite = SprCreate(1, 0);
    SprAnimSet(bombsAway_BackSprite, 0, anim, 0);
    SprAttrSet(bombsAway_BackSprite, 0, HUSPR_ATTR_BACK);
    SprPosSet(bombsAway_BackSprite, 0, 160, 120);
    SprScaleSet(bombsAway_BackSprite, 0, 2.0f, 2.2f);
    SprAttrSet(bombsAway_BackSprite, 0, 0x503C);
    D_80100780_BombsAway = 1;
    D_80100B6A_BombsAway = 0;
}

// Starts the control of the effects.
void bombsAway_EffectInit(omObjData *obj) {
    obj->func_ptr = bombsAway_EffectMain;
}

// Moves the effects and the shells.
void bombsAway_EffectMain(void) {
    bombsAway_SplashMain();
    bombsAway_CloudMain();
    bombsAway_ShellMain();
    bombsAway_EffectSpriteMain();
}

// Hides the water and frees its data.
void bombsAway_SeaExit(void) {
    bombsAway_WaterExit();
    bombsAway_SplashExit();
}

// Camera of the game.
void bombsAway_CameraGameSet(void) {
    CRot.x = -22.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = -5.0f;
    Center.y = 254.5f;
    Center.z = 1.0f;
    CZoom = 1378.0f;
}

// Camera of the opening.
void bombsAway_CameraIntroSet(void) {
    CRot.x = 3.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = -5.0f;
    Center.y = 86.5f;
    Center.z = 1.0f;
    CZoom = 2.5f;
}

// The opening: the ship comes closer and fires two shells, which fall into the water.
void bombsAway_IntroMain(omObjData *obj) {
    u16 model;

    model = obj->model[0];
    if (bombsAway_IntroStep == 0) {
        bombsAway_Ship.z += 25.0;
        bombsAway_Ship.x -= 5.0;
        bombsAway_IntroTime++;
        if (bombsAway_IntroTime == 5) {
            bombsAway_ShipFire(1500.0f, 500.0f, 1.0f, 0);
        }
        if (bombsAway_IntroTime == 14) {
            bombsAway_ShipFire(1500.0f, 500.0f, 1.0f, 0);
        }
        bombsAway_BackY = 0x93;
        if (bombsAway_Ship.z > 50.0) {
            bombsAway_Ship.x = 500.0f;
            bombsAway_Ship.z = -2250.0f;
            bombsAway_Ship.rotY = 0.0f;
            bombsAway_CameraGameSet();
            CZoom = 1000.0f;
            Hu3DModelAttrChange(model, 4, 0);
            Hu3DModelAttrChange(model, 4, 0);
            bombsAway_BackY = 0x3A;
            bombsAway_IntroStep++;
            bombsAway_IntroTime = 0;
        }
    } else if (bombsAway_IntroStep == 1) {
        if (bombsAway_IntroTime == 18) {
            bombsAway_SplashAdd(bombsAway_IntroSplashPos1.x, bombsAway_IntroSplashPos1.y, bombsAway_IntroSplashPos1.z, 1.0f);
            bombsAway_SoundPan(PlaySound(0x2B9), (Vec3f *) &bombsAway_IntroSplashPos1);
        }
        if (bombsAway_IntroTime == 27) {
            bombsAway_SplashAdd(bombsAway_IntroSplashPos2.x, bombsAway_IntroSplashPos2.y, bombsAway_IntroSplashPos2.z, 1.0f);
            bombsAway_SoundPan(PlaySound(0x2B9), (Vec3f *) &bombsAway_IntroSplashPos2);
        }
        bombsAway_IntroTime++;
        if (D_801007B0_BombsAway.unk_08 > 0.0f) {
            D_801007B0_BombsAway.unk_08 -= 8.0;
        }
        bombsAway_BackY = ((((CZoom - 1000.0) / 378.0) * 9.0) / 1.5) + 58.0;
        if (CZoom < 1378.0) {
            CZoom += 12.5;
        } else if (CZoom > 1378.0) {
            bombsAway_IntroStep++;
        }
    } else if (bombsAway_IntroStep == 2) {
        if (D_801007B0_BombsAway.unk_08 > 0.0f) {
            D_801007B0_BombsAway.unk_08 -= 15.0;
        } else if (D_801007B0_BombsAway.unk_08 <= 0.0f) {
            bombsAway_IntroStep++;
        }
        bombsAway_BackY = 0x40;
    }
    SprPosSet(bombsAway_BackSprite, 0, 0xA0, bombsAway_BackY);
}

// Makes the models of the splashes.
void bombsAway_SplashInit(void) {
    SplashGfx *gfx;
    Splash *splash;
    s32 i;
    u8 *data;
    s32 byte;
    s32 ofs;
    s32 high;
    s8 *texture;

    bombsAway_SplashData = DataRead(0x35000E);
    data = (u8 *) bombsAway_SplashData;
    byte = data[0xA];
    high = byte << 8;
    byte = data[0xB];
    ofs = byte | high;
    texture = (s8 *) (ofs + (s32) data);
    splash = bombsAway_Splashes;
    i = 0;
    do {
        splash->timer = 0.0f;
        splash->texture = 0;
        splash->timer = 0.0f;
        splash->speed = 0.0f;
        splash->kind = 0;
        splash->scaleX = splash->scaleY = splash->scaleZ = 1.0f;
        splash->x = splash->y = splash->z = 0.0f;
        splash->texture = (s32) texture;
        gfx = HuMemAllocTag(Hu3DBufNum * 0xA0, 0x7918);
        splash->gfx = gfx;
        gfx->word0 = -0x21000000;
        gfx->word1 = 0;
        splash->model = Hu3DDisplayListModelCreate(0xB1, (s32) splash->gfx, 4);
        i++;
        splash++;
    } while ((u32) (i & 0xFFFF) < 6);
}

// Draws the splashes with the next picture.
void bombsAway_SplashMain(void) {
    Splash *splash;
    Gfx *gfx;
    u16 i;
    s16 no;

    if (++bombsAway_SplashBufNo >= Hu3DBufNum) {
        bombsAway_SplashBufNo = 0;
    }
    for (splash = bombsAway_Splashes, i = 0; i < 6; i++, splash++) {
        gfx = &((Gfx *) splash->gfx)[bombsAway_SplashBufNo * 20];
        *HmfModelData[splash->model].hmf->dispList = gfx;
        if (splash->timer <= 0.0f) {
            gSPEndDisplayList(gfx++);
        } else {
            if (splash->speed > 0.0f) {
                splash->timer -= splash->speed;
            } else if (splash->speed < 0.0f) {
                splash->timer += splash->speed;
            }
            no = (u32) (16.0f - splash->timer);
            if (no < 0) {
                no = 0;
            } else if (no >= 16) {
                no = 15;
            }
            Hu3DModelPosSet(splash->model, splash->x, splash->y, splash->z);
            Hu3DModelScaleSet(splash->model, splash->scaleX, splash->scaleY, splash->scaleZ);
            gDPPipeSync(gfx++);
            gDPSetCycleType(gfx++, G_CYC_1CYCLE);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
            gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
            switch (splash->kind) {
            case 1:
                gDPSetPrimColor(gfx++, 0, 0, 0xC8, 0xFF, 0xFF, 0xFF);
                break;
            case 2:
                gDPSetPrimColor(gfx++, 0, 0, 0x7D, 0xFF, 0xFF, 0xFF);
                break;
            case 0:
            default:
                gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
                break;
            }
            gDPLoadTextureBlock_4b(gfx++, no * 0x800 + splash->texture, G_IM_FMT_I, 64, 64, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPVertex(gfx++, bombsAway_SplashVtx, 4, 0);
            gSP1Triangle(gfx++, 0, 1, 2, 0);
            gSP1Triangle(gfx++, 3, 2, 1, 0);
            gDPPipeSync(gfx++);
            gSPEndDisplayList(gfx++);
            if (no == 15) {
                Hu3DModelPosSet(splash->model, 0.0f, 0.0f, -30000.0f);
                Hu3DModelScaleSet(splash->model, 0.0f, 0.0f, -30000.0f);
            }
            if (splash->speed > 0.0f) {
                if (splash->timer == 14.0f) {
                    bombsAway_SplashStart(splash->x, splash->y, splash->z - 25.0, splash->scaleX * 1.25, 16.0f, -splash->speed, 1);
                }
                if (splash->timer == 12.0f) {
                    bombsAway_SplashStart(splash->x, splash->y, splash->z - 50.0, splash->scaleX * 1.5, 16.0f, -splash->speed, 2);
                }
            }
        }
    }
}

// Starts a splash.
void bombsAway_SplashStart(f32 x, f32 y, f32 z, f32 scale, f32 time, f32 speed, s16 kind) {
    Splash *splash;
    s32 i;

    splash = bombsAway_Splashes;
    i = 0;
    do {
        i++;
        if (splash->timer <= 0.0f) {
            splash->timer = time;
            splash->speed = speed;
            splash->kind = kind;
            splash->x = x;
            splash->y = y;
            splash->z = z;
            splash->scaleX = scale;
            splash->scaleY = scale;
            splash->scaleZ = 1.0f;
            Hu3DModelPosSet(splash->model, splash->x, splash->y, splash->z);
            Hu3DModelScaleSet(splash->model, splash->scaleX, splash->scaleY, splash->scaleZ);
            return;
        }
        splash++;
    } while (!((u32) (i & 0xFFFF) >= 6));
}

// Hides the splashes and frees their data.
void bombsAway_SplashExit(void) {
    Splash *splash;
    s32 i;

    splash = bombsAway_Splashes;
    i = 0;
    do {
        Hu3DModelAttrChange(splash->model, 4, 4);
        i++;
        HuMemFree(splash->gfx);
        *HmfModelData[splash->model].hmf->dispList = NULL;
        splash++;
    } while ((u32) (i & 0xFFFF) < 6);
    DataClose(bombsAway_SplashData);
}

// Makes a splash that is as large as its distance needs.
void bombsAway_SplashAdd(f32 x, f32 y, f32 z, f32 size) {
    f32 scale;

    scale = (f32) ((z + 2250.0) / 1500.0) * size;
    bombsAway_SplashStart(x, y, z, scale, 16.0f, 1.0f, 0);
}

// Asks for the clouds.
void bombsAway_CloudInit(void) {
    bombsAway_IsCloudNew = 1;
}

// The two clouds that drift over the screen.
void bombsAway_CloudMain(void) {
    if (bombsAway_IsCloudNew == 1) {
        if (bombsAway_IntroStep < 1) {
            return;
        }
        bombsAway_Cloud1Sprite = bombsAway_EffectSpriteAdd(3, 0.0f, 1200.0f, 0.0f, 0.5f, -1, 0.5f);
        bombsAway_Cloud2Sprite = bombsAway_EffectSpriteAdd(3, -500.0f, 1000.0f, 0.0f, 0.5f, -1, 0.5f);
        bombsAway_Cloud1Angle = 90;
        bombsAway_Cloud2Angle = 270;
        bombsAway_Cloud1ScaleAngle = bombsAway_Random(360);
        bombsAway_Cloud2ScaleAngle = bombsAway_Random(360);
        if (bombsAway_Cloud2Angle >= 180) {
            bombsAway_Cloud2Dir = 1;
        } else {
            bombsAway_Cloud2Dir = -1;
        }
        if (bombsAway_Cloud1Angle >= 180) {
            bombsAway_Cloud1Dir = 1;
        } else {
            bombsAway_Cloud1Dir = -1;
        }
        bombsAway_CloudY = 0.0f;
        bombsAway_IsCloudNew = 0;
    }
    if (bombsAway_IntroStep == 1) {
        bombsAway_CloudY += 0.5;
    } else {
        bombsAway_Cloud1Angle += bombsAway_Random(5);
        if (bombsAway_Cloud1Angle > 360) {
            bombsAway_Cloud1Angle -= 360;
        }
        bombsAway_Cloud2Angle += bombsAway_Random(5);
        if (bombsAway_Cloud2Angle > 360) {
            bombsAway_Cloud2Angle -= 360;
        }
        bombsAway_Cloud1ScaleAngle += bombsAway_Random(2);
        if (bombsAway_Cloud1ScaleAngle > 360) {
            bombsAway_Cloud1ScaleAngle -= 360;
        }
        bombsAway_Cloud2ScaleAngle += bombsAway_Random(2);
        if (bombsAway_Cloud2ScaleAngle > 360) {
            bombsAway_Cloud2ScaleAngle -= 360;
        }
    }
    if (bombsAway_Cloud2Dir > 0 && bombsAway_Cloud2Angle < 180) {
        bombsAway_Cloud2Dir = -1;
        HuSprAnmModeSet(bombsAway_Cloud1Sprite, 0, HUSPR_ANM_STOP);
        SprBankSet(bombsAway_Cloud1Sprite, 0, 3);
    } else if (bombsAway_Cloud2Dir < 0 && bombsAway_Cloud2Angle > 180) {
        bombsAway_Cloud2Dir = 1;
        HuSprAnmModeSet(bombsAway_Cloud1Sprite, 0, HUSPR_ANM_PINGPONG);
    }
    if (bombsAway_Cloud1Dir > 0 && bombsAway_Cloud1Angle < 180) {
        bombsAway_Cloud1Dir = -1;
        HuSprAnmModeSet(bombsAway_Cloud2Sprite, 0, HUSPR_ANM_STOP);
        SprBankSet(bombsAway_Cloud2Sprite, 0, 3);
    } else if (bombsAway_Cloud1Dir < 0 && bombsAway_Cloud1Angle > 180) {
        bombsAway_Cloud1Dir = 1;
        HuSprAnmModeSet(bombsAway_Cloud2Sprite, 0, HUSPR_ANM_PINGPONG);
    }
    SprPosSet(bombsAway_Cloud1Sprite, 0, sindf(bombsAway_Cloud1Angle * 2) * 10.0f + 100.0f,
              0.0f - cosdf(bombsAway_Cloud2Angle) * 6.0f + bombsAway_CloudY);
    SprPosSet(bombsAway_Cloud2Sprite, 0, sindf(bombsAway_Cloud2Angle * 2) * 10.0f + 140.0f,
              10.0f - cosdf(bombsAway_Cloud1Angle) * 6.0f + bombsAway_CloudY);
    SprScaleSet(bombsAway_Cloud1Sprite, 0, sindf(bombsAway_Cloud1ScaleAngle) / 8.0f + 0.625, sindf(bombsAway_Cloud1ScaleAngle) / 8.0f + 0.625);
    SprScaleSet(bombsAway_Cloud2Sprite, 0, sindf(bombsAway_Cloud2ScaleAngle) / 8.0f + 0.625, sindf(bombsAway_Cloud2ScaleAngle) / 8.0f + 0.625);
}

// Makes the water surface.
void bombsAway_WaterInit(omObjData *obj) {
    obj->func_ptr = bombsAway_WaterMain;
    obj->model[0] = ModelRead(0x350001, 0x99);
    bombsAway_WaterModel = obj->model[0];
    Hu3DModelVtxBufferCopy(obj->model[0]);
    bombsAway_WaterGridInit(obj->model[0]);
}

// Moves the water surface.
void bombsAway_WaterMain(omObjData *obj) {
    bombsAway_WaterWave(obj->model[0], bombsAway_WaterWaveTime % 361U);
    Hu3DModelTexScrollSet(obj->model[0], bombsAway_WaterTexX, bombsAway_WaterTexY, 32, 32);
    if (omPauseChk() + omAllPauseF == 0) {
        bombsAway_WaterWaveTime++;
        bombsAway_WaterTexX += 0.3;
    }
}

// Hides the water surface and frees its data.
void bombsAway_WaterExit(void) {
    Hu3DModelAttrChange(bombsAway_WaterModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HuMemFree(bombsAway_WavePoints);
}

// Loads the pictures of the smoke and the clouds.
void bombsAway_EffectSpriteInit(void) {
    void *data;
    u16 i;

    for (i = 0; i < 32; i++) {
        bombsAway_EffectSprites[i].group = -1;
        bombsAway_EffectSprites[i].time = 0;
    }
    data = DataRead(0x35000F);
    bombsAway_EffectAnims[1] = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x350011);
    bombsAway_EffectAnims[3] = SprAnimRead(data);
    DataClose(data);
}

// Removes the sprites whose time is over.
void bombsAway_EffectSpriteMain(void) {
    u16 i;

    for (i = 0; i < 32; i++) {
        if (bombsAway_EffectSprites[i].type <= 32) {
            if (bombsAway_EffectSprites[i].time == 1) {
                SprKill(bombsAway_EffectSprites[i].group);
                bombsAway_EffectSprites[i].group = -1;
            }
            if (bombsAway_EffectSprites[i].time > 0) {
                bombsAway_EffectSprites[i].time -= 1;
            }
        }
    }
}

// Makes smoke or a cloud.
s16 bombsAway_EffectSpriteAdd(s16 type, f32 x, f32 y, f32 z, f32 scale, s16 time, f32 speed) {
    u16 i;

    if ((type & 0xFFFF) > 32U) {
        return 0;
    }
    if (speed <= 0.0f) {
        return 0;
    }
    for (i = 0; i < 32; i++) {
        if (bombsAway_EffectSprites[i].time == 0 && bombsAway_EffectSprites[i].group == -1) {
            bombsAway_EffectSprites[i].time = time;
            bombsAway_EffectSprites[i].type = type;
            bombsAway_EffectSprites[i].group = SprCreate(1, 0);
            SprAnimSet(bombsAway_EffectSprites[i].group, 0, bombsAway_EffectAnims[type], 0);
            HuSprAnmSpeedSet(bombsAway_EffectSprites[i].group, 0, speed);
            if (type != 3) {
                HuSprAnmModeSet(bombsAway_EffectSprites[i].group, 0, HUSPR_ANM_LOOP);
            } else {
                HuSprAnmModeSet(bombsAway_EffectSprites[i].group, 0, HUSPR_ANM_PINGPONG);
            }
            if (type != 3) {
                SprAttrSet(bombsAway_EffectSprites[i].group, 0, 0x100C);
            } else {
                SprAttrSet(bombsAway_EffectSprites[i].group, 0, 0x503C);
            }
            if ((u16)type < 2) {
                HuSprColorAlphaSet(bombsAway_EffectSprites[i].group, 0, 255, 255, 255, 255);
            }
            SprPos3DSet(bombsAway_EffectSprites[i].group, 0, 0, x, y, z);
            switch (type) {
                case 0:
                    bombsAway_EffectSprites[i].scale = scale * 0.6;
                    break;
                case 1:
                    bombsAway_EffectSprites[i].scale = scale * 0.5;
                    break;
                case 2:
                    bombsAway_EffectSprites[i].scale = scale * 0.08;
                    break;
                case 3:
                    bombsAway_EffectSprites[i].scale = scale;
                    break;
            }
            SprScaleSet(bombsAway_EffectSprites[i].group, 0, bombsAway_EffectSprites[i].scale, bombsAway_EffectSprites[i].scale);
            break;
        }
    }
    return bombsAway_EffectSprites[i].group;
}

// Random number below n.
u16 bombsAway_Random(u32 n) {
    bombsAway_RandomSeed = (bombsAway_RandomSeed * 0x19971204 + 0x19760831) >> 16;
    return (n != 0) ? bombsAway_RandomSeed % n : bombsAway_RandomSeed;
}

// Loads the ship and finds its four guns.
void bombsAway_ShipInit(omObjData *obj) {
    char gunNames[4][8] = { "taihou1", "taihou2", "taihou3", "taihou4" };
    Gun *gun;
    s16 model;
    s16 model2;
    u16 i;

    obj->func_ptr = bombsAway_ShipMain;
    obj->model[0] = model = LoadFormFile(0x350002, 0x99);
    model2 = ModelRead(0x350004, 0x99);
    obj->model[1] = model2;
    obj->trans.x = obj->trans.z = 0.0f;
    obj->trans.y = -30.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelScaleSet(model2, obj->scale.x, obj->scale.y, obj->scale.z);
    bombsAway_Ship.x = 150.0f;
    bombsAway_Ship.y = -50.0f;
    bombsAway_Ship.z = -2250.0f;
    bombsAway_Ship.speed = -3.5f;
    bombsAway_Ship.rotX = 0.0f;
    bombsAway_Ship.rotY = 50.0f;
    bombsAway_Ship.rotZ = 0.0f;
    gun = bombsAway_Guns;
    for (i = 0; i < 4; i++, gun++) {
        gun->node = bombsAway_NodeFindName(model, gunNames[i]);
        gun->rotX = (s32) &gun->node->rotX;
        gun->scale = (Vec3f *) &gun->node->scaleX;
        gun->step = 3;
        *(s32 *) gun->rotX = 0;
        gun->scale->x = gun->scale->y = gun->scale->z = 1.0f;
    }
    bombsAway_IntroStep = 0;
    bombsAway_IntroTime = 0;
}

// Moves the ship and its guns.
void bombsAway_ShipMain(omObjData *obj) {
    Gun *gun;
    GunNode *node;
    f32 (*mtx)[4];
    u16 no;
    u16 i;

    no = obj->model[1];
    bombsAway_IntroMain(obj);
    if ((bombsAway_ShipBobAngle += 2) >= 360) {
        bombsAway_ShipBobAngle -= 360;
    }
    if ((bombsAway_ShipSwayAngle += 4) >= 360) {
        bombsAway_ShipSwayAngle -= 360;
    }
    bombsAway_Ship.y = sindf(bombsAway_ShipBobAngle) * 10.0;
    bombsAway_Ship.rotZ = sindf(bombsAway_ShipBobAngle) * 3.0f;
    if ((bombsAway_IntroStep != 0) & (bombsAway_IntroStep < 4)) {
        if (bombsAway_Ship.x > 300.0) {
            if (bombsAway_Ship.x < 450.0) {
                bombsAway_Ship.speed += 0.05;
            }
            if (bombsAway_Ship.speed < 0.0f) {
                bombsAway_Ship.x += bombsAway_Ship.speed;
            }
        }
    }
    omSetRot(obj, bombsAway_Ship.rotX, bombsAway_Ship.rotY, bombsAway_Ship.rotZ);
    omSetTra(obj, bombsAway_Ship.x, bombsAway_Ship.y - 75.0, bombsAway_Ship.z);
    Hu3DModelRotSet(no, bombsAway_Ship.rotX, bombsAway_Ship.rotY, bombsAway_Ship.rotZ);
    Hu3DModelPosSet(no, bombsAway_Ship.x, bombsAway_Ship.y - 75.0, bombsAway_Ship.z);
    for (i = 0; i < 4; i++) {
        gun = &bombsAway_Guns[i];
        if (gun->rotX != 0) {
            switch (gun->step) {
            case 0:
                *(f32 *) gun->rotX -= 2.0f;
                if (*(f32 *) gun->rotX <= -30.0f) {
                    *(f32 *) gun->rotX = -30.0f;
                    if (gun->type == 0) {
                        if (gun->timer == 0) {
                            bombsAway_ShellStart(i, gun->targetX, gun->targetZ, gun->speed, 0);
                        }
                        gun->scale->z -= 0.1;
                        if (gun->timer++ >= 3) {
                            gun->timer = 0;
                            gun->step = 1;
                        }
                    } else {
                        gun->step = 1;
                    }
                }
                break;
            case 1:
                if (gun->type == 0) {
                    if (gun->scale->z < 1.0f) {
                        gun->scale->z += 0.1;
                    } else {
                        gun->step = 2;
                        gun->timer = 0;
                    }
                } else {
                    bombsAway_ShellStart(i, gun->targetX, gun->targetZ, gun->speed, gun->type);
                    *(f32 *) gun->rotX = -45.0f;
                    gun->step = 2;
                }
                break;
            case 2:
                if ((*(f32 *) gun->rotX += 2.0f) >= 0.0f) {
                    *(f32 *) gun->rotX = 0.0f;
                    gun->step = 3;
                }
                break;
            default:
                gun->timer = 0;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        node = bombsAway_Guns[i].node;
        mtx = (f32 (*)[4]) &node[1];
        HuMtxIdentF(mtx);
        HuMtxTransF(mtx, node->x, node->y, node->z);
        MtxRotate(mtx, node->rotX, node->rotY, node->rotZ);
        MtxScale(mtx, node->scaleX, node->scaleY, node->scaleZ);
    }
}

// Tells the next free gun to fire a shell. Returns 1 when one was free.
s32 bombsAway_ShipFire(f32 x, f32 z, f32 speed, u16 type) {
    Gun *gun;
    u16 i;
    u16 no;

    for (i = 0; i < 4; i++) {
        no = bombsAway_GunNo + 1;
        bombsAway_GunNo = no;
        if (no >= 4) {
            bombsAway_GunNo = 0;
        }
        gun = &bombsAway_Guns[bombsAway_GunNo];
        if (gun->step >= 2) {
            if (gun->timer == 0) {
                break;
            }
        }
    }
    if (i < 4) {
        if (type < 3) {
            gun->step = 0;
            gun->timer = 0;
            gun->type = type;
            gun->speed = speed;
            gun->targetX = x;
            gun->targetZ = z;
            return 1;
        }
    }
    return 0;
}

// Fires a shell from a gun of the ship.
void bombsAway_ShellStart(u16 gunNo, f32 x, f32 z, f32 speed, u16 type) {
    Shell *shell;
    f32 dx;
    f32 dz;
    u16 i;

    shell = bombsAway_Shells;
    for (i = 0; i < 6; i++, shell++) {
        if (shell->isActive == 0) {
            break;
        }
    }
    if (i < 6) {
        bombsAway_ShellReset(i, gunNo);
        shell->targetX = x;
        shell->targetZ = z;
        shell->speed = speed;
        shell->type = type;
        shell->x += bombsAway_Ship.x;
        shell->z += bombsAway_Ship.z;
        dx = shell->x - shell->targetX;
        dz = shell->z - shell->targetZ;
        if (dx != 0.0) {
            shell->moveX = -(dx / 20.0f) * shell->speed;
        } else {
            shell->moveX = 0.0f;
        }
        shell->moveY = 100.0f;
        if (dz != 0.0) {
            shell->moveZ = -(dz / 20.0f) * shell->speed;
        } else {
            shell->moveZ = 0.0f;
        }
        shell->isActive = 1;
        Hu3DModelAttrChange(bombsAway_ShellModels[i], 4, 0);
        Hu3DModelAttrChange(bombsAway_ShellShadowModels[i], 4, 0);
        PlaySound(0x2B8);
        if (shell->type == 1) {
            bombsAway_EffectSpriteAdd(1, shell->x - 100.0, (shell->y + bombsAway_Ship.y) + 100.0, bombsAway_Ship.z, 1.0f, 0x10, 1.0f);
        } else {
            bombsAway_EffectSpriteAdd(1, shell->x, (shell->y + bombsAway_Ship.y) + 200.0, bombsAway_Ship.z, 2.0f, 0x10, 1.0f);
        }
    }
}

// Puts a shell back into a gun.
void bombsAway_ShellReset(u16 no, u16 gunNo) {
    Shell *shell;
    f32 zero;

    shell = &bombsAway_Shells[no];
    shell->isActive = 0;
    shell->scale = 1.0f;
    shell->x = gunNo * 70.0;
    shell->y = 0.0f;
    shell->z = 0.0f;
    zero = shell->z;
    shell->moveZ = zero;
    shell->moveY = zero;
    shell->moveX = zero;
}

// Loads the shells.
void bombsAway_ShellInit(void) {
    s32 no;
    u16 i;

    for (i = 0; i < 6; i++) {
        if (i == 0) {
            *bombsAway_ShellModels = ModelRead(0x350005, 0x99);
            *bombsAway_ShellShadowModels = ModelRead(0x350007, 0x99);
        } else {
            no = i;
            bombsAway_ShellModels[no] = Hu3DModelLink(*bombsAway_ShellModels);
            bombsAway_ShellShadowModels[no] = Hu3DModelLink(*bombsAway_ShellShadowModels);
        }
        Hu3DModelAttrChange(bombsAway_ShellModels[i], 4, 4);
        Hu3DModelAttrChange(bombsAway_ShellShadowModels[i], 4, 4);
        bombsAway_ShellReset(i, 0);
    }
    bombsAway_GunNo = 0xFF;
}

// Moves the shells and lets them hit the island or the water.
void bombsAway_ShellMain(void) {
    Shell *shell;
    f32 scale;
    f32 size;
    s32 hit;
    u16 i;

    for (i = 0; i < 6; i++) {
        shell = &bombsAway_Shells[i];
        if (shell->isActive != 0) {
            if (shell->x > 2500.0) {
                bombsAway_ShellReset(i, 0);
                Hu3DModelAttrChange(bombsAway_ShellModels[i], 4, 4);
                Hu3DModelAttrChange(bombsAway_ShellShadowModels[i], 4, 4);
                continue;
            }
            if ((shell->type == 0) && (shell->moveY <= 0.0f)) {
                bombsAway_ShellReset(i, 0);
                Hu3DModelAttrChange(bombsAway_ShellModels[i], 4, 4);
                Hu3DModelAttrChange(bombsAway_ShellShadowModels[i], 4, 4);
                continue;
            }
            hit = bombsAway_ShellMoveHit((Vec3f *) &shell->x, (Vec3f *) &shell->moveX, (Vec3f *) &shell->x);
            if (hit != 0) {
                scale = (shell->z + 2250.0) / 150.0;
                if (hit > 0) {
                    PlaySound(0x2BA);
                    if (scale < 0.0f) {
                        scale = 0.0f;
                    }
                    bombsAway_IslandHit(shell->x, shell->z, 1.0f);
                    MgHitEffStart(2, shell->x, shell->y, shell->z);
                    bombsAway_BlastAdd(8, shell->x, shell->y, shell->z, 90.0f);
                } else {
                    bombsAway_SoundPan(PlaySound(0x2B9), (Vec3f *) &shell->x);
                    bombsAway_IslandHit(shell->x, shell->z, -1.0f);
                    bombsAway_SplashAdd(shell->x, 0.0f, shell->z, 1.0f);
                }
                bombsAway_ShellReset(i, 0);
                Hu3DModelAttrChange(bombsAway_ShellModels[i], 4, 4);
                Hu3DModelAttrChange(bombsAway_ShellShadowModels[i], 4, 4);
            } else {
                shell->x += shell->moveX;
                shell->y += shell->moveY;
                shell->z += shell->moveZ;
                bombsAway_BlastAdd(1, shell->x, shell->y, shell->z, 50.0f);
                if (shell->z <= -750.0) {
                    shell->scale = -(750.0 / shell->z);
                }
                shell->moveZ -= shell->speed * 0.1 * shell->speed;
                shell->moveY -= shell->speed * 10.0;
            }
        }
        size = shell->scale * 1.1 * 0.2 * 5.0;
        Hu3DModelScaleSet(bombsAway_ShellModels[i], size, size, size);
        Hu3DModelScaleSet(bombsAway_ShellShadowModels[i], size, size, size);
        Hu3DModelPosSet(bombsAway_ShellModels[i], shell->x, shell->y, shell->z);
        Hu3DModelPosSet(bombsAway_ShellShadowModels[i], shell->x, 100.0f, shell->z);
    }
}

// Finds the column and row of every vertex of the water surface.
void bombsAway_WaterGridInit(s16 model) {
    s16 xs[32];
    s16 zs[32];
    HmfData *hmf = HmfModelData[model].hmf;
    Vtx *vtx = hmf->vtx;
    s16 rows = 0;
    s16 columns = 0;
    s16 count = hmf->vtxNum;
    s16 i;
    s16 j;

    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < columns; j++) {
            if (xs[j] == vtx->v.ob[0]) {
                break;
            }
        }
        if (j >= columns) {
            xs[columns] = vtx->v.ob[0];
            columns++;
        }
        for (j = 0; j < rows; j++) {
            if (zs[j] == vtx->v.ob[2]) {
                break;
            }
        }
        if (j >= rows) {
            zs[rows] = vtx->v.ob[2];
            rows++;
        }
    }
    bombsAway_Sort(xs, columns);
    bombsAway_Sort(zs, rows);
    bombsAway_WavePoints = HuMemAllocTag(count * sizeof(WavePoint), OM_OBJ_TAG);
    for (i = 0; i < count; i++) {
        bombsAway_WavePoints[i].isMoving = TRUE;
    }
    vtx = hmf->vtx;
    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < columns; j++) {
            if (xs[j] == vtx->v.ob[0]) {
                break;
            }
        }
        if (j >= columns) {
            j = columns - 1;
        }
        bombsAway_WavePoints[i].column = j;
        if (j == 0 || j == columns - 1) {
            bombsAway_WavePoints[i].isMoving = FALSE;
        }
    }
    vtx = hmf->vtx;
    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < rows; j++) {
            if (zs[j] == vtx->v.ob[2]) {
                break;
            }
        }
        if (j >= rows) {
            j = rows - 1;
        }
        bombsAway_WavePoints[i].row = j;
        if (j == 0 || j == rows - 1) {
            bombsAway_WavePoints[i].isMoving = FALSE;
        }
    }
    bombsAway_WaveGridSize.width = abs(xs[0] - xs[1]);
    bombsAway_WaveGridSize.depth = abs(zs[0] - zs[1]);
}

// Lets the water surface wave.
void bombsAway_WaterWave(s16 model, s32 angle) {
        // Never used, but the size of the stack frame in the ROM asks for it.
    s32 unused[4];
    u16 isStart = 0;
    HmfData *hmf = HmfModelData[model].hmf;
    WavePoint *point = bombsAway_WavePoints;
    Vtx *src = hmf->vtx;
    Vtx *dst = hmf->vtxBuf[Hu3DBufNo];
    u16 count = hmf->vtxNum;
    f32 slide = sindf(angle);
    f32 lift = sindf(angle * 2);
    // Unused in the game: never read, but the ROM makes this call.
    f32 rest = sindf(angle);
    f32 width = bombsAway_WaveGridSize.width / 6 * HmfModelData[model].scaleX;
    f32 height = bombsAway_WaveGridSize.width / 10 * HmfModelData[model].scaleY;
    u16 i;

    if (angle == 0) {
        isStart++;
    }
    for (i = 0; i < count; i++) {
        if (point->isMoving) {
            if (point->row & 1) {
                dst->v.ob[0] = src->v.ob[0] + slide * width;
            } else {
                dst->v.ob[0] = src->v.ob[0] - slide * width;
            }
            if (isStart & 1) {
                if ((point->column & 1) && (point->row & 1)) {
                    dst->v.ob[1] = src->v.ob[1] + lift * height;
                } else if ((point->column + point->row) & 1) {
                    dst->v.ob[1] = src->v.ob[1] - lift * height;
                } else {
                    dst->v.ob[1] = src->v.ob[1];
                }
            } else {
                if (!(point->column & 1) && !(point->row & 1)) {
                    dst->v.ob[1] = src->v.ob[1] + lift * height;
                } else if ((point->column & 1) && (point->row & 1)) {
                    dst->v.ob[1] = src->v.ob[1] - lift * height;
                } else {
                    dst->v.ob[1] = src->v.ob[1];
                }
            }
        } else {
            dst->v.ob[0] = src->v.ob[0];
            dst->v.ob[1] = src->v.ob[1];
            dst->v.ob[2] = src->v.ob[2];
        }
        src++;
        dst++;
        point++;
    }
}

// Sorts numbers from small to large.
void bombsAway_Sort(s16 *list, u16 num) {
    u16 i;
    u16 j;
    s16 temp;

    for (i = 0; i < num - 1; i++) {
        for (j = i + 1; j < num; j++) {
            if (list[i] > list[j]) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}
