#include "common.h"

INCLUDE_ASM("asm/nonmatchings/80BE0", leointerrupt);

INCLUDE_ASM("asm/nonmatchings/80BE0", read_write_track);

INCLUDE_ASM("asm/nonmatchings/80BE0", leochk_mecha);

INCLUDE_ASM("asm/nonmatchings/80BE0", leosetup_BM);

INCLUDE_ASM("asm/nonmatchings/80BE0", leochk_err_reg);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoAnalize_asic_status);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoChk_asic_ready);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoChk_done_status);

INCLUDE_ASM("asm/nonmatchings/80BE0", leosend_asic_cmd_i);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoWait_mecha_cmd_done);

INCLUDE_ASM("asm/nonmatchings/80BE0", leosend_asic_cmd_w);

INCLUDE_ASM("asm/nonmatchings/80BE0", leosend_asic_cmd_w_nochkDiskChange);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoDetect_index_w);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoRecal_i);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoRecal_w);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoSeek_i);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoSeek_w);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoRecv_event_mesg);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoChk_err_retry);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoChk_cur_drvmode);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoDrive_reset);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoChkUnit_atten);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoRetUnit_atten);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoClrUA_RESET);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoClrUA_MEDIUM_CHANGED);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoSetUA_MEDIUM_CHANGED);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoInitUnit_atten);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoSet_mseq);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoClr_queue);

INCLUDE_ASM("asm/nonmatchings/80BE0", leoClr_reset);

INCLUDE_RODATA("asm/nonmatchings/80BE0", leoMseqTbl1);

INCLUDE_RODATA("asm/nonmatchings/80BE0", leoMseqTbl2);

INCLUDE_RODATA("asm/nonmatchings/80BE0", LEOBYTE_TBL1);

INCLUDE_RODATA("asm/nonmatchings/80BE0", LEOBYTE_TBL2);

INCLUDE_RODATA("asm/nonmatchings/80BE0", LEOVZONE_TBL);

INCLUDE_RODATA("asm/nonmatchings/80BE0", LEOZONE_OUTERCYL_TBL);

INCLUDE_RODATA("asm/nonmatchings/80BE0", LEOVZONE_PZONEHD_TBL);
