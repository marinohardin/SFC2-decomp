#include "unsorted/tMetaClientNewsCtlrC.h"

// FUNCTION: STARFLEETOP 0x005ddfea
tMetaClientNewsCtlrC::tSubscription::tSubscription( tMenuItem::eType type, void* param_2, const char* label, void* param_4 ) :
	tMenuItem( type, label ),
	fParam0c( param_2 ),
	fParam10( param_4 )
{
}
