extern s32 HuSprStripRestNum; // lines left for the last strip
extern s32 HuSprStripLineNum; // lines in one strip
extern s32 HuSprTexLoadType; // SPR_LOAD_*
extern s32 HuSprTexFmt; // texture format
extern s32 HuSprTexSiz; // texel size
extern s32 HuSprStripNum; // number of full strips
extern s32 HuSprTexStep; // 4 in copy mode, else 1
extern Vtx *HuSprVtxBufPtr;

#define SPR_IS_TURNED(sprite) (fabs((sprite)->rot) > 0.1f || ((sprite)->drawAttr & HUSPR_ATTR_WRAP_S) || ((sprite)->drawAttr & HUSPR_ATTR_TILE) == HUSPR_ATTR_TILE)
