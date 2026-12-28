// The number that shows how many coins a player gets or loses on the board.
// Mario Party 2: the MBCoinChange functions.

#include "common.h"

extern s16 mbCoinChangeSprGrp;
extern s16 mbCoinChangeSprRes[];
extern omObjData* mbCoinChangeObj;

// Bob the number up or down, then squash it flat and remove it after 30 frames.
void sMBCoinChangeMain(omObjData* obj) {
    Vec3f pos;
    Vec2f screen;

    pos.x = (GwPlayer[obj->work[3]].player_obj)->coords.x;
    pos.y = (GwPlayer[obj->work[3]].player_obj)->coords.y + 250.0f;
    pos.z = (GwPlayer[obj->work[3]].player_obj)->coords.z;
    MBCamera3Dto2D(&pos, &screen);
    if (obj->work[0] < 30) {
        if (obj->rot.x > 0.0f) {
            obj->trans.y -= 0.5f;
        } else {
            obj->trans.y += 0.5f;
        }
        SprPosSet(mbCoinChangeSprGrp, 0, (screen.x - 16.0f), (screen.y + obj->trans.y));
    } else {
        MBCoinChangeKill();
        return;
    }
    obj->work[0]++;
}

// Forget the sprites and the object of the coin number.
void MBCoinChangeInit(void) {
    s32 i;

    mbCoinChangeSprGrp = -1;
    
    for (i = 0; i < 2; i++) {
        mbCoinChangeSprRes[i] = -1;
    }
    
    mbCoinChangeObj = 0;
}

// Remove the coin number.
void MBCoinChangeKill(void) {
    s32 i;

    if (mbCoinChangeSprGrp != -1) {
        SprKill(mbCoinChangeSprGrp);
        mbCoinChangeSprGrp = -1;
    }
    
    for (i = 0; i < 2; i++) {
        if (mbCoinChangeSprRes[i] != -1) {
            SprAnimKill(mbCoinChangeSprRes[i]);
            mbCoinChangeSprRes[i] = -1;
        }
    }  
    
    if (mbCoinChangeObj != NULL) {
        omDelObj(mbCoinChangeObj);
        mbCoinChangeObj = NULL;
    }
}

// Show the number of coins a player gets or loses above the model.
void ShowPlayerCoinChange(s32 playerNo, s32 coinNum) {
    Vec3f pos;
    Vec2f screenPos;
    void* data;
    s16 sprGrp;
    s32 sprNo = 0;

    if (mbCoinChangeSprGrp == -1) {
        pos.x = (GwPlayer[playerNo].player_obj)->coords.x;
        pos.y = (GwPlayer[playerNo].player_obj)->coords.y + 250.0f;
        pos.z = (GwPlayer[playerNo].player_obj)->coords.z;
        MBCamera3Dto2D(&pos, &screenPos);
        mbCoinChangeObj = omAddObj(-0x8000, 0, 0, -1, &sMBCoinChangeMain);
        mbCoinChangeObj->work[0] = 0;
        mbCoinChangeObj->rot.x = coinNum;
        mbCoinChangeObj->trans.x = screenPos.x - 16.0f;
        mbCoinChangeObj->trans.y = 0.0f;
        mbCoinChangeObj->work[3] = playerNo;
        sprGrp = SprCreate(4, 5);
        mbCoinChangeSprGrp = sprGrp;
        data = DataRead(0xA0013);
        mbCoinChangeSprRes[0] = SprAnimRead(data);
        DataClose(data);
        
        if (coinNum > 0) {
            data = DataRead(0xA0035);
        } else {
            data = DataRead(0xA0036);
        }
        
        mbCoinChangeSprRes[1] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(sprGrp, sprNo, mbCoinChangeSprRes[0], 0);
        SprPrioSet(sprGrp, sprNo, 0x2010);
        SprAttrSet(sprGrp, sprNo, 0x1000);
        SprPosSet(sprGrp, sprNo, (screenPos.x - 16.0f), screenPos.y);
        SprScaleSet(sprGrp, sprNo, 0.5f, 0.5f);
        sprNo++;
        SprAnimSet(sprGrp, sprNo, mbCoinChangeSprRes[1], 0);
        HuSprAnmModeSet(sprGrp, sprNo, 1);
        if (coinNum > 0) {
            HuSprAnmSet(sprGrp, sprNo, 10, 0);
        } else {
            HuSprAnmSet(sprGrp, sprNo, 11, 0);
        }
        
        SprPrioSet(sprGrp, sprNo, 0x2010);
        SprAttrSet(sprGrp, sprNo, 0x1000);
        SprPosSet(sprGrp, sprNo, 0x10, 0);
        
        sprNo++;
        
        coinNum = (coinNum < 0) ? -coinNum : coinNum;
        
        if (coinNum >= 10) {
            SprAnimSet(sprGrp, sprNo, mbCoinChangeSprRes[1], 0);
            HuSprAnmModeSet(sprGrp, sprNo, 1);
            HuSprAnmSet(sprGrp, sprNo, (coinNum / 10), 0);
            SprPrioSet(sprGrp, sprNo, 0x2010);
            SprAttrSet(sprGrp, sprNo, 0x1000);
            SprPosSet(sprGrp, sprNo, 0x20, 0);
            sprNo++;
        }
        
        coinNum -= ((coinNum / 10) * 10);
        
        SprAnimSet(sprGrp, sprNo, mbCoinChangeSprRes[1], 0);
        HuSprAnmModeSet(sprGrp, sprNo, 1);
        HuSprAnmSet(sprGrp, sprNo, coinNum, 0);
        SprPrioSet(sprGrp, sprNo, 0x2010);
        SprAttrSet(sprGrp, sprNo, 0x1000);
        SprPosSet(sprGrp, sprNo, sprNo * 16, 0);
    }
}