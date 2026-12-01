#include "common.h"
#include "field/fldChara.h"
#include "field/fldCmdWavFadeSet.h"

void fldCmd_WAVFADSET_t2(s32 a1, u8 *a2)
{
  fldCmdWAVFADSETtProc();
  *a2 = 3;
}

void fldCmd_CHARA8(s32 *a1, u8 *a2)
{
  fldDrawObjsWork_t *CharaObj;

  CharaObj = fldFindCharaObj(*a1);
  fldCmdCHARAProc((fldObjTurnDirWork_t *)CharaObj, a1[1]);
  *a2 = 3;
}
