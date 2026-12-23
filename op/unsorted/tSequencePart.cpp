//	tSequencePart members that stand apart from tsequence.cpp; original file unknown.

#include "Tiger/tsequence.h"


// MATCH-ONLY: the SDK header defines this in the class; defined here to get the out-of-line copy.
// FUNCTION: STARFLEETOP 0x0066c220
void tSequencePart::mSetSeed(int32u newSeed)
{
	fSeed = newSeed;
	fPreviousResult = newSeed;
}
