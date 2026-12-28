typedef struct PlayerBonus {
    /* 0x00 */ char pad_00[0x8];
    /* 0x08 */ s16 coinBonus;
} PlayerBonus;

typedef struct PadButton {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ u16 button;
} PadButton;

typedef struct BackWork {
    /* 0x00 */ s8 scaleEndF;
    /* 0x01 */ char pad_01[0x1];
    /* 0x02 */ s16 model[9];
    /* 0x14 */ char pad_14[0x10];
    /* 0x24 */ Vec3f panelScale[4];
} BackWork;

typedef struct PlayerProcess {
    /* 0x00 */ char pad_00[0x8C];
    /* 0x8C */ s32 work;
} PlayerProcess;

typedef struct PlayerProcesses {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ PlayerProcess *player[4];
} PlayerProcesses;

extern PadButton HuPadBtn;
extern f32 minigameStadiumMinigameResultsScreen_PlayerPosX[];
extern BackWork *minigameStadiumMinigameResultsScreen_BackPtr;
extern PlayerProcesses *minigameStadiumMinigameResultsScreen_PlayerProcessPtr;
extern PlayerBonus *minigameStadiumMinigameResultsScreen_PlayerBonusPtr[];
extern u16 minigameStadiumMinigameResultsScreen_HiddenSprite;
extern s16 minigameStadiumMinigameResultsScreen_PanelModel;
extern s16 minigameStadiumMinigameResultsScreen_BaseModel;
extern s16 minigameStadiumMinigameResultsScreen_PanelLoseModel;
extern s8 minigameStadiumMinigameResultsScreen_StartF;

typedef struct PanelWork {
    /* 0x00 */ u8 scaleEndF;
    /* 0x01 */ char pad_01[0xB];
    /* 0x0C */ s16 model[12];
    /* 0x24 */ Vec3f scale[1];
} PanelWork;

typedef struct PlayerNumber {
    /* 0x00 */ char pad_00[2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad_04[6];
    /* 0x0A */ s16 coinNew;
    /* 0x0C */ char pad_0C[0x38];
    /* 0x44 */ u16 sprite[3];
    /* 0x4A */ s16 digit[3];
} PlayerNumber;
