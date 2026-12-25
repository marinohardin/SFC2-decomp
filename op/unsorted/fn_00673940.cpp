#include "Tiger/tpart.h"
#include "unsorted/tUIStage.h"

// MATCH-ONLY: the SDK header defines this inside the class; it is defined here so that the
// unit at this address emits the out-of-line copy.
// FUNCTION: STARFLEETOP 0x00673950
iTruth	tPart::mIsCommon( tPart* otherPart )
{
	return (otherPart==this);
}

// FUNCTION: STARFLEETOP 0x00673aa0
bool tMainStage::fn_00673aa0( c_tListBox_Base_Event *event )
{
	if ( m534 && field_480 && field_484 && event->field_00 >= 1 && event->field_00 <= 7 )
		return true;
	return tStageBase::vfunction31( event );
}
