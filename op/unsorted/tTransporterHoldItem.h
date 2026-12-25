#ifndef TTRANSPORTERHOLDITEM_H
#define TTRANSPORTERHOLDITEM_H

#include "Common/DataStore/Streamable.h"

class fn_0050d6a0_Stream;

// 20 bytes: the tStreamable base (0x00456d81 calls its constructor and destructor around a local
// item) and two dwords. The assignment copies only those two. The copy constructor is the compiler's.
struct tTransporterHoldItem : public nDataStore::tStreamable
{
	tTransporterHoldItem() {}
	// HYPOTHESIS: the vector's reader (0x004528e4) stores zero in both members before the vftable,
	// as an initializer list does; the original may have one constructor with defaults.
	tTransporterHoldItem( int a, int b ) : m_0c( a ), m_10( b ) {}
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
	int m_0c;
	int m_10;
	tTransporterHoldItem& operator=( const tTransporterHoldItem& other );
	// HYPOTHESIS: virtual slot 2 in the exe (StreamOut); kept under its address until the units
	// that claim it take the base's name.
	void fn_00428417( nDataStore::tOutput& output );
	// HYPOTHESIS: virtual slot 3 in the exe (StreamIn); kept like slot 2.
	void fn_004282f8( fn_0050d6a0_Stream* stream );
};

// FUNCTION: STARFLEETOP 0x00447f3f
inline tTransporterHoldItem& tTransporterHoldItem::operator=( const tTransporterHoldItem& other )
{
	m_0c = other.m_0c;
	m_10 = other.m_10;
	return *this;
}

#include <vector>
#include "unsorted/tHexPoint.h"

// MATCH-ONLY: the linker shares the body at 0x0042b0af between this vector's destructor and the
// vector of tHexPoint's (both elements are 0x14 bytes with a virtual destructor), and it is claimed
// under tHexPoint's name; the cast calls it by that name.
typedef std::vector< tHexPoint > fn_0042b0af_type;
template<> inline std::vector< tTransporterHoldItem >::~vector()
{
	( (fn_0042b0af_type *)this )->fn_0042b0af_type::~fn_0042b0af_type();
}

#endif
