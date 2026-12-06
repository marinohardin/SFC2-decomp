#include "unsorted/tMetaClientChatPanelCreator.h"

// The constructor is at 0x005fc090; the 0xfc size is the operator new argument below. The members
// and bases are not recovered.
class tMetaClientChatPanel
{
public:
	tMetaClientChatPanel();

	char	pad00[0xfc];
};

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
