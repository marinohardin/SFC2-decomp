// unsorted/tAudioPriorityManagerPart_0066BAE0.cpp: functions of the page at 0x0066b000.

#include "Tiger/taudiopriority.h"

// FUNCTION: STARFLEETOP 0x0066bae0
iTruth tAudioPriorityManagerPart::Test_tAudioPriorityManagerPart( void )
{
	try	{ tAudioPriorityManagerPart *test = tAudioPriorityManagerPart::Search_tAudioPriorityManagerPart(); }
	catch (tPartBindingException)	{ return	kFalse;	}
	return kTrue;
}
