//	fn_0054340c_owner.h: the 0x160-byte element unsorted/fn_0053F000.cpp rebuilds the vector of,
//	shared with the units that call that vector's members.

#if !defined( fn_0054340c_owner_h )
#define fn_0054340c_owner_h

#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/Streamable.h"
#include <vector>
#include "unsorted/tServCharacter.h"

// HYPOTHESIS: the element type of the container below is not known; elements are
// 0x160 bytes with a vtable, a byte test at 0x0054340c and a virtual in slot 12.
// Slot 0 is the virtual destructor (0x0053f4ea calls it with 0). The names are placeholders.
// HYPOTHESIS: 0x0053fece streams each element as the tStreamable at 8, so the element has a
// polymorphic 8-byte primary base (vtable and one dword) and tStreamable as its second base.
class fn_0054340c_base
{
public:
	virtual ~fn_0054340c_base();

	long m_04;
};

class fn_0054340c_owner : public fn_0054340c_base, public nDataStore::tStreamable
{
public:
	// HYPOTHESIS: 0x0053ffd7 default-constructs an element through an out-of-line constructor
	// at 0x00541a72 called with one argument of 0; its type and default are guesses.
	fn_0054340c_owner( long p = 0 );
	virtual ~fn_0054340c_owner();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual const nDatabase::tID &vfunction12(); // HYPOTHESIS: the tID handed to 0x0042add2

	char fn_0054340c();
	fn_0054340c_owner &operator=( const fn_0054340c_owner &other );

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	char m_14[0x14c];
};

// MATCH-ONLY: the original's construct() for this element is the character's (0x005400ba).
// HYPOTHESIS: fn_0054340c_owner and tServCharacter are one class under two names.
namespace std { template<> inline void _Construct( fn_0054340c_owner* _P, const fn_0054340c_owner& _V )
{
	_Construct( (tServCharacter*)_P, (const tServCharacter&)_V );
} }

// Defined in unsorted/fn_00540000.cpp (0x005405fc).
template<> void std::vector< fn_0054340c_owner >::reserve( size_type _N );

// HYPOTHESIS: the member at 0x6c of the owner in unsorted/fn_0053F000.cpp is this compiler's
// std::vector of the elements above: its assign (0x0053f522), single erase (0x0053f546), range
// insert (0x0053faeb) and range erase (0x0053fd7e) are claimed there, and the stream operators at
// 0x0053fece and 0x0053ffd7 call them.
// MATCH-ONLY: the four are written out as this instance's explicit specializations, declared
// here before their first use so that the callers call them out of line.
template<> void std::vector< fn_0054340c_owner >::assign( const_iterator _F, const_iterator _L );
template<> std::vector< fn_0054340c_owner >::iterator std::vector< fn_0054340c_owner >::erase( iterator _P );
template<> void std::vector< fn_0054340c_owner >::insert( iterator _P, const_iterator _F, const_iterator _L );
template<> std::vector< fn_0054340c_owner >::iterator std::vector< fn_0054340c_owner >::erase( iterator _F, iterator _L );

#endif
