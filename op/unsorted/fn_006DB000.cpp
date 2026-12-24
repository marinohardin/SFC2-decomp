// Unit:      unsorted/fn_006DB000.cpp
// Functions: 0x006db040 to 0x006dbff0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <list>

// HYPOTHESIS: the element's destructor is 0x006d56b0, as in unsorted/fn_006DD000.cpp.
class tElement_006d56b0
{
public:
	~tElement_006d56b0();
};

// HYPOTHESIS: an object holding one std::list, destroyed as 0x006e3640 is.
class tObject_006dbbe0
{
public:
	~tObject_006dbbe0();

	std::list<tElement_006d56b0> mList;
};

// FUNCTION: STARFLEETOP 0x006dbbe0
tObject_006dbbe0::~tObject_006dbbe0()
{
}

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does. Only the element's destructor (0x006d6200) is known.
class tElement_006d6200
{
public:
	~tElement_006d6200();
};

class tObject_006dbc70
{
public:
	std::list<tElement_006d6200>::iterator fn_006dbc70( std::list<tElement_006d6200>::iterator where );

	std::list<tElement_006d6200> mList;
};

// FUNCTION: STARFLEETOP 0x006dbc70
std::list<tElement_006d6200>::iterator tObject_006dbc70::fn_006dbc70( std::list<tElement_006d6200>::iterator where )
{
	mList.erase( where++ );
	return where;
}
