#include "Tiger/tpart.h"

// MATCH-ONLY: the SDK header defines this inside the class; it is defined here so that the
// unit at this address emits the out-of-line copy.
// FUNCTION: STARFLEETOP 0x00673950
iTruth	tPart::mIsCommon( tPart* otherPart )
{
	return (otherPart==this);
}
