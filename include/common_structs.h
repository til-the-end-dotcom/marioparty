#ifndef _COMMON_STRUCTS_
#define _COMMON_STRUCTS_

#include "types.h"
#include "engine/math.h"
#include "PR/mbi.h"
#include "PR/os.h"

typedef struct Vec2f {
               f32 x;
               f32 y;
} Vec2f;

typedef struct Vec2s {
               s16 x;
               s16 y;
} Vec2s;

typedef struct {
    u16 x, y;
} Vec2hu;

typedef struct Vec2w {
               s32 x;
               s32 y;
} Vec2w;

typedef struct Vec3f {
               f32 x;
               f32 y;
               f32 z;
} Vec3f;

typedef Vec3f Vec; // Mario Party 2 and 3 only have this name

typedef struct Vec3s {
               s32 x;
               s32 y;
               s32 z;
} Vec3s;

typedef struct Vec4f {
               f32 x;
               f32 y;
               f32 z;
               f32 w;
} Vec4f;

typedef struct Color_RGB8 {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
} Color_RGB8; //sizeof 3

typedef struct unk_Struct01 {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ char pad2[6];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ char unk_14[4];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ char unk_28[8];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ char unk_34[0x1C];
    /* 0x50 */ volatile s32 unk_50;
    /* 0x54 */ u16 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
} unk_Struct01;

typedef struct unkGlobalStruct_00 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ char unk_06[4];
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
                union {
                    f32 floatingPoint;
                    u8 b[4];
                } unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ char unk_28[4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ char unk_44[8];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s8 unk_52;
    /* 0x53 */ char unk_53[1];
    /* 0x54 */ u8 unk_54[2];
    /* 0x56 */ s8 unk_56;
    /* 0x57 */ s8 unk_57;
    /* 0x58 */ s8 unk_58;
    /* 0x59 */ char unk_59[3];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ struct unkGlobalStruct_00* unk_68;
    /* 0x6C */ char unk_6C[0x14];

    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u16 unk88;
    /* 0x8A */ s16 unk8A;
    /* 0x8C */ s16 unk8C;
    /* 0x8E */ s16 unk8E;
    /* 0x90 */ s16 unk90;
    /* 0x92 */ s16 unk92;
    /* 0x94 */ char unk94[0x1A];
    /* 0xAE */ u16 unkAE;
    /* 0xB0 */ u16 unk_B0;
    /* 0xB2 */ char unk_B2[1];
    /* 0xB3 */ s8 unk_B3;
    /* 0xB4 */ char unk_B4[0x08];
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ u16 unk_C0;
    /* 0xC2 */ char unk_C2[0x16];
    /* 0xD8 */ void* unk_D8; // possibly unkGlobalStruct_00*
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ unk_Struct01* unk_E4; // possibly void*
} unkGlobalStruct_00; /* size = 0xE8 */

typedef struct unkGlobalStruct_01 {
    /* 0x00 */ char unk_00[0x3C];
} unkGlobalStruct_01; //sizeof 0x3C

typedef struct unkGlobalStruct_02 {
    /* 0x00 */ char unk_00[4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ char unk_06[2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ char unk_0C[0x1C];
    /* 0x28 */ unkGlobalStruct_01* unk_28;
} unkGlobalStruct_02; //sizeof 0x2C

typedef struct omObjData {
/* 0x00 */ u16 stat;
/* 0x02 */ s16 next_idx_alloc;
/* 0x04 */ s16 prio;
/* 0x06 */ s16 prev;
/* 0x08 */ s16 next;
/* 0x0A */ s16 next_idx;
/* 0x0C */ s16 group;
/* 0x0E */ s16 group_idx;
/* 0x10 */ s32 signals;
/* 0x14 */ void* func_ptr;
/* 0x18 */ Vec trans;
/* 0x24 */ Vec rot;
/* 0x30 */ Vec scale;
/* 0x3C */ u16 mdlcnt;
// /* 0x3E */ char unk_3E[2];
/* 0x40 */ s16* model;
/* 0x44 */ u16 mtncnt;
// /* 0x46 */ char unk_46[2];
/* 0x48 */ s16* motion;
/* 0x4C */ u8 work[4];
/* 0x50 */ void* data;
} omObjData; //sizeof 0x54

typedef struct GAMEMES {
    /* 0x00 */ u8 mesNo;
    /* 0x01 */ u8 stat;
    /* 0x02 */ u8 color;
    /* 0x02 */ u8 alpha;
    /* 0x04 */ s16 time;
    /* 0x06 */ s16 maxTime;
    /* 0x08 */ s16 step;
    /* 0x0A */ s16 angle;
    /* 0x0C */ s16 alphaAngle;
    /* 0x0E */ s16 angleSpeed;
    /* 0x10 */ void* str;
    /* 0x14 */ s16 strGId[16];
    /* 0x34 */ s16 strSprId[16];
    /* 0x54 */ f32 x;
    /* 0x58 */ f32 y;
    /* 0x5C */ f32 scaleX;
    /* 0x60 */ f32 scaleY;
    /* 0x64 */ f32 rot;
} GAMEMES; //sizeof 0x68

typedef struct jump_buf
{
    void *sp;
    void *func;
    u32 regs[21];
} jmp_buf;

typedef void (*process_func)();

typedef struct Process {
/* 0x00 */ struct Process *next;
/* 0x04 */ struct Process *youngest_child;
/* 0x08 */ struct Process *oldest_child;
/* 0x0C */ struct Process *relative;
/* 0x10 */ struct Process *parent_oldest_child;
/* 0x14 */ struct Process *new_process;
/* 0x18 */ void *heap;
/* 0x1C */ u16 exec_mode;
/* 0x1E */ u16 stat;
/* 0x20 */ u16 priority;
/* 0x22 */ s16 dtor_idx;
/* 0x24 */ s32 sleep_time;
/* 0x28 */ void *base_sp;
/* 0x2C */ jmp_buf prc_jump;
/* 0x88 */ process_func destructor;
/* 0x8C */ void *user_data;
} Process; //sizeof 0x90

typedef struct HuOmPrcEntry {
           u16 stat; // OM_STAT_*
           s16 next;
           Process* processInstance;
           void (*destructor)();
} HuOmPrcEntry;

// The matrices of one frame buffer of a camera
typedef struct HuCamMtxs {
    /* 0x00 */ Mtx projMtx;
    /* 0x40 */ Mtx lookAtMtx;
} HuCamMtxs; //sizeof 0x80

typedef struct HuCamera {
    /* 0x000 */ Vec3f pos;
    /* 0x00C */ Vec3f at;
    /* 0x018 */ Vec3f up;
    /* 0x024 */ Vec3f screenScale;
    /* 0x030 */ Vec3f screenPos;
    /* 0x03C */ char pad3C[4];
    /* 0x040 */ f32 fov;
    /* 0x044 */ f32 near;
    /* 0x048 */ f32 far;
    /* 0x04C */ u16 perspNorm;
    /* 0x04E */ s16 unk4E;
    /* 0x050 */ char pad50[8];
    /* 0x058 */ Vp viewports[8]; // one for each frame buffer
    /* 0x0D8 */ Vec4f scissor; // left, top, right, bottom
    /* 0x0E8 */ void (*modelHook)(s32, void *);
    /* 0x0EC */ s32 modelHookData;
    /* 0x0F0 */ void (*preDrawHook)(s16);
    /* 0x0F4 */ void (*postDrawHook)(s16);
    /* 0x0F8 */ HuCamMtxs mtxs[8]; // one for each frame buffer
} HuCamera; //sizeof 0x4F8

// The matrices of one frame buffer of a camera

typedef struct Object {
/* 0x00 */ struct Object *prev; // may be NULL
/* 0x04 */ struct Object *next;
/* 0x08 */ s16 modelNo;
/* 0x0A */ u16 flags;
/* 0x0C */ Vec3f coords;
/* 0x18 */ Vec3f rot;
/* 0x24 */ f32 xScale;
/* 0x28 */ f32 yScale;
/* 0x2C */ f32 zScale;
/* 0x30 */ f32 height; // above coords.y
/* 0x34 */ f32 velY; // speed of the height
/* 0x38 */ f32 gravity; // change of velY in each frame
/* 0x3C */ omObjData* omObj1; // the model
/* 0x40 */ omObjData* omObj2; // the shadow, may be NULL
/* 0x44 */ s16 baseMotion;
/* 0x46 */ s16 motion;
// The game only allocates 0x48 bytes. Two overlays use the rest for other types:
// Bobsled Run means omObjData.work[3], and the results of Mini-Game Stadium mean Process.user_data.
/* 0x48 */ char unk_48[0xB];
/* 0x53 */ s8 unk_53;
/* 0x54 */ char unk_54[0x38];
/* 0x8C */ struct Object* unk_8C;
} Object; //sizeof 0x48 in the game


typedef struct GW_PLAYER {
/* 0x00 */ u8 group;
/* 0x01 */ u8 cpu_difficulty;
/* 0x02 */ u8 cpu_difficulty_copy;
/* 0x03 */ u8 port; //controller port
/* 0x04 */ u8 character;
/* 0x05 */ char unk_05; //likely padding
/* 0x06 */ u16 flags; // (flags) including CPU flag
/* 0x08 */ s16 coins; //player's current coins
/* 0x0A */ s16 coins_mg; //coins to give to player after minigame
/* 0x0C */ s16 stars;
/* 0x0E */ s16 cur_chain;
/* 0x10 */ u16 cur_space;
/* 0x12 */ u16 next_chain;
/* 0x14 */ u16 next_space;
/* 0x16 */ s8 poisoned_flag;
/* 0x17 */ u8 turn_status; //space type player landed on
/* 0x18 */ u8 player_index; //0, 1, 2, or 3
/* 0x19 */ char unk_19[3]; //likely padding
/* 0x1C */ Process* process; //some heap instance
/* 0x20 */ Object* player_obj; //ptr to player_obj on heap
/* 0x24 */ s16 coins_total; //how many coins a player has won/lost in minigames
/* 0x26 */ s16 coins_max; //highest amount of coins player has held
/* 0x28 */ u8 happening_count;
/* 0x29 */ u8 red_count;
/* 0x2A */ u8 blue_count;
/* 0x2B */ u8 minigame_count;
/* 0x2C */ u8 chance_count;
/* 0x2D */ u8 mushroom_count;
/* 0x2E */ u8 bowser_count;
/* 0x2F */ char unk_2F;
} GW_PLAYER __attribute__((aligned(4))); //sizeof 0x30
//P1 800F32B0, P2 800F32E0, P3 800F3310, P4 800F3340

// A picture in the 3D world that always faces the camera.
typedef struct HmfSprModel {
/* 0x00 */ s16 model;
/* 0x02 */ s16 texture;
/* 0x04 */ s16 frameNo;
/* 0x06 */ s16 frame;
/* 0x08 */ s16 time;
/* 0x0A */ s16 elapsed;
/* 0x0C */ s16 colorKeyNo;
/* 0x0E */ s16 colorKeyTime;
/* 0x10 */ s16 attr;
/* 0x12 */ u8 alpha;
/* 0x13 */ u8 r;
/* 0x14 */ u8 g;
/* 0x15 */ u8 b;
/* 0x16 */ u8 startR;
/* 0x17 */ u8 startG;
/* 0x18 */ u8 startB;
/* 0x19 */ u8 startA;
/* 0x1A */ u8 endR;
/* 0x1B */ u8 endG;
/* 0x1C */ u8 endB;
/* 0x1D */ u8 endA;
/* 0x1E */ s16 unk_1E;
/* 0x20 */ s32 colorKeys;
} HmfSprModel;

// typedef struct viewAngle {
// /* 0x00 */ f32 y;
// /* 0x04 */ f32 x;
// /* 0x08 */ f32 z;
// } viewAngle; //sizeof 0xC

// typedef struct cameraPosition {
// /* 0x00 */ f32 x;
// /* 0x04 */ f32 y;
// /* 0x08 */ f32 z;
// } cameraPosition;

typedef struct HeapNode {
    s32 size;
    u8 heap_constant;
    u8 used; // bool
    struct HeapNode* prev;
    struct HeapNode* next;
} HeapNode;

typedef struct board_overlay_entrypoint {
    s16 index;
    void (*fn)();
} board_overlay_entrypoint;

typedef struct GW_SYSTEM {
/* 0x00 */ s16 unk_00; // always 2 in a board game. With 0 or 1 a board starts with some star spaces marked as used.
/* 0x02 */ s16 curBoardIndex;
/* 0x04 */ s16 playType; //lite play, standard play, full play (20, 35, 50 turns)
/* 0x06 */ s16 maxTurns;
/* 0x08 */ s16 currentTurn;
/* 0x0A */ s16 chosenStarSpaceIndex;
/* 0x0C */ s16 starSpaces[7];
/* 0x1A */ s16 starFlagNo; // flag of the star space that was just reached
/* 0x1C */ s16 curPlayerIndex;
/* 0x1E */ s16 mgNo; // number of the minigame, -1 for none
/* 0x20 */ s16 curSpaceIndex;
/* 0x22 */ u8 saveSetting;
/* 0x23 */ s8 minigameExplanation;
/* 0x24 */ u8 messageSpeed;
/* 0x25 */ char unk_25;
} GW_SYSTEM; //sizeof 0x26

typedef struct GwQuest_s {
/* 0x00 */ s8 charNo;
/* 0x01 */ s8 charNoTeam;
/* 0x02 */ s8 mapNo;
/* 0x03 */ s8 lifeNum;
/* 0x04 */ u8 mgFlag[8];
/* 0x0C */ s8 coinNum;
/* 0x0D */ s8 masuPathNo;
/* 0x0E */ s8 masuNo;
} GWQUEST;

// Is this really just object? What is up with unk60?

// The guide with its message window at the side of the screen
typedef struct MBGuide {
    /* 0x00 */ Object* obj;
    /* 0x04 */ Process* process; // keeps its camera up to date
    /* 0x08 */ s16 winId;
    /* 0x0A */ s16 y; // height on the screen
} MBGuide; //sizeof 0x0C

typedef struct unkStructTest {
/* 0x00 */ s16 unk_00[12];
/* 0x18 */ s16 unk_16;
/* 0x1A */ s16 unk_18;
/* 0x1C */ s16 unk_1A;
/* 0x1E */ s16 unk_1C;
} unkStructTest;

typedef struct MBSprSet {
    /* 0x00 */ struct MBSprSet* prev;
    /* 0x04 */ struct MBSprSet* next;
    /* 0x08 */ s16 amount;
    /* 0x0A */ s16 spriteGroup;
    /* 0x0C */ s16* model;
} MBSprSet;

// A line, triangle or quad of an object.
typedef struct HmfFace {
    /* 0x00 */ u8 vtxNum; // 0x80: vertex colors from the materials instead of light
    /* 0x01 */ char normal[3];
    /* 0x04 */ s16 vtxNo[2]; // unknown array size
    /* 0x08 */ char unk_08[4];
    /* 0x0C */ f32 texS[1]; // unknown array size
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ f32 texT[1]; // unknown array size
    /* 0x20 */ char unk_20[0xC];
    /* 0x2C */ u8 vtxMatNo[4]; // unknown array size
    /* 0x30 */ s16 matNo;
    /* 0x32 */ s16 texNo; // -1: no texture
} HmfFace; //sizeof 0x34

typedef struct HmfObjData {
    /* 0x00 */ s16 matNo;
    /* 0x02 */ s16 tpLvl;
    /* 0x04 */ u16 faceNum;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 nameHash;
    /* 0x0A */ s16 vtxStart;
    /* 0x0C */ u16 vtxNum;
    /* 0x0E */ s16 polyStart;
    /* 0x10 */ u16 polyNum;
    /* 0x12 */ s16 sortNo; // its place in the list of objects to draw
    /* 0x14 */ u32 attr;
    /* 0x18 */ u8 name[4]; // unknown array size
    /* 0x1C */ char unk_1C[0x14];
    /* 0x30 */ u8 texNo;
    /* 0x31 */ char unk_31[3];
    /* 0x34 */ HmfFace* faces;
    /* 0x38 */ char unk_38[0x12];
    /* 0x4A */ s16 minX;
    /* 0x4C */ s16 minY;
    /* 0x4E */ s16 minZ;
    /* 0x50 */ s16 maxX;
    /* 0x52 */ s16 maxY;
    /* 0x54 */ s16 maxZ;
    /* 0x56 */ char unk_56[2];
    /* 0x58 */ struct HmfData* linkHmf;
} HmfObjData; //sizeof 0x5C

typedef struct HmfHierNode {
    /* 0x00 */ s16 objNo;
    /* 0x02 */ s16 next;
    /* 0x04 */ s16 child;
    /* 0x02 */ char unk_06[2];
    /* 0x08 */ Vec3f basePos;
    /* 0x14 */ Vec3f baseRot;
    /* 0x20 */ Vec3f baseScale;
    /* 0x2C */ Vec3f pos;
    /* 0x38 */ Vec3f rot;
    /* 0x44 */ u8 posDirty;
    /* 0x45 */ u8 rotDirty;
    /* 0x46 */ char unk_46[2];
    /* 0x48 */ struct HmfData* hmf;
    /* 0x4C */ Matrix4f mtx;
} HmfHierNode; //sizeof 0x8C

typedef struct HmfNodeData {
    /* 0x00 */ s16 childNum;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s16* children;
    /* 0x08 */ Vec3f basePos;
    /* 0x14 */ Vec3f baseRot;
    /* 0x20 */ Vec3f baseScale;
    /* 0x2C */ Vec3f unk_2C; // never used
    /* 0x38 */ Vec3f pos;
    /* 0x44 */ Vec3f rot;
    /* 0x50 */ Vec3f scale;
    /* 0x5C */ u8 posDirty;
    /* 0x5D */ u8 rotDirty;
    /* 0x5E */ u8 scaleDirty;
    /* 0x5F */ char unk_5F;
    /* 0x60 */ struct HmfData* hmf;
    /* 0x64 */ Matrix4f mtx;
} HmfNodeData; //sizeof 0xA4

typedef struct HmfPalette {
    /* 0x00 */ s8 name[0x18]; // name
    /* 0x18 */ u8 refCount;
    /* 0x1A */ s16 numColors;
    /* 0x1C */ s16 nameHash;
    /* 0x20 */ struct HmfData* file;
    /* 0x24 */ s32 img;
} HmfPalette; //sizeof 0x28

typedef struct HmfTexEntry {
    /* 0x00 */ s8 name[0x18]; // name
    /* 0x18 */ u8 fmt;
    /* 0x1B */ u8 siz;
    /* 0x1A */ u8 width;
    /* 0x1B */ u8 height;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 paletteNo;
    /* 0x20 */ u16 nameHash;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ u8* img;
    /* 0x28 */ struct HmfData* file;
    /* 0x2C */ HmfPalette* palette;
} HmfTexEntry; //sizeof 0x30

typedef struct HmfTexAttr {
    /* 0x00 */ s8 type;
    /* 0x01 */ s8 wrapS;
    /* 0x02 */ s8 wrapT;
    /* 0x03 */ s8 imgSeg;
    /* 0x04 */ s8 palSeg;
    /* 0x05 */ u8 colR;
    /* 0x06 */ u8 colG;
    /* 0x07 */ u8 colB;
    /* 0x08 */ char colA;
    /* 0x09 */ u8 animNo;
    /* 0x0A */ char unk_0A[2];
    /* 0x0C */ HmfTexEntry* tex;
} HmfTexAttr; //sizeof 0x10

typedef struct HmfMaterial {
    /* 0x00 */ char no;
    /* 0x01 */ u8 lightR;
    /* 0x02 */ u8 lightG;
    /* 0x03 */ u8 lightB;
    /* 0x04 */ char lightA;
    /* 0x05 */ Color_RGB8 ambCol;
    /* 0x08 */ u8 ambA;
    /* 0x09 */ s8 hiliteR;
    /* 0x0A */ s8 hiliteG;
    /* 0x0B */ s8 hiliteB;
    /* 0x0C */ s8 attr;
    /* 0x0D */ u8 tpLvl;
} HmfMaterial; //sizeof 0xE

// Position of a vertex as it stands in the model file.
typedef struct HmfSrcVtx {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} HmfSrcVtx; //sizeof 6

typedef struct HmfExplodeGroup {
    /* 0x00 */ u8 vtxNum;
    /* 0x01 */ char unk_01;
    /* 0x02 */ s16 vtxNo[1]; // unknown array size
    /* 0x04 */ char unk_04[8];
    /* 0x08 */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
} HmfExplodeGroup; //sizeof 0x18

typedef struct HmfColorAnim {
    /* 0x00 */ s16 materialNo;
    /* 0x02 */ s16 keyNum;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 length;
    /* 0x08 */ u16* times;
    /* 0x0C */ u8 (*colors)[4];
} HmfColorAnim; //sizeof 0x10

// The lights of the 3D models
typedef struct HmfLightParam {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 stat;
    /* 0x04 */ s8 dirX;
    /* 0x05 */ s8 dirY;
    /* 0x06 */ s8 dirZ;
} HmfLightParam; //sizeof 0x7

typedef struct HmfLightWork {
    /* 0x00 */ s16 maxNo;
    /* 0x02 */ HmfLightParam params[8];
    /* 0x3A */ char unk3A[6];
    /* 0x40 */ Light lights[2][8][8]; // unknown array size
} HmfLightWork;

typedef struct HmfColorMotion {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 attr;
    /* 0x04 */ s16 length;
    /* 0x06 */ char unk_06[2];
    /* 0x08 */ f32 time; // time
    /* 0x0C */ HmfColorAnim entries[16]; // array size unknown
} HmfColorMotion; //sizeof 0x10C

typedef struct HmfData {
    /* 0x00 */ Gfx** dispList;
    /* 0x04 */ struct HmfVtx* vtx;
    /* 0x08 */ struct HmfVtx* vtxBuf[8];
    /* 0x28 */ u8 sortNo;
    /* 0x29 */ char layer;
    /* 0x2A */ s8 primR;
    /* 0x2B */ s8 primG;
    /* 0x2C */ s8 primB;
    /* 0x2D */ s8 primA;
    /* 0x2E */ s8 envR;
    /* 0x2F */ s8 envG;
    /* 0x30 */ s8 envB;
    /* 0x31 */ s8 envA;
    /* 0x32 */ char unk_32[2];
    /* 0x34 */ u8* file;
    /* 0x38 */ u8* fileEnd;
    /* 0x3C */ u8* chunks;
    /* 0x40 */ void* vtxChunk; // VTX1
    /* 0x44 */ void* faceChunk; // FAC1
    /* 0x48 */ void* objChunk; // OBJ1
    /* 0x4C */ void* matChunk; // MAT1
    /* 0x50 */ void* colChunk; // COL1
    /* 0x54 */ void* attrChunk; // ATR1
    /* 0x58 */ void* motionChunk; // MTN1
    /* 0x5C */ void* stringChunk; // STRG
    /* 0x60 */ void* gridData; // MAP1
    /* 0x64 */ u8 drawnF;
    /* 0x65 */ char unk_65;
    /* 0x66 */ s16 linkNum; // how many models use this data
    /* 0x68 */ u16 memTag;
    /* 0x6A */ s16 objNum;
    /* 0x6C */ s16 texAttrNum;
    /* 0x6E */ s16 srcVtxNum;
    /* 0x70 */ s16 nodeNum;
    /* 0x72 */ s16 vtxNum;
    /* 0x74 */ s16 polyNum;
    /* 0x76 */ s16 matNum;
    /* 0x78 */ HmfSrcVtx* srcVtx;
    /* 0x7C */ Color_RGB8* srcNrm;
    /* 0x80 */ HmfObjData* objs;
    /* 0x84 */ s16 hierNum;
    /* 0x86 */ char unk_86[2];
    /* 0x88 */ HmfHierNode* hier;
    /* 0x8C */ char unk_8C[0x14];
    /* 0xA0 */ HmfNodeData* nodes;
    /* 0xA4 */ HmfTexAttr* texAttrs;
    /* 0xA8 */ HmfMaterial* materials;
    /* 0xAC */ struct Hu3DMotionInfo* motion;
    /* 0xB0 */ struct Hu3DMotionInfo* nextMotion;
    /* 0xB4 */ struct Hu3DMotionInfo* layerMotion;
    /* 0xB8 */ HmfColorMotion* colorMotion;
    /* 0xBC */ HmfTexEntry* reflectTex;
    /* 0xC0 */ f32 motionTime;
    /* 0xC4 */ f32 nextMotionTime;
    /* 0xC8 */ f32 blendRate;
    /* 0xCC */ f32 layerMotionTime;
    /* 0xD0 */ HmfExplodeGroup* explodeGroups;
    /* 0xD4 */ void* unk_D4;
    /* 0xD8 */ void* unk_D8;
    /* 0xDC */ s32 unk_DC;
} HmfData; //sizeof 0xE0

// A vertex for the graphics chip, the same layout as Vtx.
typedef struct HmfVtx {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ char unk_06[2];
    /* 0x08 */ s16 s;
    /* 0x0A */ s16 t;
    /* 0x0C */ Color_RGB8 col; // color, or the normal if the object is lit
    /* 0x0F */ u8 a;
} HmfVtx; //sizeof 0x10

typedef struct HmfModel { //actually global??
    /* 0x00 */ s8 layer;
    /* 0x01 */ char unk_01;
    /* 0x02 */ s16 cameraMask;
    /* 0x04 */ s16 gridNo;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 motionNo;
    /* 0x0A */ s16 motionAttr;
    /* 0x0C */ s16 nextMotionNo;
    /* 0x0E */ s16 nextMotionAttr;
    /* 0x10 */ s16 blendLength;
    /* 0x12 */ s16 blendTime;
    /* 0x14 */ s16 layerMotionNo;
    /* 0x16 */ s16 layerMotionAttr;
    /* 0x18 */ s16 hookObjNo;
    /* 0x1A */ s16 lodModelNo;
    /* 0x1C */ f32 lodDistance;
    /* 0x20 */ s32 attr;
    /* 0x24 */ f32 posX;
    /* 0x28 */ f32 posY;
    /* 0x2C */ f32 posZ;
    /* 0x30 */ f32 rotX;
    /* 0x34 */ f32 rotY;
    /* 0x38 */ f32 rotZ;
    /* 0x3C */ f32 scaleX;
    /* 0x40 */ f32 scaleY;
    /* 0x44 */ f32 scaleZ;
    /* 0x48 */ f32 motionTime;
    /* 0x4C */ f32 motionSpeed;
    /* 0x50 */ f32 motionStart;
    /* 0x54 */ f32 nextMotionTime;
    /* 0x58 */ f32 nextMotionSpeed;
    /* 0x5C */ f32 nextMotionStart;
    /* 0x60 */ f32 layerMotionTime;
    /* 0x64 */ f32 layerMotionSpeed;
    /* 0x68 */ f32 layerMotionStart;
    /* 0x6C */ HmfData* hmf;
    /* 0x70 */ HmfData* hookHmf;
    /* 0x74 */ HmfData* lodHmf;
    /* 0x78 */ void (*drawHook)(Gfx**, s32, s32);
    /* 0x7C */ Mat4 mtx; // Transformation Matrix
    /* 0xBC */ void* hookData;
} HmfModel; //sizeof 0xC0

// One entry of a choice in a text window.
typedef struct HuWinChoice {
    /* 0x00 */ u8 stat; // 0 text, 1 picture, 2 disabled
    /* 0x01 */ char unk01[1];
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
    /* 0x0A */ char unk0A[6];
} HuWinChoice; // sizeof 0x10

// A window with text, a background picture and choices.
typedef struct TextWindow {
/* 0x00 */ u8 stat; // WIN_STAT_*
/* 0x01 */ char padMask; // controllers that can answer, one bit each
/* 0x02 */ u8 color;
/* 0x03 */ u8 speed; // frames per character
/* 0x04 */ u8 charTime; // the same, set to 0 inside a choice
/* 0x05 */ u8 fontSize; // 0: 10x12 pixels, 8: 8x8 pixels
/* 0x06 */ u8 attr; // WIN_ATTR_*
/* 0x07 */ u8 charW;
/* 0x08 */ u8 charH;
/* 0x09 */ u8 spaceX;
/* 0x0A */ u8 spaceY;
/* 0x0B */ u8 scrollY; // lines scrolled so far
/* 0x0C */ u8 scrollSpeed;
/* 0x0D */ u8 bgR;
/* 0x0E */ u8 bgG;
/* 0x0F */ u8 bgB;
/* 0x10 */ s8 choiceNum;
/* 0x11 */ s8 choiceNo;
/* 0x12 */ u8 defaultColor;
/* 0x13 */ u8 lastCharW;
/* 0x14 */ s16 x;
/* 0x16 */ s16 y;
/* 0x18 */ s16 w;
/* 0x1A */ s16 h;
/* 0x1C */ s16 bufW; // size of the pixel buffers
/* 0x1E */ s16 bufH;
/* 0x20 */ s16 centerX;
/* 0x22 */ s16 centerY;
/* 0x24 */ s16 textX; // the part of the window that text may use
/* 0x26 */ s16 textY;
/* 0x28 */ s16 textW;
/* 0x2A */ s16 textH;
/* 0x2C */ s16 cursorX; // place of the next character
/* 0x2E */ s16 cursorY;
/* 0x30 */ s16 arrowX;
/* 0x32 */ s16 arrowY;
/* 0x34 */ s16 timer; // frames until the next character
/* 0x36 */ s16 listPri; // -1 if the slot is free
/* 0x38 */ s16 prio;
/* 0x3A */ s16 prev;
/* 0x3C */ s16 next;
/* 0x3E */ s16 bgSprRes;
/* 0x40 */ s16 textSprRes;
/* 0x42 */ s16 cursorSprRes;
/* 0x44 */ s16 sprGrp;
/* 0x46 */ s16 sprSlots[20]; // pictures of the sprites in sprGrp, -1 for none
/* 0x6E */ s16 cursorStat; // WIN_CURSOR_*
/* 0x70 */ s16 cursorFromX; // of the move to another choice
/* 0x72 */ s16 cursorFromY;
/* 0x74 */ s16 cursorToX;
/* 0x76 */ s16 cursorToY;
/* 0x78 */ s16 cursorTimer;
/* 0x7A */ s8 insertNo; // the insert text that is being printed, or -1
/* 0x7B */ s8 insertFreeF[10];
/* 0x85 */ char unk_85[3];
/* 0x88 */ void* insertMes[10];
/* 0xB0 */ u8* stringPtr;
/* 0xB4 */ void* string;
/* 0xB8 */ u8 usingStringIDBool;
/* 0xB9 */ char unk_B9[3];
/* 0xBC */ u8* mesReturnPtr; // where to go on after an insert text
/* 0xC0 */ void* layerPixels[10]; // the background, then one 4 bit picture for each text color
/* 0xE8 */ void* symbolPixels; // the same for the characters that are colored pictures
/* 0xEC */ f32 scaleX;
/* 0xF0 */ f32 scaleY;
/* 0xF4 */ HuWinChoice choices[24];
/* 0x274 */ s16 imageSlot; // pictures of a styled window
/* 0x276 */ s16 imageSlot2;
/* 0x278 */ char unk_278[4];
} TextWindow; // sizeof 0x27C

typedef struct DecisionTreeNonLeafNode {
    u8 type;
    union {
        u32 data;
        void (*func) ();
    } node_data1;
    union {
        u32 data;
        s32 *node_data;
    } node_data2;
} DecisionTreeNonLeafNode;

typedef struct omOvlHisData { //Object Manager History Data
/* 0x00 */ s32 overlayID;
/* 0x04 */ s16 event;
/* 0x06 */ u16 stat;
} omOvlHisData; //sizeof 0x08

typedef struct GwCommon_s {
/* 0x00 */ u8 unk0;
/* 0x01 */ char unk_01[1];
/* 0x02 */ s16 mgRecord[8];
/* 0x12 */ u8 mgUnlock[7];
/* 0x19 */ u8 mgBuy[7];
/* 0x20 */ u16 boardRecord[8][2];
/* 0x40 */ u32 coinNum;
/* 0x44 */ s16 starNum;
/* 0x46 */ s8 unk_46; // the results scene puts the character of player boardWork[0] here
/* 0x47 */ s8 boardItem;
/* 0x48 */ u8 flag[12];
/* 0x54 */ s16 boardWork[32];
} GWCOMMON; //sizeof 0x94

typedef struct Hu3DHiliteWork {
    /* 0x00 */ Hilite hilite;
    /* 0x10 */ char unk_10[0x30];
    /* 0x40 */ LookAt lookat;
} Hu3DHiliteWork; //sizeof 0x60

// A face that waits to be drawn together with others of the same material and texture.
typedef struct HmfBatchPoly {
    /* 0x00 */ s16 vtxNum;
    /* 0x02 */ s16 vtxNo[4];
    /* 0x0A */ s8 lit;
    /* 0x0B */ char unk_0B;
    /* 0x0C */ HmfMaterial* mat;
    /* 0x10 */ HmfTexAttr* tex;
} HmfBatchPoly; //sizeof 0x14

// An object that waits to be drawn, in a list that is sorted by distance.
typedef struct HmfSortEntry {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 dist;
    /* 0x44 */ void* mtx;
    /* 0x48 */ HmfData* hmf;
    /* 0x4C */ s32 objAttr;
    /* 0x50 */ s32 modelAttr;
    /* 0x54 */ s16 objNo;
    /* 0x56 */ char unk_56;
    /* 0x57 */ u8 next;
    /* 0x58 */ u8 prev;
    /* 0x59 */ char unk_59[3];
} HmfSortEntry; //sizeof 0x5C

// The three parts of a 3D matrix that HuMtx2DSet and HuMtx2DApply use for a sprite
typedef struct HuMtx2DOrg {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} HuMtx2DOrg; //sizeof 0x08

typedef struct HuMtx2DF {
    /* 0x00 */ f32 m00;
    /* 0x04 */ f32 m01;
    /* 0x08 */ char unk_08[8];
    /* 0x10 */ f32 m10;
    /* 0x14 */ f32 m11;
    /* 0x18 */ char unk_18[0x18];
    /* 0x30 */ f32 m30;
    /* 0x34 */ f32 m31;
} HuMtx2DF; // start of a MtxF

typedef struct HuMtx2DL {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ char unk_04[4];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ char unk_0C[0xC];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ char unk_1C[4];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ char unk_24[4];
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ char unk_2C[0xC];
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ s16 unk_3A;
} HuMtx2DL; // start of a Mtx: whole parts from 0x00, fractions from 0x20

typedef struct MBArrow {
    /* 0x00 */ s16 flags;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ Object* obj;
} MBArrow;

typedef struct MBArrowSel {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 num;
    /* 0x04 */ struct MBArrow** arrows;
    /* 0x08 */ Process* proc;
    /* 0x0C */ s16 selected;
    /* 0x0E */ s16 padNo;
    /* 0x10 */ OSMesgQueue mesgQueue;
    /* 0x28 */ OSMesg mesgBuf[16];
    /* 0x68 */ GW_PLAYER* player;
} MBArrowSel;

// The files of a playable character.
typedef struct CharacterFile {
    /* 0x00 */ u16 charNo;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s32 motionDir; // upper 16 bits: the archive directory
    /* 0x08 */ s32 model[2]; // from detailed to simple
    /* 0x10 */ f32 scale;
} CharacterFile; // sizeof 0x14

extern CharacterFile CharFileNoTbl[];

#endif
