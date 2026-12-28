#include "common.h"

extern s16 mbCoinChangeSprGrp;
extern s16 mbCoinChangeSprRes[];
extern omObjData* mbCoinChangeObj;

void sMBCoinChangeMain(omObjData* arg0) {
    Vec3f sp10;
    Vec2f sp20;

    sp10.x = (GwPlayer[arg0->work[3]].player_obj)->coords.x;
    sp10.y = (GwPlayer[arg0->work[3]].player_obj)->coords.y + 250.0f;
    sp10.z = (GwPlayer[arg0->work[3]].player_obj)->coords.z;
    MBCamera3Dto2D(&sp10, &sp20);
    if (arg0->work[0] < 30) {
        if (arg0->rot.x > 0.0f) {
            arg0->trans.y -= 0.5f;
        } else {
            arg0->trans.y += 0.5f;
        }
        SprPosSet(mbCoinChangeSprGrp, 0, (sp20.x - 16.0f), (sp20.y + arg0->trans.y));
    } else {
        MBCoinChangeKill();
        return;
    }
    arg0->work[0]++;
}

void MBCoinChangeInit(void) {
    s32 i;

    mbCoinChangeSprGrp = -1;
    
    for (i = 0; i < 2; i++) {
        mbCoinChangeSprRes[i] = -1;
    }
    
    mbCoinChangeObj = 0;
}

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

void ShowPlayerCoinChange(s32 arg0, s32 arg1) {
    Vec3f sp18;
    Vec2f sp28;
    void* temp_s0;
    s16 temp_s5;
    s32 var_s4 = 0;

    if (mbCoinChangeSprGrp == -1) {
        sp18.x = (GwPlayer[arg0].player_obj)->coords.x;
        sp18.y = (GwPlayer[arg0].player_obj)->coords.y + 250.0f;
        sp18.z = (GwPlayer[arg0].player_obj)->coords.z;
        MBCamera3Dto2D(&sp18, &sp28);
        mbCoinChangeObj = omAddObj(-0x8000, 0, 0, -1, &sMBCoinChangeMain);
        mbCoinChangeObj->work[0] = 0;
        mbCoinChangeObj->rot.x = arg1;
        mbCoinChangeObj->trans.x = sp28.x - 16.0f;
        mbCoinChangeObj->trans.y = 0.0f;
        mbCoinChangeObj->work[3] = arg0;
        temp_s5 = SprCreate(4, 5);
        mbCoinChangeSprGrp = temp_s5;
        temp_s0 = DataRead(0xA0013);
        mbCoinChangeSprRes[0] = SprAnimRead(temp_s0);
        DataClose(temp_s0);
        
        if (arg1 > 0) {
            temp_s0 = DataRead(0xA0035);
        } else {
            temp_s0 = DataRead(0xA0036);
        }
        
        mbCoinChangeSprRes[1] = SprAnimRead(temp_s0);
        DataClose(temp_s0);
        SprAnimSet(temp_s5, var_s4, mbCoinChangeSprRes[0], 0);
        SprPrioSet(temp_s5, var_s4, 0x2010);
        SprAttrSet(temp_s5, var_s4, 0x1000);
        SprPosSet(temp_s5, var_s4, (sp28.x - 16.0f), sp28.y);
        SprScaleSet(temp_s5, var_s4, 0.5f, 0.5f);
        var_s4++;
        SprAnimSet(temp_s5, var_s4, mbCoinChangeSprRes[1], 0);
        HuSprAnmModeSet(temp_s5, var_s4, 1);
        if (arg1 > 0) {
            HuSprAnmSet(temp_s5, var_s4, 10, 0);
        } else {
            HuSprAnmSet(temp_s5, var_s4, 11, 0);
        }
        
        SprPrioSet(temp_s5, var_s4, 0x2010);
        SprAttrSet(temp_s5, var_s4, 0x1000);
        SprPosSet(temp_s5, var_s4, 0x10, 0);
        
        var_s4++;
        
        arg1 = (arg1 < 0) ? -arg1 : arg1;
        
        if (arg1 >= 10) {
            SprAnimSet(temp_s5, var_s4, mbCoinChangeSprRes[1], 0);
            HuSprAnmModeSet(temp_s5, var_s4, 1);
            HuSprAnmSet(temp_s5, var_s4, (arg1 / 10), 0);
            SprPrioSet(temp_s5, var_s4, 0x2010);
            SprAttrSet(temp_s5, var_s4, 0x1000);
            SprPosSet(temp_s5, var_s4, 0x20, 0);
            var_s4++;
        }
        
        arg1 -= ((arg1 / 10) * 10);
        
        SprAnimSet(temp_s5, var_s4, mbCoinChangeSprRes[1], 0);
        HuSprAnmModeSet(temp_s5, var_s4, 1);
        HuSprAnmSet(temp_s5, var_s4, arg1, 0);
        SprPrioSet(temp_s5, var_s4, 0x2010);
        SprAttrSet(temp_s5, var_s4, 0x1000);
        SprPosSet(temp_s5, var_s4, var_s4 * 16, 0);
    }
}