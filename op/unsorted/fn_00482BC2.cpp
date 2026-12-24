// Unit:      unsorted/fn_00482BC2.cpp
// Functions: 0x00482bc2 to 0x00482fd6, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include "Tiger/tstring.h"
#include "unsorted/tConnector.h"
#include "unsorted/tValueI.h"

class tEventAction;

// Defined in unsorted/fn_00483000.cpp (0x004832eb).
template<> tEventAction * & std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::operator[]( const tString & _Kv );

// HYPOTHESIS: a connector with two sets of three values; its original class is not known.
class fn_00482bc2_object : public tConnector
{
public:
	void fn_00482bc2();

	tValueI<tString> field_28[3];
	tValueI<tString> field_e8[3];
};

// HYPOTHESIS: two tables of three value names.
extern const char *g_0084abe0[3];
extern const char *g_0084abec[3];

// FUNCTION: STARFLEETOP 0x00482bc2
void fn_00482bc2_object::fn_00482bc2()
{
	for (int i = 0; i < 3; i++)
	{
		fn_00482c00( &field_28[i], g_0084abe0[i] );
		fn_00482c00( &field_e8[i], g_0084abec[i] );
	}
}

// HYPOTHESIS: the container at +0x4 is a map from names to values; its code is folded with the
// map of tEventAction pointers, whose operator[] the call names.
// FUNCTION: STARFLEETOP 0x00482c00
void tConnector::fn_00482c00( tValueBase *aValue, const char *aName )
{
	tString name( aName );
	(*(std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > > *)m04)[name] = (tEventAction *)aValue;
}
