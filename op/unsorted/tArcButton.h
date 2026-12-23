//	tArcButton.h: tArcButton, the image button that shows a weapon's arc.
// Evidence:  class (RTTI: type descriptor 0x00854a28, vftable 0x007a4494; original file unknown)

#ifndef tArcButton_h
#define tArcButton_h 1

#include "unsorted/tVarImageBtn.h"

// HYPOTHESIS: a tVarImageBtn with no slot of its own: its vftable has room for the same 50 slots.
// Only what the cast in 0x004d6501 needs is declared.
class tArcButton : public tVarImageBtn
{
};

#endif	// tArcButton_h
