//	unsorted/fn_005bbfb1_owner.h
//
//	The function of this class is in unsorted/fn_005BB000.cpp.

#if !defined( fn_005bbfb1_owner_h )
#define fn_005bbfb1_owner_h

#include <map>

// HYPOTHESIS: the owner is unknown; it is a map of 4-byte types, or holds one at +0x0, and this
// member has the body of the map's operator[] with the insert left out of line.
class fn_005bbfb1_owner
{
public:
	long& fn_005bbfb1( const int& key );

	std::map<int, long>	m_00;
};

#endif
