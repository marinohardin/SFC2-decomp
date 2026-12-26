//	tLyranBaseRedicle.h: tLyranBaseRedicle, the base of the two Lyran reticles.
// Evidence:  class (RTTI: base tTargetRedicle; no vftable of its own in the exe; original file unknown)

#ifndef tLyranBaseRedicle_h
#define tLyranBaseRedicle_h 1

#include "unsorted/tTargetRedicle.h"

// HYPOTHESIS: adds nothing; the vftables of tLyranRedicle and tLyranOutlinedRedicle have one slot.
class tLyranBaseRedicle : public tTargetRedicle
{
};

#endif	// tLyranBaseRedicle_h
