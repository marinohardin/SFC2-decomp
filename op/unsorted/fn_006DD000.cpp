// Unit:      unsorted/fn_006DD000.cpp
// Functions: 0x006dd3b0 to 0x006ddee0, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <list>

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does. Only the element's destructor (0x006d56b0) is known.
class tElement_006d56b0
{
public:
	~tElement_006d56b0();
};

class tObject_006dd8c0
{
public:
	std::list<tElement_006d56b0>::iterator fn_006dd8c0( std::list<tElement_006d56b0>::iterator where );

	std::list<tElement_006d56b0> mList;
};

// FUNCTION: STARFLEETOP 0x006dd8c0
std::list<tElement_006d56b0>::iterator tObject_006dd8c0::fn_006dd8c0( std::list<tElement_006d56b0>::iterator where )
{
	mList.erase( where++ );
	return where;
}
