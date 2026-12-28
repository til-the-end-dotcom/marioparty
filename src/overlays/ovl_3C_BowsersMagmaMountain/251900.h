extern Object *mb7_BowserObj;
extern Object *mb7_KoopaTroopaObj;
extern Object *mb7_BooObj;
extern Object *mb7_RockBaseObj;

// A falling rock.
typedef struct MB7Rock {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 speedX;
    /* 0x0C */ BoardSpace *space;
} MB7Rock;

// A fork with a shortcut. shortcutSel tells which of the two ways is the shortcut.
typedef struct MB7Fork {
    /* 0x00 */ s16 no;
    /* 0x04 */ s16 *arrowTbl;
    /* 0x08 */ DecisionTreeNonLeafNode *comTree;
    /* 0x0C */ s16 link0;
    /* 0x0E */ s16 masu0;
    /* 0x10 */ s16 link1;
    /* 0x12 */ s16 masu1;
    /* 0x14 */ s16 shortcutSel;
} MB7Fork;
