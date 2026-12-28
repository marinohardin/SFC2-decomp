//	tSequencePart members that stand apart from tsequence.cpp; original file unknown.

#define TSEQUENCEPART_OWN_UNIT	// MATCH-ONLY: for 0x0066c230
#include "Tiger/tsequence.h"


// MATCH-ONLY: the SDK header defines this in the class; defined here to get the out-of-line copy.
// FUNCTION: STARFLEETOP 0x0066c220
void tSequencePart::mSetSeed(int32u newSeed)
{
	fSeed = newSeed;
	fPreviousResult = newSeed;
}

// MATCH-ONLY: never built; its destructor makes VC6 emit a vftable that needs mQuickGet's copy.
class fn_0066c230_use : public tSequencePart
{
public:
	virtual ~fn_0066c230_use();
	virtual int32u mGenerateNumber(void);
};

fn_0066c230_use::~fn_0066c230_use()
{
}
