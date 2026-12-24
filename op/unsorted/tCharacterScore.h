//	tCharacterScore.h: tCharacterScore, a character's score as the database streams it.
// Evidence:  class (RTTI .?AVtCharacterScore@@, base nDataStore::tStreamable, vtable 0x007b0a44;
//            original file unknown)

#ifndef tCharacterScore_h
#define tCharacterScore_h 1

#include <vector>
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

// Layout from the copy constructor (0x0053e53d), which copies tStreamable's members, the long
// at +0xc and the nDatabase::tID at +0x10 (its vtable stored there), and from StreamOut and
// StreamIn (0x0053c5bf, 0x0053c5da), which stream the long and then the ID.
// The destructor 0x0053e59f (which the deleting destructor 0x0053e583 calls) stores no vtable:
// it is the compiler's own, so the class declares none.
class tCharacterScore : public nDataStore::tStreamable
{
public:
	// Inlined in the vector reader 0x00540df8, which leaves m_0c unset.
	tCharacterScore() {}
	tCharacterScore( const tCharacterScore& other );
	// 0x0053e510; the vector assignment (0x0053e336) calls it out of line.
	tCharacterScore& operator=( const tCharacterScore& other );

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	long			m_0c;
	nDatabase::tID	m_10;
};

typedef char tCharacterScore_size_is_0x20[sizeof(tCharacterScore) == 0x20 ? 1 : -1];

// Defined in unsorted/fn_0053E000.cpp (0x0053e336).
template<>
std::vector< tCharacterScore >& std::vector< tCharacterScore >::operator=( const std::vector< tCharacterScore >& _X );

#endif	// tCharacterScore_h
