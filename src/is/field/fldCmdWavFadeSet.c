#include "common.h"
#include "field/fldChara.h"
#include "field/fldCmdWavFadeSet.h"

void fldCmd_WAVFADSET_t2(s32 a1, u8 *a2)
{
  fldCmdWAVFADSETtProc();
  *a2 = 3;
}

INCLUDE_ASM(fldCmd_CHARA8);
