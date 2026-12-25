#include "unsorted/tSFCAppConnector.h"
#include "unsorted/fn_004bf6b9_owner.h"

// HYPOTHESIS: a byte that gates the class's functions; its meaning is not known.
extern unsigned char g_0092553c;

// HYPOTHESIS: the loop over the value objects has no body left in the release build.
// FUNCTION: STARFLEETOP 0x004cae77
// FUNCTION: STARFLEETOP 0x004cae98
tSFCAppConnector::~tSFCAppConnector()
{
	g_0092553c = 0xff;
	for( fn_00671710_tree::iterator it = m04.begin(); it != m04.end(); ++it )
		;
	( (fn_004cb90a_tree*)&m04 )->fn_004cb8f6();
	m40 = 0;
	m41 = 0;
	( (fn_004bf6b9_owner*)this )->fn_004cb12a();
}
