// <new> declares operator delete throw(), so the destructor needs no exception frame.
#include <new>

#include "unsorted/ParseSFCSoundTable.h"

// FUNCTION: STARFLEETOP 0x0050e1d7
// FUNCTION: STARFLEETOP 0x0050e1f3
ParseTabData::StringNode::~StringNode()
{
	if ( field_0014 )
		delete [] field_0014;
	field_0014 = 0;
}
