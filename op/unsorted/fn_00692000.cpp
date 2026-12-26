// Unit:      unsorted/fn_00692000.cpp
// Functions: 0x006920a0 to 0x00692ff0, 20 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006926e0_owner
{
public:
	void body_006926e0(int a1, int a2, int a3, int a4);

	char	pad00[0x98];
	int	m_98;
	char	pad9c[0x4];
	int	m_a0;
};

inline void fn_006926e0_owner::body_006926e0(int a1, int a2, int a3, int a4)
{
	m_98 = a2;
	m_a0 = a4;
}

#include "unsorted/fn_0068ff60_Root.h"

// FUNCTION: STARFLEETOP 0x006926e0
void fn_0068ff60_Root::fn_006926e0( tDir dir )
{
	((fn_006926e0_owner *)this)->body_006926e0(((int *)&dir)[0], ((int *)&dir)[1], ((int *)&dir)[2], ((int *)&dir)[3]);
}

#include <memory>

// HYPOTHESIS: the library vector's _Ucopy and _Ufill for an 8-byte element of two words; the
// element type and the owning class are not known.
struct fn_00692720_vector
{
	struct entry
	{
		int	f_00;
		int	f_04;
	};

	entry *fn_00692720( const entry *first, const entry *last, entry *dest );
	void fn_00692760( entry *dest, unsigned int count, const entry &value );
};

// FUNCTION: STARFLEETOP 0x00692720
fn_00692720_vector::entry *fn_00692720_vector::fn_00692720( const entry *first, const entry *last, entry *dest )
{
	for( ; first != last; ++dest, ++first )
		std::_Construct( dest, *first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00692760
void fn_00692720_vector::fn_00692760( entry *dest, unsigned int count, const entry &value )
{
	for( ; 0 < count; --count, ++dest )
		std::_Construct( dest, value );
}

// HYPOTHESIS: the name of the argument; the body only shows that its top byte is cleared.
// FUNCTION: STARFLEETOP 0x00692e40
unsigned int fn_00692e40( unsigned int value )
{
	return value & 0xffffff;
}

#include "Tiger/tstring.h"

// HYPOTHESIS: unclaimed callee; the parameter types follow what is passed to it here.
void fn_00693020( char *a, char *b, int c );

// FUNCTION: STARFLEETOP 0x00692ff0
void fn_00692ff0( tString &a, tString &b, int c )
{
	fn_00693020( a.mOSString(), b.mOSString(), c );
}
