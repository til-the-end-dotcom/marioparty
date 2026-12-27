// Treasure Divers: the things that hurt the divers, the schools of fish in the background and the moving water.
#include "common.h"
#include "TreasureDivers.h"

// Unused in the game: sends one of the small things away.
void treasureDivers_FloaterStop(s32 no) {
    treasureDivers_HazardRot[no].isActive = 0;
}

// Puts one of the small things to its place at the start.
void treasureDivers_FloaterStart(s32 no) {
    treasureDivers_HazardPos[no].isActive = 1;
    if (no == 0) {
        treasureDivers_HazardPos[no].pos.x = -300.0f;
        treasureDivers_HazardPos[no].pos.y = 600.0f;
        treasureDivers_HazardPos[no].pos.z = -200.0f;
        treasureDivers_HazardPos[no].speed = 10.0f;
    } else if (no == 1) {
        treasureDivers_HazardPos[no].pos.x = 300.0f;
        treasureDivers_HazardPos[no].pos.y = 800.0f;
        treasureDivers_HazardPos[no].pos.z = -200.0f;
        treasureDivers_HazardPos[no].speed = -10.0f;
    }
    treasureDivers_HazardPos[no].rot[0] = 0;
    treasureDivers_HazardPos[no].rot[1] = 0;
    treasureDivers_HazardPos[no].rot[2] = 0;
}

// Starts both small things and sets their size.
void treasureDivers_FloaterInit(omObjData *obj) {
    treasureDivers_FloaterStart(0);
    treasureDivers_FloaterStart(1);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->model[2] = Hu3DModelLink(obj->model[0]);
    treasureDivers_Hazards[0].type = 0;
    treasureDivers_Hazards[0].width = 6;
    treasureDivers_Hazards[0].height = 6;
    treasureDivers_Hazards[1].type = 0;
    treasureDivers_Hazards[1].width = 6;
    treasureDivers_Hazards[1].height = 6;
}

// Moves both small things from side to side.
void treasureDivers_FloaterMain(omObjData *obj) {
    Vec vec;
    Vec2f screenPos;
    s32 pad[2];

    treasureDivers_Hazards[0].oldScreenX = treasureDivers_Hazards[0].screenX;
    treasureDivers_Hazards[0].oldScreenY = treasureDivers_Hazards[0].screenY;
    treasureDivers_Hazards[1].oldScreenX = treasureDivers_Hazards[1].screenX;
    treasureDivers_Hazards[1].oldScreenY = treasureDivers_Hazards[1].screenY;
    Hu3DModelVtxBlend(obj->model[0], obj->model[1], sindf(treasureDivers_FloaterAngle));
    if (((omPauseChk()) + omAllPauseF) == 0) {
        treasureDivers_FloaterAngle += 6;
        if (treasureDivers_FloaterAngle >= 0x169) {
            treasureDivers_FloaterAngle = 0;
        }
        if (treasureDivers_Hazards[0].isActive == 1) {
            if (treasureDivers_Hazards[0].pos.x > 1100.0f) {
                treasureDivers_Hazards[0].speed -= 1.0f;
            } else if (treasureDivers_Hazards[0].pos.x < -200.0f) {
                treasureDivers_Hazards[0].speed += 1.0f;
            }
        } else if (treasureDivers_Hazards[0].pos.x > 2200.0f) {
            treasureDivers_Hazards[0].speed = 0.0f;
        } else if (treasureDivers_Hazards[0].pos.x < -400.0f) {
            treasureDivers_Hazards[0].speed = 0.0f;
        }
        if (treasureDivers_Hazards[1].isActive == 1) {
            if (treasureDivers_Hazards[1].pos.x > 200.0f) {
                treasureDivers_Hazards[1].speed -= 1.0f;
            } else if (treasureDivers_Hazards[1].pos.x < -1100.0f) {
                treasureDivers_Hazards[1].speed += 1.0f;
            }
        } else if (treasureDivers_Hazards[1].pos.x > 2200.0f) {
            treasureDivers_Hazards[1].speed = 0.0f;
        } else if (treasureDivers_Hazards[1].pos.x < -400.0f) {
            treasureDivers_Hazards[1].speed = 0.0f;
        }
        if (treasureDivers_Hazards[0].speed > 10.0f) {
            treasureDivers_Hazards[0].speed = 10.0f;
        } else if (treasureDivers_Hazards[0].speed < -10.0f) {
            treasureDivers_Hazards[0].speed = -10.0f;
        }
        if (treasureDivers_Hazards[1].speed > 10.0f) {
            treasureDivers_Hazards[1].speed = 10.0f;
        } else if (treasureDivers_Hazards[1].speed < -10.0f) {
            treasureDivers_Hazards[1].speed = -10.0f;
        }
        treasureDivers_Hazards[0].pos.x += treasureDivers_Hazards[0].speed;
        treasureDivers_Hazards[1].pos.x += treasureDivers_Hazards[1].speed;
        treasureDivers_Hazards[0].pos.y += (s32) (sindf(treasureDivers_FloaterAngle) * 6.0f);
        treasureDivers_Hazards[1].pos.y += (s32) (sindf(treasureDivers_FloaterAngle) * 6.0f);
        obj->trans.x = treasureDivers_Hazards[0].pos.x;
        obj->trans.y = treasureDivers_Hazards[0].pos.y;
        obj->trans.z = treasureDivers_Hazards[0].pos.z;
        Hu3DModelPosSet(obj->model[2], treasureDivers_Hazards[1].pos.x, treasureDivers_Hazards[1].pos.y, treasureDivers_Hazards[1].pos.z);
        obj->scale.x = 1.6f;
        obj->scale.y = 1.6f;
        obj->scale.z = 1.6f;
        Hu3DModelScaleSet(obj->model[2], 1.6f, 1.6f, 1.6f);
        vec.x = treasureDivers_Hazards[0].pos.x;
        vec.y = treasureDivers_Hazards[0].pos.y;
        vec.z = treasureDivers_Hazards[0].pos.z;
        treasureDivers_ScreenPosGet(&vec, &screenPos);
        treasureDivers_Hazards[0].screenX = screenPos.x;
        treasureDivers_Hazards[0].screenY = screenPos.y;
        vec.x = treasureDivers_Hazards[1].pos.x;
        vec.y = treasureDivers_Hazards[1].pos.y;
        vec.z = treasureDivers_Hazards[1].pos.z;
        treasureDivers_ScreenPosGet(&vec, &screenPos);
        treasureDivers_Hazards[1].screenX = screenPos.x;
        treasureDivers_Hazards[1].screenY = screenPos.y;
    }
}

// Unused in the game: sends the big fish away.
void treasureDivers_BigFishStop(void) {
    treasureDivers_BigFishIsActive = 0;
}

// Puts the big fish to its place at the start. The addresses are counted from its isActive.
void treasureDivers_BigFishStart(void) {
    *(s32 *) ((s8 *) &treasureDivers_BigFishIsActive + (-0x0)) = 1;
    *(s32 *) ((s8 *) &treasureDivers_BigFishIsActive + (-0x34)) = 0;
    *(f32 *) ((s8 *) &treasureDivers_BigFishIsActive + (-0x30)) = 1000.0f;
    *(f32 *) ((s8 *) &treasureDivers_BigFishIsActive + (-0x2C)) = -500.0f;
    *(s32 *) ((s8 *) &treasureDivers_BigFishIsActive + (-0x28)) = 0;
    *(s32 *) ((s8 *) &treasureDivers_BigFishIsActive + (-0x24)) = 0;
    *(s32 *) ((s8 *) &treasureDivers_BigFishIsActive + (-0x20)) = 0;
    *(f32 *) ((s8 *) &treasureDivers_BigFishIsActive + (-0x4)) = 30.0f;
}

// Starts the big fish and sets its size.
void treasureDivers_BigFishInit(omObjData *obj) {
    treasureDivers_BigFishStart();
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    treasureDivers_BigFish.type = 1;
    treasureDivers_BigFish.width = 0x1E;
    treasureDivers_BigFish.height = 4;
}

// Moves the big fish from side to side, turning around at the ends.
void treasureDivers_BigFishMain(omObjData *obj) {
    Vec vec;
    Vec2f screenPos;
    s32 pad2[2];
    s32 bendAngle;

    treasureDivers_BigFish.oldScreenX = treasureDivers_BigFish.screenX;
    treasureDivers_BigFish.oldScreenY = treasureDivers_BigFish.screenY;
    Hu3DModelVtxBlend(*obj->model, obj->model[1], sindf(treasureDivers_BigFishAngle));
    if (((omPauseChk()) + omAllPauseF) == 0) {
        if (treasureDivers_BigFish.isActive == 1) {
            bendAngle = 0x5A;
            if (treasureDivers_BigFish.x > 800.0f) {
                treasureDivers_BigFish.speed -= 1.0f;
                treasureDivers_BigFish.rotY += 3.0f;
            } else if (treasureDivers_BigFish.x < -800.0f) {
                treasureDivers_BigFish.speed += 1.0f;
                treasureDivers_BigFish.rotY += 3.0f;
            } else {
                bendAngle = treasureDivers_BigFish.x / 2.0f;
                if (bendAngle < 0) {
                    bendAngle = -bendAngle;
                }
            }
            treasureDivers_BigFishAngle += treasureDivers_AngleStep(bendAngle, treasureDivers_BigFishAngle, 0xC);
        } else if (treasureDivers_BigFish.x > 1600.0f) {
            treasureDivers_BigFish.speed = treasureDivers_BigFish.rotY = 0.0f;
        } else if (treasureDivers_BigFish.x < -1600.0f) {
            treasureDivers_BigFish.speed = treasureDivers_BigFish.rotY = 0.0f;
        }
        treasureDivers_BigFish.x += treasureDivers_BigFish.speed;
        if (treasureDivers_BigFish.rotY >= 360.0f) {
            treasureDivers_BigFish.rotY -= 360.0f;
        } else if (treasureDivers_BigFish.rotY < 0.0f) {
            treasureDivers_BigFish.rotY += 360.0f;
        }
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->rot.x = treasureDivers_BigFish.rotX;
        obj->rot.y = treasureDivers_BigFish.rotY + 100.0f;
        obj->rot.z = treasureDivers_BigFish.rotZ;
        obj->trans.x = treasureDivers_BigFish.x;
        obj->trans.y = treasureDivers_BigFish.y;
        obj->trans.z = treasureDivers_BigFish.z;
        vec.x = treasureDivers_BigFish.x;
        vec.y = treasureDivers_BigFish.y;
        vec.z = treasureDivers_BigFish.z;
        treasureDivers_ScreenPosGet(&vec, &screenPos);
        treasureDivers_BigFish.screenX = screenPos.x;
        treasureDivers_BigFish.screenY = screenPos.y;
    }
}

// Returns the step that turns an angle toward another one, 0 if it is near.
s32 treasureDivers_AngleStep(s32 target, s32 angle, s32 step) {
    s32 sign;
    s32 diff;

    diff = target - angle;
    if (diff < 0) {
        diff = -diff;
    }
    sign = 1;
    if ((u32) diff < (u32) step) {
        return 0;
    }
    if ((((target - angle) + 0x168) % 360) < 0xB5) {
        sign = -sign;
    }
    return step * sign;
}

// Returns a random number below n; with 0, any number.
u16 treasureDivers_Random(u32 n) {
    treasureDivers_RandomSeed = (treasureDivers_RandomSeed * 0x19971204 + 0x19760831) >> 16;
    return (n != 0) ? treasureDivers_RandomSeed % n : treasureDivers_RandomSeed;
}

// Unused in the game: gets two models of an object ready to be mixed.
void treasureDivers_BlendInit(omObjData *obj) {
    Hu3DModelVtxBufferCopy(obj->model[6]);
    Hu3DModelVtxBufferCopy(obj->model[7]);
}

// Unused in the game: mixes the shapes of two models.
void treasureDivers_BlendMain(BlendObj *obj) {
    treasureDivers_BlendAngle += 6;
    if (treasureDivers_BlendAngle >= 0x169) {
        treasureDivers_BlendAngle = 0;
    }
    Hu3DModelVtxBlend(obj->models->model1, obj->models->model2, sindf(treasureDivers_BlendAngle));
    Hu3DModelVtxBlend(obj->models->model2, obj->models->model1, sindf(treasureDivers_BlendAngle));
}

// Starts a school of fish at one side of the picture.
void treasureDivers_SchoolStart(omObjData *obj, s16 no) {
    FishData *school;
    s32 i;

    if (no & 1) {
        treasureDivers_SchoolPos[no].x = 1690.0f;
        treasureDivers_SchoolPos[no].speed = -(treasureDivers_Random(10) + 15.0f);
    } else {
        treasureDivers_SchoolPos[no].x = -1690.0f;
        treasureDivers_SchoolPos[no].speed = treasureDivers_Random(10) + 15.0f;
    }
    treasureDivers_SchoolScale[no] = 2.0 * ((treasureDivers_Random(5) + 3) / 10.0f);
    treasureDivers_SchoolPos[no].y = 500 - no * 300;
    treasureDivers_SchoolPos[no].z = -800.0f - treasureDivers_SchoolScale[no] * 250.0f;
    school = &treasureDivers_Schools[no];
    school->rotY = school->rotZ = 0.0f;
    treasureDivers_SchoolPos[no].rotX = 0.0f;
    if (treasureDivers_SchoolPos[no].speed < 0.0f) {
        treasureDivers_SchoolPos[no].rotY = 0.0f;
    } else {
        treasureDivers_SchoolPos[no].rotY = 180.0f;
    }
    for (i = 0; i < 10; i++) {
        treasureDivers_SchoolTrail[no][i].x = treasureDivers_SchoolPos[no].x;
        treasureDivers_SchoolTrail[no][i].y = treasureDivers_SchoolPos[no].y;
        treasureDivers_SchoolTrail[no][i].z = treasureDivers_SchoolPos[no].z;
        treasureDivers_SchoolTrail[no][i].rotX = treasureDivers_SchoolPos[no].rotX;
        treasureDivers_SchoolTrail[no][i].rotY = treasureDivers_SchoolPos[no].rotY;
        treasureDivers_SchoolTrail[no][i].rotZ = treasureDivers_SchoolPos[no].rotZ;
    }
    if (treasureDivers_Random(2) == 0) {
        Hu3DModelAttrChange(obj->model[no * 3 + 2], 4, 0);
    } else {
        Hu3DModelAttrChange(obj->model[no * 3 + 2], 4, 4);
    }
}

// Makes the models of the two schools.
void treasureDivers_SchoolInit(omObjData *obj) {
    s32 count;
    s32 i;
    s32 modelNo;

    modelNo = 1;
    count = 0;
    do {
        count++;
        obj->model[modelNo] = Hu3DModelLink(obj->model[0]);
        modelNo++;
    } while (count < 5);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    for (i = 0; i < 2; i++) {
        treasureDivers_SchoolStart(obj, i);
    }
}

// Moves the schools of fish. The two followers of each fish use its older places.
void treasureDivers_SchoolMain(omObjData *obj) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        if (treasureDivers_SchoolSpread[i] < treasureDivers_SchoolPos[i].speed) {
            treasureDivers_SchoolSpread[i]++;
        }
        if (treasureDivers_SchoolSpread[i] > treasureDivers_SchoolPos[i].speed) {
            treasureDivers_SchoolSpread[i]--;
        }
        treasureDivers_SchoolTrail[i][treasureDivers_TrailNo].x = treasureDivers_SchoolPos[i].x;
        treasureDivers_SchoolTrail[i][treasureDivers_TrailNo].y = treasureDivers_SchoolPos[i].y;
        treasureDivers_SchoolTrail[i][treasureDivers_TrailNo].z = treasureDivers_SchoolPos[i].z;
        treasureDivers_SchoolTrail[i][treasureDivers_TrailNo].rotY = treasureDivers_SchoolPos[i].rotY;
        treasureDivers_SchoolTrail[i][treasureDivers_TrailNo].rotZ = treasureDivers_SchoolPos[i].rotZ;
        treasureDivers_SchoolAngles[i] += treasureDivers_Random(3) + 2;
        if (treasureDivers_SchoolAngles[i] > 360) {
            treasureDivers_SchoolAngles[i] = 0;
        }
        treasureDivers_SchoolPos[i].x += (sindf(treasureDivers_SchoolAngles[i]) + 1.0f) * treasureDivers_SchoolPos[i].speed;
        if (treasureDivers_SchoolAngles[i] < 180) {
            treasureDivers_SchoolPos[i].y += 3.0f;
        } else {
            treasureDivers_SchoolPos[i].y -= 3.0f;
        }
        if ((treasureDivers_SchoolAngles[i] == 180) | (treasureDivers_SchoolAngles[i] == 0)) {
            if (treasureDivers_Random(0) & 1) {
                treasureDivers_SchoolPos[i].speed = -treasureDivers_SchoolPos[i].speed;
                if (treasureDivers_SchoolPos[i].speed < 0.0f) {
                    treasureDivers_SchoolPos[i].rotY = 0.0f;
                } else {
                    treasureDivers_SchoolPos[i].rotY = 180.0f;
                }
            }
        }
        if (treasureDivers_SchoolPos[i].y > 900.0f) {
            treasureDivers_SchoolPos[i].y = 890.0f;
        } else if (treasureDivers_SchoolPos[i].y < 200.0f) {
            treasureDivers_SchoolPos[i].y = 210.0f;
        }
        if (treasureDivers_SchoolPos[i].x > 1700.0f || treasureDivers_SchoolPos[i].x < -1700.0f) {
            treasureDivers_SchoolScale[i] = 2.0 * ((treasureDivers_Random(5) + 3) / 10.0f);
            treasureDivers_SchoolPos[i].z = -800.0f - treasureDivers_SchoolScale[i] * 250.0f;
            treasureDivers_SchoolPos[i].y = 800.0f - treasureDivers_Random(600);
            if (treasureDivers_Random(0) & 1) {
                treasureDivers_SchoolPos[i].x = 1690.0f;
                treasureDivers_SchoolPos[i].speed = -((treasureDivers_Random(5) + 8) + treasureDivers_SchoolScale[i] * 10.0f);
            } else {
                treasureDivers_SchoolPos[i].x = -1690.0f;
                treasureDivers_SchoolPos[i].speed = (treasureDivers_Random(5) + 8) + treasureDivers_SchoolScale[i] * 10.0f;
            }
            if (treasureDivers_SchoolPos[i].speed < 0.0f) {
                treasureDivers_SchoolPos[i].rotY = 0.0f;
            } else {
                treasureDivers_SchoolPos[i].rotY = 180.0f;
            }
            if (treasureDivers_Random(2) == 0) {
                Hu3DModelAttrChange(obj->model[i * 3 + 2], 4, 0);
            } else {
                Hu3DModelAttrChange(obj->model[i * 3 + 2], 4, 4);
            }
        }
        if (i == 0) {
            obj->scale.x = treasureDivers_SchoolScale[0];
            obj->scale.y = treasureDivers_SchoolScale[0];
            obj->scale.z = treasureDivers_SchoolScale[0];
            obj->rot.x = treasureDivers_SchoolPos->rotX;
            obj->rot.y = treasureDivers_SchoolPos->rotY;
            obj->rot.z = treasureDivers_SchoolPos->rotZ;
            obj->trans.x = treasureDivers_SchoolPos->x;
            obj->trans.y = treasureDivers_SchoolPos->y;
            obj->trans.z = treasureDivers_SchoolPos->z;
        } else {
            Hu3DModelScaleSet(obj->model[i * 3], treasureDivers_SchoolScale[i], treasureDivers_SchoolScale[i], treasureDivers_SchoolScale[i]);
            Hu3DModelRotSet(obj->model[i * 3], treasureDivers_SchoolPos[i].rotX, treasureDivers_SchoolPos[i].rotY, treasureDivers_SchoolPos[i].rotZ);
            Hu3DModelPosSet(obj->model[i * 3], treasureDivers_SchoolPos[i].x, treasureDivers_SchoolPos[i].y, treasureDivers_SchoolPos[i].z);
        }
    }
    if (++treasureDivers_TrailNo >= 10) {
        treasureDivers_TrailNo = 0;
    }
    for (i = 0; i < 2; i++) {
        j = treasureDivers_TrailNo - 5;
        if (j < 0) {
            j = treasureDivers_TrailNo + 5;
        }
        Hu3DModelScaleSet(obj->model[i * 3 + 1], treasureDivers_SchoolScale[i], treasureDivers_SchoolScale[i], treasureDivers_SchoolScale[i]);
        Hu3DModelRotSet(obj->model[i * 3 + 1], treasureDivers_SchoolTrail[i][j].rotX, treasureDivers_SchoolTrail[i][j].rotY, treasureDivers_SchoolTrail[i][j].rotZ);
        Hu3DModelPosSet(obj->model[i * 3 + 1], treasureDivers_SchoolTrail[i][j].x + treasureDivers_SchoolSpread[i] * 3, treasureDivers_SchoolTrail[i][j].y + treasureDivers_SchoolSpread[i] * 3, treasureDivers_SchoolTrail[i][j].z + treasureDivers_SchoolSpread[i] * 3);
    }
    for (i = 0; i < 2; i++) {
        j = treasureDivers_TrailNo - 7;
        if (j < 0) {
            j = treasureDivers_TrailNo + 3;
        }
        Hu3DModelScaleSet(obj->model[i * 3 + 2], treasureDivers_SchoolScale[i], treasureDivers_SchoolScale[i], treasureDivers_SchoolScale[i]);
        Hu3DModelRotSet(obj->model[i * 3 + 2], treasureDivers_SchoolTrail[i][j].rotX, treasureDivers_SchoolTrail[i][j].rotY, treasureDivers_SchoolTrail[i][j].rotZ);
        Hu3DModelPosSet(obj->model[i * 3 + 2], treasureDivers_SchoolTrail[i][j].x - treasureDivers_SchoolSpread[i] * 3, treasureDivers_SchoolTrail[i][j].y - treasureDivers_SchoolSpread[i] * 3, treasureDivers_SchoolTrail[i][j].z - treasureDivers_SchoolSpread[i] * 3);
    }
}

// Gets the surface of the water ready.
void treasureDivers_WaterInit(omObjData *obj) {
    treasureDivers_WaterGridInit(obj->model[5]);
    Hu3DModelVtxBufferCopy(obj->model[5]);
}

// Moves the surface of the water.
void treasureDivers_WaterMain(omObjData *obj, f32 speed) {
    treasureDivers_WaterWave(obj->model[5], speed);
}

// Finds the row and the column of each point of the water.
void treasureDivers_WaterGridInit(s16 modelId) {
    HmfVtx *vtx;
    s8 *gridNo;
    u16 size[3];
    s16 vtxNum;
    s16 columnNum;
    s16 rowNum;
    s16 i;
    s16 j;
    s16 a;
    s16 b;

    columnNum = 0;
    treasureDivers_WaterModel = modelId;
    size[0] = abs(((s16 *) HmfModelData[modelId].hmf->vtx)[0] - ((s16 *) HmfModelData[modelId].hmf->vtx)[8]);
    size[1] = abs(((s16 *) HmfModelData[modelId].hmf->vtx)[1] - ((s16 *) HmfModelData[modelId].hmf->vtx)[9]);
    size[2] = abs(((s16 *) HmfModelData[modelId].hmf->vtx)[2] - ((s16 *) HmfModelData[modelId].hmf->vtx)[10]);
    rowNum = 0;
    if (size[0] != 0) {
        treasureDivers_WaterScale = (f32) size[0] / 228.0;
    } else if (size[1] != 0) {
        treasureDivers_WaterScale = (f32) size[1] / 228.0;
    } else if (size[2] != 0) {
        treasureDivers_WaterScale = (f32) size[2] / 228.0;
    }
    vtx = HmfModelData[modelId].hmf->vtx;
    treasureDivers_WaterGridNo = HuMemDirectMalloc(400);
    vtx = HmfModelData[modelId].hmf->vtx;
    vtxNum = HmfModelData[modelId].hmf->vtxNum;
    for (i = 0; i < vtxNum; i++) {
        for (j = 0; j < columnNum; j++) {
            if (vtx->x == treasureDivers_WaterColumns[j]) {
                break;
            }
        }
        if (j >= columnNum) {
            treasureDivers_WaterColumns[columnNum] = vtx->x;
            columnNum++;
        }
        for (j = 0; j < rowNum; j++) {
            if (vtx->y == treasureDivers_WaterRows[j]) {
                break;
            }
        }
        if (j >= rowNum) {
            treasureDivers_WaterRows[rowNum] = vtx->y;
            rowNum++;
        }
        vtx = (HmfVtx *) ((s8 *) vtx + 0x10);
    }
    for (i = 0; i < columnNum - 1; i++) {
        for (j = i; j < columnNum; j++) {
            if (treasureDivers_WaterColumns[i] > treasureDivers_WaterColumns[j]) {
                a = treasureDivers_WaterColumns[i];
                b = treasureDivers_WaterColumns[j];
                treasureDivers_WaterColumns[i] = b;
                treasureDivers_WaterColumns[j] = a;
            }
        }
    }
    for (i = 0; i < rowNum - 1; i++) {
        for (j = i; j < rowNum; j++) {
            if (treasureDivers_WaterRows[i] > treasureDivers_WaterRows[j]) {
                a = treasureDivers_WaterRows[i];
                b = treasureDivers_WaterRows[j];
                treasureDivers_WaterRows[i] = b;
                treasureDivers_WaterRows[j] = a;
            }
        }
    }
    vtx = HmfModelData[modelId].hmf->vtx;
    gridNo = (s8 *) treasureDivers_WaterGridNo;
    for (i = 0; i < vtxNum; i++) {
        for (j = 0; j < columnNum; j++) {
            if (treasureDivers_WaterColumns[j] == vtx->x) {
                break;
            }
        }
        gridNo[0] = j;
        for (j = 0; j < columnNum; j++) {
            if (treasureDivers_WaterRows[j] == vtx->y) {
                break;
            }
        }
        gridNo[1] = j;
        vtx = (HmfVtx *) ((s8 *) vtx + 0x10);
        gridNo += 2;
    }
    treasureDivers_WaterAngle = treasureDivers_WaterUnused = treasureDivers_WaterScroll = 0.0f;
}

// Moves the points and the texture of the water.
void treasureDivers_WaterWave(s16 modelId, f32 speed) {
    HmfData *mdl;
    HmfVtx *src;
    HmfVtx *dst;
    u8 *gridNo;
    f32 sin;
    s16 i;
    s16 vtxNum;

    if (treasureDivers_WaterAngle == 0.0f) {
        for (i = 0; i < 4; i++) {
            treasureDivers_WaveRowX[i] = ((treasureDivers_WaterScale * 45.0f) + (treasureDivers_WaterScale * 20.0f)) - 1.0f;
        }
        for (i = 0; i < 10; i++) {
            treasureDivers_WaveColumnY[i] = (((treasureDivers_WaterScale * 45.0f) / 3.0f) + (treasureDivers_WaterScale * 6.0f)) - 1.0f;
        }
    }
    sin = sindf((s32) treasureDivers_WaterAngle);
    gridNo = (u8 *) treasureDivers_WaterGridNo;
    mdl = HmfModelData[modelId].hmf;
    src = mdl->vtx;
    dst = mdl->vtxBuf[Hu3DBufNo];
    vtxNum = mdl->vtxNum;
    for (i = 0; i < vtxNum; i++, gridNo += 2) {
        *dst = *src;
        if (((gridNo[0] == 0) | (gridNo[0] == 10)) == 0) {
            if (((gridNo[1] == 0) | (gridNo[1] == 5)) == 0) {
                if ((s16) gridNo[1] & 1) {
                    if ((gridNo[0] >> 1) & 1) {
                        dst->x = src->x + (sin * treasureDivers_WaveX[gridNo[1]]);
                    } else {
                        dst->x = src->x - (sin * treasureDivers_WaveX[gridNo[1]]);
                    }
                } else {
                    if ((gridNo[0] >> 1) & 1) {
                        dst->x = src->x - (sin * treasureDivers_WaveX[gridNo[1]]);
                    } else {
                        dst->x = src->x + (sin * treasureDivers_WaveX[gridNo[1]]);
                    }
                }
                if (gridNo[0] & 1) {
                    dst->y = src->y - (sin * treasureDivers_WaveY[gridNo[0]]);
                } else {
                    dst->y = src->y + (sin * treasureDivers_WaveY[gridNo[0]]);
                }
            }
        }
        src++;
        dst++;
    }
    if (treasureDivers_WaterScroll > 32.0) {
        treasureDivers_WaterScroll -= 32.0;
    }
    Hu3DModelTexScrollSet(modelId, -treasureDivers_WaterScroll, 0.0f, 0x10, 0x10);
    if ((omPauseChk() + omAllPauseF) == 0) {
        treasureDivers_WaterAngle += treasureDivers_WaterScale * 2.5f;
        if (treasureDivers_WaterAngle > 360.0f) {
            treasureDivers_WaterAngle = 0.0f;
        }
        treasureDivers_WaterScroll += (treasureDivers_WaterScale * 3.1736112f) * 0.1;
    }
}

// Frees the memory of the water.
void treasureDivers_WaterFree(void)
{
    HuMemDirectFree(treasureDivers_WaterGridNo);
}
