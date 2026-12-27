//	tObject_006d2b30.h: the owner of a list, shared by fn_006D2000.cpp and fn_006D0000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_006d2b30_h
#define tObject_006d2b30_h 1

#include <list>

#include "unsorted/tElement_006dbc40.h"

class tObject_006d2b30
{
public:
	std::list<tElement_006dbc40>::iterator fn_006d2b30( std::list<tElement_006dbc40>::iterator where );

	std::list<tElement_006dbc40> mList;
};

#endif	// tObject_006d2b30_h
