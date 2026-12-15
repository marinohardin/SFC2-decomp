#include "unsorted/tVisObject.h"
#include "Tiger/tstring.h"

class tQuickTipMgr_SFC;

// HYPOTHESIS: layout from the constructor (0x004c765f): a string at +0x64, a word at +0x8c
// and the owning manager at +0x90.
class tQuickTipText : public tVisObject
{
public:
	tQuickTipText( tQuickTipMgr_SFC *owner );
	tString field_64;
	int field_8c;
	tQuickTipMgr_SFC *field_90;
};

// FUNCTION: STARFLEETOP 0x004c765f
tQuickTipText::tQuickTipText( tQuickTipMgr_SFC *owner )
{
	field_8c = 0;
	field_90 = owner;
}
