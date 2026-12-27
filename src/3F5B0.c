#include "common.h"

s16 RunDecisionTree(DecisionTreeNonLeafNode* currentNode) {
    s32 loopIndex;
    DecisionTreeNonLeafNode* tempNode;
    s32 tempVal1;
    s16 tempVal2;
    u32 tempVal3;
    u32 tempVal4;
    u8 tempVal5;

    s32 phi_v0;
    s32 phi_s0;
    s32 phi_s0_2;
    s32 phi_v0_2;
    s32 phi_a0;
    s32 phi_a1;

    DecisionTreeNonLeafNode* phi_s1 = currentNode;

    for (;;phi_s1++) {
        switch (phi_s1->type) {
        case 1:
            if (PlayerHasCoins(-1, phi_s1->node_data1.data) != 0) {
                break;
            }
            continue;
        case 2:
            for (loopIndex = 0; loopIndex < 7; loopIndex++) {
                if ((1 << loopIndex) & phi_s1->node_data1.data) {
                    if (!_CheckFlag(mbDiceDebugFlagTbl[loopIndex])) {
                        break;
                    }
                }
            }
            if (loopIndex == 7) {
                continue;
            }
            break;

        case 3:
            if (((1 << (mbDiceMoveNum - 1)) & phi_s1->node_data1.data)) {
                break;
            }
            continue;
        case 4:
            tempVal4 = phi_s1->node_data1.data;
            tempVal1 = (tempVal4 >> 0x14);
            tempVal2 = phi_s1->node_data1.data;
            tempVal3 = (tempVal4 >> 0x10) & 0xF;
            tempVal1 &= 0xF;

            switch (tempVal3) {
            case 0:
                if (GwCommon.boardWork[tempVal1] == tempVal2) {
                    break;
                }
                continue;
            case 1:
                if (GwCommon.boardWork[tempVal1] != tempVal2) {
                    break;
                }
                continue;
            case 2:
                if ((GwCommon.boardWork[tempVal1] < tempVal2)) {
                    break;
                }
                continue;
            case 3:
                if ((GwCommon.boardWork[tempVal1] <= tempVal2)) {
                    break;
                }
                continue;
            case 4:
                if ((GwCommon.boardWork[tempVal1] > tempVal2)) {
                    break;
                }
                continue;
            case 5:
                if ((GwCommon.boardWork[tempVal1] < tempVal2)) {
                    continue;
                }
                break;
            }
            break;
        case 5:
            if (((1 << MBPlayerRankGet(GetCurrentPlayerIndex())) & phi_s1->node_data1.data)) {
                break;
            }
            continue;
        case 6:
            if (((func_ptr*)phi_s1->node_data1.data)() != 0) {
                break;
            }
            continue;
        case 7:
            if ((u32) GetTurnsElapsed() < (u32) phi_s1->node_data1.data) {
                continue;
            }
        case 0:
            break;
        }
        if ((s32)phi_s1->node_data2.data < 0) {
            phi_s1 = (DecisionTreeNonLeafNode*)phi_s1->node_data2.data - 1;
        } else {
            if (GetPlayerStruct(-1)->cpu_difficulty_copy == 0) {
                phi_a0 = phi_s1->node_data2.data & 0xFF;
            } else {
                phi_a0 = (phi_s1->node_data2.data >> 8);
            }
            if (RNGPercentChance(phi_a0) != 0) {
                tempVal2 = (phi_s1->node_data2.data >> 16) & 1;
            } else {
                tempVal2 = ((phi_s1->node_data2.data >> 16) ^ 1) & 1;
            }
            return tempVal2;
        }
    }
}

void sMBDebugPrint(u16 arg0, u16 arg1, s32 arg2, u8 arg3, u8 arg4) {
    fontcolor = arg4;
    print8((arg0 + 1), (arg1 + 1), (arg2));
    fontcolor = arg3;
    print8(arg0, arg1, arg2);
}


INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDebugComboProc);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugComboCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugComboKill);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugComboCheck);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugPlayerStatPrint);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugKakusiMasuPrint);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugTotalStarPrint);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugMgPlayNumPrint);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugDiceNumPrint);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDebugTurnPrint);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceBlockMain);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceNumberHalfMain);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceNumberMain);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceValueClear);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceInit);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceNumberSprCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceNumberDisp);

INCLUDE_RODATA("asm/nonmatchings/3F5B0", D_800CAC08);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceValDecide);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceNumberObjKill);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceNumberKill);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceNumberDec);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceBlockDispOff);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceBlockDispOn);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceTypeSet);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceBlockCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceBlockFileCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceBlockEventCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceKoopaBlockCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceKinokoBlockCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceYobidasiBlockCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceBlockKill);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceKillAll);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceBlockHit);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceTurnOrderSet);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceBlockCheck);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceRollValueSet);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceRollValueForce);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceRollValueGet);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceEventResultGet);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceKoopaResultGet);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceKinokoResultGet);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceYobidasiResultGet);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceTelopProc);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceRollProc);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceTelopCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceRollCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceKinokoRollProc);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceKinokoRollCreate);

INCLUDE_RODATA("asm/nonmatchings/3F5B0", D_800CACA8);

INCLUDE_RODATA("asm/nonmatchings/3F5B0", D_800CACC4);

INCLUDE_RODATA("asm/nonmatchings/3F5B0", D_800CACDC);

INCLUDE_RODATA("asm/nonmatchings/3F5B0", D_800CACF4);

INCLUDE_ASM("asm/nonmatchings/3F5B0", sMBDiceYobidasiRollProc);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceYobidasiRollCreate);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceSoundStop);

INCLUDE_ASM("asm/nonmatchings/3F5B0", MBDiceSoundResume);
