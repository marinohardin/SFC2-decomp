//	tObject_006dbc70.h: the list of byte blocks by number that unsorted/fn_006D5000.cpp reads and
//	unsorted/fn_006D6000.cpp writes, and the member that erases one entry (unsorted/fn_006DB000.cpp).
// Evidence:  calls (original names and file unknown)

#ifndef tObject_006dbc70_h
#define tObject_006dbc70_h 1

#include <list>

class tObject_006e15b0;

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does. The element is a number and a counted byte block; its destructor is
// 0x006d6200.
class tElement_006d6200
{
public:
	~tElement_006d6200();

	unsigned long field_0;
	tObject_006e15b0* field_4;
};

class tObject_006dbc70
{
public:
	std::list<tElement_006d6200>::iterator fn_006dbc70( std::list<tElement_006d6200>::iterator where );

	std::list<tElement_006d6200> mList;
};

#endif	// tObject_006dbc70_h
