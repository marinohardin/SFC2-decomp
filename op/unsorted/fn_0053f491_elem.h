//	fn_0053f491_elem.h
//
#if !defined( fn_0053f491_elem_h )
#define fn_0053f491_elem_h

#include "Common/DataStore/Streamable.h"
#include <vector>
#include "unsorted/tMissionProfile.h"

// HYPOTHESIS: the element type of the container below is not known; elements are
// 0x74 bytes with a virtual destructor in slot 0, streamed out one by one as tStreamable
// by 0x0053fe75. The names are placeholders.
// HYPOTHESIS: the element is tMissionProfile; 0x0053ff43 default-constructs one through
// 0x0053d35e and destroys it through 0x0053d423, both known by that name.
class fn_0053f491_elem : public nDataStore::tStreamable
{
public:
	fn_0053f491_elem();
	virtual ~fn_0053f491_elem();
	fn_0053f491_elem( const fn_0053f491_elem &other );
	fn_0053f491_elem &operator=( const fn_0053f491_elem &other );

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	char m_0c[0x68];
};

// MATCH-ONLY: the original's construct() for this element is the mission profile's (0x0054008d).
// HYPOTHESIS: fn_0053f491_elem and tMissionProfile are one class under two names.
namespace std { template<> inline void _Construct( fn_0053f491_elem* _P, const fn_0053f491_elem& _V )
{
	_Construct( (tMissionProfile*)_P, (const tMissionProfile&)_V );
} }

// Defined in unsorted/fn_00540000.cpp (0x0054052b).
template<> void std::vector< fn_0053f491_elem >::reserve( size_type _N );

#endif
