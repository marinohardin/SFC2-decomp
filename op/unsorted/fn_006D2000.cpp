//	fn_006D2000.cpp
//
//	Functions at 0x006d2110 to 0x006d2e00 whose original unit is not known yet.
//
#include <list>

#include "unsorted/sfcstreams.h"

// FUNCTION: STARFLEETOP 0x006d2800
int tSFCStream::mGetVersionNumber()
{
	return fVersionNumber;
}

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does. Only the element's destructor (0x006dbc40) is known.
class tElement_006dbc40
{
public:
	~tElement_006dbc40();
};

class tObject_006d2b30
{
public:
	std::list<tElement_006dbc40>::iterator fn_006d2b30( std::list<tElement_006dbc40>::iterator where );

	std::list<tElement_006dbc40> mList;
};

// FUNCTION: STARFLEETOP 0x006d2b30
std::list<tElement_006dbc40>::iterator tObject_006d2b30::fn_006d2b30( std::list<tElement_006dbc40>::iterator where )
{
	mList.erase( where++ );
	return where;
}
