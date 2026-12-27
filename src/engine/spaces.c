#include "engine/process.h"
#include "spaces.h"


void LoadSpaceTextures(s16 type) {
   int i;
   u32 *ptr;

   mbMasuBmpMode = type;
   switch (type) {
      case 0:
         ptr = mbMasuBmpFileTbl;
         break;
      case 1:
         ptr = mbMasuBmpMapFileTbl;
         break;
      default:
         ptr = mbMasuBmpIslandFileTbl;
         break;
   }

   for (i = 0; i < SPACE_TYPE_TOTAL; i++) {
      if (ptr[i] != 0) {
         mbMasuBmpTbl[i] = DataRead(ptr[i]);
      }
      else {
         mbMasuBmpTbl[i] = NULL;
      }
   }
}

/* HuMemMemoryFree mbMasuBmpTbl. */
void FreeSpaceTextures(void) {
   s32 i;
   for (i = 0; i < SPACE_TYPE_TOTAL; i++) {
      if (mbMasuBmpTbl[i] != NULL) {
         DataClose(mbMasuBmpTbl[i]);
      }
      mbMasuBmpTbl[i] = NULL;
   }
}

/* Set board as 0? */
void LoadInitialSpaceTextures(void) {
   LoadSpaceTextures(0);
   mbMasuFileData = NULL;
}

void FreeSpaceTexturesWrapper(void) {
   FreeSpaceTextures();
}

/* HuMemMemoryFree and then set mbMasuBmpTbl */
void ChangeSpaceTextures(s16 type) {
   FreeSpaceTextures();
   LoadSpaceTextures(type);
}

/* Rendering */
// TODO: https://decomp.me/scratch/Ccp3B ~90%
void RenderSpaces(void **displayList, void *param_2, u8 param_3);
INCLUDE_ASM("asm/nonmatchings/engine/spaces", RenderSpaces);

/* Get pointer to space data section */
u8 *GetSpaceDataStream(u8 *byteSteam, s32 metaDataOffset) {
   u16* pDataOffset = (u16*) &byteSteam[metaDataOffset];
   return &byteSteam[*pDataOffset];
}

void Hu3DLayerHookSet(s16, void*); // Unk
/* Load Board Related Data From File */
s32 LoadBoardSpaces(s16 dir, s16 file) {
   //struct board_def *boarddef;
   u16* pDataStream;
   BoardSpace *pSpaceData;
   ChainData *pChainData;
   u8* chainOffsets;
   s16* chainValues;
   s32 i, j;

   mbMasuFileData = DataRead((dir << 16) | file);
   if (mbMasuFileData != NULL) {
      /* Reset special space event lists */
      mbMasuEventList2 = NULL;
      mbMasuEventList3 = NULL;
      mbMasuEventList4 = NULL;
      mbMasuEventList5 = NULL;
      pDataStream = (u16*) mbMasuFileData;
      spaceCnt = *pDataStream++;
      mbMasuLinkNum = *pDataStream++;
      mbMasuRandomLinkNum = *pDataStream++;

      /* Load space data */
      mbMasuData = (BoardSpace*) MallocTemp(spaceCnt * sizeof(BoardSpace));
      pDataStream = (u16*) GetSpaceDataStream(mbMasuFileData, 6);
      for (i = 0, pSpaceData = mbMasuData; i < spaceCnt; i++, pSpaceData++) {
         Vec3f *pos;
         pSpaceData->dispF = 1;
         pSpaceData->flags = *pDataStream++;
         pSpaceData->spaceType = *pDataStream++;
         pos = (Vec3f*) pDataStream;
         pSpaceData->coords.x = pos->x * 5.0f;
         pSpaceData->coords.y = pos->y * 5.0f;
         pSpaceData->coords.z = pos->z * 5.0f;
         pDataStream = (u16*) (++pos);
         pSpaceData->sx = 1.0f;
         pSpaceData->sy = 1.0f;
         pSpaceData->sz = 1.0f;
         pSpaceData->eventList = NULL;
      }

      /* Load chain data 1 */
      mbMasuLinkData = (ChainData*) MallocTemp(mbMasuLinkNum * sizeof(ChainData));
      chainOffsets = GetSpaceDataStream(mbMasuFileData, 8);
      for (i = 0, pChainData = mbMasuLinkData; i < mbMasuLinkNum; i++, pChainData++) {
         pDataStream = (u16*) GetSpaceDataStream(chainOffsets, i * 2);
         pChainData->len = *pDataStream;
         pDataStream++;

         pChainData->spaceIndices = (s16*)MallocTemp( (s16) pChainData->len * sizeof(s16));
         chainValues = pChainData->spaceIndices;
         for(j = 0; j < (s16) pChainData->len; j++) {
               *chainValues++ = *pDataStream++;
         }
      }

      /* Load chain data 2 */
      mbMasuRandomLinkData = (ChainData*) MallocTemp(mbMasuRandomLinkNum  * sizeof(ChainData));
      chainOffsets = GetSpaceDataStream(mbMasuFileData, 10);
      for (i = 0, pChainData = mbMasuRandomLinkData; i < mbMasuRandomLinkNum; i++, pChainData++) {
         pDataStream = (u16*) GetSpaceDataStream(chainOffsets, i * 2);
         pChainData->len = *pDataStream;
         pDataStream++;

         pChainData->spaceIndices = (s16*)MallocTemp( (s16)pChainData->len * sizeof(s16));
         chainValues = pChainData->spaceIndices;
         for(j = 0; j < (s16) pChainData->len; j++) {
               *chainValues++ = *pDataStream++;
         }
      }

      DataClose(mbMasuFileData);
      Hu3DLayerHookSet(1, RenderSpaces);
      mbMasuDispF = 1;
   }
   return 0;
}

/* HuMemMemoryFree board temps */
void FreeBoardSpaces(void) {
   s32 i;
   ChainData *chainData;

   if (mbMasuFileData != NULL) {
      mbMasuFileData = NULL;
      mbMasuDispF = 0;

      // HuMemMemoryFree space data
      FreeTemp(mbMasuData);

      // HuMemMemoryFree both chain data
      for (i = 0, chainData = mbMasuLinkData; i < mbMasuLinkNum; i++, chainData++) {
         FreeTemp(chainData->spaceIndices);
      }
      FreeTemp(mbMasuLinkData);

      for (i = 0, chainData = mbMasuRandomLinkData; i < mbMasuRandomLinkNum; i++, chainData++) {
         FreeTemp(chainData->spaceIndices);
      }
      FreeTemp(mbMasuRandomLinkData);

      Hu3DLayerHookSet(1, NULL);
   }
}

BoardSpace* BoardSpaceGet(s16 index) {
   return &mbMasuData[index];
}

s16 GetAbsSpaceIndexFromChainSpaceIndex(u16 chainIndex, u16 spaceIndex) {
   return mbMasuRandomLinkData[chainIndex].spaceIndices[spaceIndex];
}

s16 BoardGetChainLength(u16 chainIndex) {
   return mbMasuRandomLinkData[chainIndex].len;
}

s16 GetChainSpaceIndexFromAbsSpaceIndex(s16 absIndex, s32 chainIndex) {
   s32 i;
   for (i = 0; i < BoardGetChainLength(chainIndex); i++) {
      if (GetAbsSpaceIndexFromChainSpaceIndex(chainIndex, i) == absIndex) {
         return i;
      }
   }
   return SPACE_INDEX_INVALID;
}

s16 BoardGetRandomSpaceTypeInChain(u16 type, u16 chainIndex) {
   u8 randByte;
   s32 i;
   BoardSpace *space;
   s32 chainLen;

   chainLen = BoardGetChainLength(chainIndex);
   randByte = (rand8() % 30) + 1;

   i = 0;
   while (TRUE) {
      s16 absIndex = GetAbsSpaceIndexFromChainSpaceIndex(chainIndex, i);
      space = BoardSpaceGet(absIndex);

      // Get Nth space in chain of type
      if ((mbMasuTypeBitTbl[space->spaceType & 0xf] & type) != 0)
         if (--randByte == 0) {
            break;
      }
      // Wrap around
      if (++i >= chainLen) {
         i = 0;
      }
   }

   return i;
}

s16 BoardGetRandomSpaceOfType(u16 type) {
   u8 randByte;
   s32 i;
   BoardSpace *space;

   randByte = rand8() % spaceCnt;

   i = 0;
   while (TRUE) {
      space = BoardSpaceGet(i);
      // Get Nth space that matches type
      if ((mbMasuTypeBitTbl[space->spaceType & 0xf] & type) != 0)
         if (--randByte == 0) {
            break;
      }
      // Wrap around
      if (++i >= spaceCnt) {
         i = 0;
      }
   }

   return i;
}


void BoardSpaceTypeSet(s16 spaceIndex, u8 spaceType) {
   BoardSpace *space;

   space = BoardSpaceGet(spaceIndex);
   space->spaceType = spaceType;
}

/* Change spaces of old type to new type on a given chain */
void BoardSetSpaceTypeInChain(u16 chainIndex, u16 oldType, u8 newType) {
   s32 chainLen;
   s16 absIndex;
   BoardSpace *space;
   s32 i;

   chainLen = BoardGetChainLength(chainIndex);
   for (i = 0; i < chainLen; i++) {
      absIndex = GetAbsSpaceIndexFromChainSpaceIndex(chainIndex, i);
      space = BoardSpaceGet(absIndex);
      if (space->spaceType == oldType) {
         space->spaceType = newType;
      }
   }
}

/* Space process */
void BoardSpaceStepAnim(void) {
   Process *process;
   BoardSpace *space;
   f32 fval;

   process = HuPrcCurrentGet();
   space = BoardSpaceGet((s32)process->user_data);

   fval = 1.4f;
   if (mbMasuFileData != NULL) {
      do {
         HuPrcVSleep();
         fval -= 0.05f;
         if (fval <= 1.0f) {
            fval = 1.0f;
         }

         space->sx = fval;
         space->sz = fval;
      }
      while (!(fval <= 1.0f) && mbMasuFileData != NULL);
   }

   EndProcess(NULL);
}

/* Init Space Process. */
void SetSpaceStepAnim(s16 spaceIndex) {
   Process *process;
   process = omAddPrcObj(BoardSpaceStepAnim, 0xEF00, 0, 0);
   process->user_data = (void *)(s32)spaceIndex;
}

/* Space process */
void SpaceDisappearAnim(void) {
   Process *process;
   BoardSpace *space;
   f32 fval;

   process = HuPrcCurrentGet();
   space = BoardSpaceGet((s32)process->user_data);

   fval = 1.0f;
   if (mbMasuFileData != NULL) {
      do {
         HuPrcVSleep();
         fval -= 0.1f;
         if (fval <= 0.0f) {
            fval = 0.0f;
         }

         space->sx = fval;
         space->sz = fval;
      }
      while (!(fval <= 0.0f) && mbMasuFileData != NULL);
   }

    EndProcess(NULL);
}

/* Init Space Process. */
void SetSpaceDisappearAnim(s16 spaceIndex) {
   Process *process;
   process = omAddPrcObj(SpaceDisappearAnim, 0xEF00, 0, 0);
   process->user_data = (void *)(s32)spaceIndex;
}

/* Space process */
void SpaceSpawnAnim(void) {
   Process *process;
   BoardSpace *space;
   f32 fval;

   process = HuPrcCurrentGet();
   space = BoardSpaceGet((s32)process->user_data);

   fval = 0.0f;
   if (mbMasuFileData != NULL) {
      do {
         HuPrcVSleep();

         fval += 0.1f;
         if (fval >= 1.0f) {
            fval = 1.0f;
         }

         space->sx = fval;
         space->sz = fval;
      } while (!(fval >= 1.0f) && mbMasuFileData != NULL);
   }

   EndProcess(NULL);
}

/* Init Space process. */
void SetSpaceSpawnAnim(s16 spaceIndex) {
   Process *process;
   process = omAddPrcObj(SpaceSpawnAnim, 0xEF00, 0, 0);
   process->user_data = (void *)(s32)spaceIndex;
}

void SetSpaceEventList(s16 index, EventListEntry *eventList) {
   BoardSpace *space;

   /* Event index. */
   switch (index) {
   case EVENT_INDEX_NEWTURN:
      mbMasuEventList2 = eventList;
      return;
   case EVENT_INDEX_UNUSED:
      mbMasuEventList3 = eventList;
      return;
   case EVENT_INDEX_PLAYERTURN:
      mbMasuEventList4 = eventList;
      return;
   case EVENT_INDEX_PLAYERDICE:
      mbMasuEventList5 = eventList;
      return;
   }

   /* Default is event from space index. */
   space = BoardSpaceGet(index);
   space->eventList = eventList;
}

void EventTableHydrate(EventTableEntry *table) {
   while (table->spaceIndex != -1) {
      SetSpaceEventList(table->spaceIndex, table->eventList);
      table++;
   }
}

s32 ExecuteEventForSpace(s16 index, s16 activationType) {
   EventListEntry *eventList;
   s16 currSpaceIndex;
   s32 ret;

   /* Event index. */
   switch (index) {
      case EVENT_INDEX_NEWTURN:
         eventList = mbMasuEventList2;
         break;
      case EVENT_INDEX_UNUSED:
         eventList = mbMasuEventList3;
         break;
      case EVENT_INDEX_PLAYERTURN:
         eventList = mbMasuEventList4;
         break;
      case EVENT_INDEX_PLAYERDICE:
         eventList = mbMasuEventList5;
         break;
      default:
         /* Default is event from space index. */
         eventList = BoardSpaceGet(index)->eventList;
         break;
   }

   ret = 0;
   currSpaceIndex = GetCurrentSpaceIndex();
   SetCurrentSpaceIndex(index);

   if (eventList != NULL) {
      while (eventList->activationType != 0) {
         if (eventList->activationType == activationType) {
            mbMasuEventResultCur = 0;

            switch (eventList->executionType) {
               case 1:
                  eventList->eventFunc();
                  break;
               case 2:
                  {
                     Process *currProcess = HuPrcCurrentGet();
                     Process *spaceProcess = omAddPrcObj(eventList->eventFunc, 0x4800, 0, 0);
                     HuPrcChildLink(currProcess, spaceProcess);
                     HuPrcChildWatch();
                  }
                  break;
            }

            ret = ret | mbMasuEventResultCur;
         }
         eventList++;
      }
   }
   SetCurrentSpaceIndex(currSpaceIndex);
   return ret;
}

/* Set space event global return flags. */
void SetEventReturnFlag(s32 flags) {
   mbMasuEventResultCur = flags;
}

void SetCurrentSpaceIndex(s16 spaceIndex) {
   GwSystem.curSpaceIndex = spaceIndex;
}

s16 GetCurrentSpaceIndex(void) {
   return GwSystem.curSpaceIndex;
}

/* Pick random chance time space. */
s16 GetRandomChanceSpace(void) {
   return BoardGetRandomSpaceOfType(SPACE_TYPE_CHANCE);
}