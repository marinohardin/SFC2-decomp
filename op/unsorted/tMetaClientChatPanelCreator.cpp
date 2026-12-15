#include "unsorted/tMetaClientChatPanelCreator.h"


// FUNCTION: STARFLEETOP 0x005fc84e
tMetaClientChatPanelCreator::tMetaClientChatPanelCreator()
	: tMetaClientCreator("MetaClientChatPanel")
{
}

// FUNCTION: STARFLEETOP 0x005fc8bb
// FUNCTION: STARFLEETOP 0x005fc8d7
tMetaClientChatPanelCreator::~tMetaClientChatPanelCreator()
{
}

// HYPOTHESIS: the original returns the new object (a null-checked result is left in eax); the
// base declares the slot as void, so it is discarded here.
// FUNCTION: STARFLEETOP 0x005fc8e2
void tMetaClientChatPanelCreator::vfunction3()
{
	new tMetaClientChatPanel;
}
