// Unit:      unsorted/fn_00582000.cpp
// Functions: 0x005828d0 to 0x005829f3, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/fn_00586198_owner.h"
#include "unsorted/fn_005cf073_owner.h"
#include <algorithm>
#include <vector>

// HYPOTHESIS: an entry of 0x18 bytes, of which only the bit number at +0x0c is used.
struct fn_005828d0_entry
{
	char	m00[0x0c];
	int		m0c_bit;
	char	m10[0x08];
};

struct fn_005828d0_record
{
	char	m00[0x10];
	std::vector< fn_005828d0_entry >	m10_entries;
};

// HYPOTHESIS: the class of 0x0057a272, which hands out a record.
class fn_0057a272_owner
{
public:
	void fn_0057a272( fn_005828d0_record** record );
};

class fn_005828d0_object
{
public:
	unsigned int fn_005828d0();

	char	m00[0x10];
	fn_0057a272_owner*	m10;
};

// HYPOTHESIS: an optex followed by the value it guards; the class is not known.
class fn_00582908_object
{
public:
	bool fn_00582908();

	tOptex	m00;
	int		m14;
};

// FUNCTION: STARFLEETOP 0x005828d0
unsigned int fn_005828d0_object::fn_005828d0()
{
	unsigned int mask = 0;
	fn_005828d0_record* record;
	m10->fn_0057a272( &record );
	for( std::vector< fn_005828d0_entry >::iterator i = record->m10_entries.begin(); i != record->m10_entries.end(); ++i )
		mask |= 1 << i->m0c_bit;
	return mask;
}

// FUNCTION: STARFLEETOP 0x00582908
bool fn_00582908_object::fn_00582908()
{
	m00.Enter();
	bool result = false;
	if( m14 != 0 )
		result = true;
	m00.Leave();
	return result;
}

// The library's random_shuffle helper (<algorithm>) over one-byte elements.
// HYPOTHESIS: the element is taken to be char; no caller shows its type.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x00582926
template<> void _Random_shuffle( char* _F, char* _L, int* )
{
	const int _RBITS = 15;
	const int _RMAX = (1U << _RBITS) - 1;
	char* _Next = _F;
	for (unsigned long _X = 2; ++_Next != _L; ++_X)
	{
		unsigned long _Rm = _RMAX;
		unsigned long _Rn = rand() & _RMAX;
		for (; _Rm < _X && _Rm != ~0UL; _Rm = _Rm << _RBITS | _RMAX)
			_Rn = _Rn << _RBITS | _RMAX;
		iter_swap(_Next, _F + int(_Rn % _X));
	}
}
};

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005829c3
void fn_005829c3()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005829cf
void fn_005829cf()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005829db
void fn_005829db()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005829e7
fn_00586198_other::fn_00586198_other()
{
	((fn_005cf073_owner *)this)->fn_005cf073();
}
