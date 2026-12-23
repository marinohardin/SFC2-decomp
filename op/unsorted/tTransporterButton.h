//	tTransporterButton.h: tTransporterButton, an image button of the transporter panel.
// Evidence:  class (RTTI: type descriptor 0x0084e4c8, vftable 0x007a61c4; original file unknown)

#ifndef tTransporterButton_h
#define tTransporterButton_h 1

#include "unsorted/tVarImageBtn.h"

// HYPOTHESIS: a tVarImageBtn, as tShuttleButton is: tTransporterPanel's constructor (0x004931c2)
// casts it from one. Its override 0x004d6e12 and its members are not recovered, so none is
// declared and the size is not known.
class tTransporterButton : public tVarImageBtn
{
};

#endif	// tTransporterButton_h
