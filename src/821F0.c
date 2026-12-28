/* libleo (64DD disk drive): finds the place and the zone of a block on the disk. */
#include "PR/ultratypes.h"
#include "PR/rcp.h"
#include "PR/os.h"
#include "PR/leo_internal.h"

const char D_800CBBF0[] = "B014A26";
const u8 LEOBYTE_TBL1[] = { 232, 216, 208, 192, 176, 160, 144, 128, 112 };
const u16 LEOBYTE_TBL2[] = { 19720, 18360, 17680, 16320, 14960, 13600, 12240, 10880, 9520 };

const u16 LEOVZONE_TBL[][16] = {
    { 292, 584, 858, 1150, 1442, 1716, 1990, 2264, 2538, 2742, 2946, 3220, 3494, 3768, 4042, 4316 },
    { 292, 584, 858, 1132, 1406, 1698, 1990, 2264, 2538, 2812, 3016, 3220, 3494, 3768, 4042, 4316 },
    { 292, 584, 858, 1132, 1406, 1680, 1954, 2246, 2538, 2812, 3086, 3290, 3494, 3768, 4042, 4316 },
    { 292, 584, 858, 1132, 1406, 1680, 1954, 2228, 2502, 2794, 3086, 3360, 3564, 3768, 4042, 4316 },
    { 292, 584, 858, 1132, 1406, 1680, 1954, 2228, 2502, 2776, 3050, 3342, 3634, 3838, 4042, 4316 },
    { 292, 584, 858, 1132, 1406, 1680, 1954, 2158, 2432, 2706, 2980, 3254, 3528, 3820, 4112, 4316 },
    { 292, 584, 858, 1132, 1406, 1680, 1954, 2158, 2362, 2636, 2910, 3184, 3458, 3732, 4024, 4316 }
};

const u16 LEOZONE_OUTERCYL_TBL[] = {
       0,  158,  316,  465,  614,  763,  912, 1061,  145,  303,  452,  601,  750,  899, 1048, 1162
};

const u8 LEOVZONE_PZONEHD_TBL[][16] = {
    { 0, 1, 2, 9, 8, 3, 4, 5, 6, 7, 0xF, 0xE, 0xD, 0xC, 0xB, 0xA },
    { 0, 1, 2, 3, 0xA, 9, 8, 4, 5, 6, 7, 0xF, 0xE, 0xD, 0xC, 0xB },
    { 0, 1, 2, 3, 4, 0xB, 0xA, 9, 8, 5, 6, 7, 0xF, 0xE, 0xD, 0xC },
    { 0, 1, 2, 3, 4, 5, 0xC, 0xB, 0xA, 9, 8, 6, 7, 0xF, 0xE, 0xD },
    { 0, 1, 2, 3, 4, 5, 6, 0xD, 0xC, 0xB, 0xA, 9, 8, 7, 0xF, 0xE },
    { 0, 1, 2, 3, 4, 5, 6, 7, 0xE, 0xD, 0xC, 0xB, 0xA, 9, 8, 0xF },
    { 0, 1, 2, 3, 4, 5, 6, 7, 0xF, 0xE, 0xD, 0xC, 0xB, 0xA, 9, 8 }
};

const u16 leoZoneEndCylTbl[] = { 0, 158, 316, 465, 614, 763, 912, 1061 };
const u16 LEORAM_START_LBA[] = { 1442, 1990, 2538, 3086, 3634, 4112, 4316 };
const u32 LEORAM_BYTE[] = { 0x24A9DC0, 0x1C226C0, 0x1450F00, 0xD35680, 0x6CFD40, 0x1DA240, 0 };

/* finds the place of a block on the disk */
u32 leoLba_to_phys(u32 lba) {
    u16 cylinder;
    u16 offset;
    u32 zone;
    u32 physZone;
    u16 defectsLeft;
    u16 firstLba;
    u16 defect;
    u16 defectCylinder;

    LEOtgt_param.blocks = 2 - (lba & 1);
    if ((lba & 3) != 0 && (lba & 3) != 3) {
        LEOtgt_param.startBlock = 1;
    } else {
        LEOtgt_param.startBlock = 0;
    }
    zone = leoLba_to_vzone(lba);
    physZone = LEOVZONE_PZONEHD_TBL[LEOdisk_type][zone];
    LEOtgt_param.zone = physZone;
    LEOtgt_param.head = 0;
    if (LEOtgt_param.zone >= 8) {
        LEOtgt_param.zone -= 7;
        LEOtgt_param.head = 1;
    }
    cylinder = LEOZONE_OUTERCYL_TBL[physZone];
    if (zone != 0) {
        firstLba = LEOVZONE_TBL[LEOdisk_type][zone - 1];
    } else {
        firstLba = 0;
    }
    offset = (lba - firstLba) >> 1;
    if (LEOtgt_param.head != 0) {
        LEOtgt_param.cylinder = cylinder - offset;
        cylinder = leoZoneEndCylTbl[LEOtgt_param.zone - 1];
    } else {
        LEOtgt_param.cylinder = cylinder + offset;
    }

    /* skip the defective cylinders before it */
    if (physZone != 0) {
        defect = LEO_sys_data.defectEnd[physZone - 1];
    } else {
        defect = 0;
    }
    defectsLeft = *(LEO_sys_data.defectEnd + physZone) - defect;
    while (defectsLeft != 0) {
        defectCylinder = LEO_sys_data.defects[defect] + cylinder;
        if (LEOtgt_param.cylinder < defectCylinder) {
            break;
        }
        LEOtgt_param.cylinder++;
        defect++;
        defectsLeft--;
    }

    LEOtgt_param.sectorBytes = LEOBYTE_TBL1[LEOtgt_param.zone];
    LEOtgt_param.blockBytes = LEOBYTE_TBL2[LEOtgt_param.zone];
    if (LEO_country_code == LEO_COUNTRY_NONE && lba < 12) {
        LEOtgt_param.sectorBytes = 0xC0;
        LEOtgt_param.blockBytes = 0x3FC0;
    }
    return 0;
}

/* finds the zone of a block */
u16 leoLba_to_vzone(u32 lba) {
    const u16 *lastLba;
    u16 zone;

    lastLba = LEOVZONE_TBL[LEOdisk_type];
    for (zone = 0; zone < 16; zone++) {
        if (lba < *lastLba) {
            return zone;
        }
        lastLba++;
    }
    return 0xFF;
}
