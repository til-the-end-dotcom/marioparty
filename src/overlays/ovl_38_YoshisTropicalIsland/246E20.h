extern Object *mb3_RotObjObj[];

// A Thwomp, and what happens when a player reaches it.
typedef struct MB3Thwomp {
    /* 0x00 */ s16 no;
    /* 0x04 */ s16 *arrowTbl;
    /* 0x08 */ DecisionTreeNonLeafNode *comTree;
    /* 0x0C */ s16 link; // way without paying
    /* 0x0E */ s16 linkPaid; // not used by the code
} MB3Thwomp;
