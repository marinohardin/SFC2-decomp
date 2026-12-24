//	tCompressedPosition.h
//
//	Name from the exe's RTTI (.?AVtCompressedPosition@@). Constructor 0x00538ba5, destructor
//	0x00538bf6.
//
#if !defined( tCompressedPosition_h )
#define tCompressedPosition_h

#include "Common/BaseTypes.h"
#include "Common/DataStore/DataStorePre.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: a 4-byte value without a destructor, built by 0x00538c23 from the object ID a
// notify event carries and passed by reference to tCompressedPosition's constructor.
class fn_00538c23_class
{
public:
	fn_00538c23_class( int32u value );

	int32u field_00;
};

// 0x14 bytes on a tStreamable base: RTTI lists only tStreamable, 0x00538bf6 jumps to
// ~tStreamable, and the inline copies (0x0059eb2f, 0x0059f653) store tStreamable's vftable and
// then this class's.
class tCompressedPosition : public nDataStore::tStreamable
{
public:
	// HYPOTHESIS: 0x00538b65, from the two coordinates; 0x005a0129 passes -1 twice.
	tCompressedPosition( int x, int y );
	tCompressedPosition( const fn_00538c23_class& compressed );
	// HYPOTHESIS: the two coordinates; 0x00538b65, which the requests call with -1, -1.
	tCompressedPosition( long x, long y );
	virtual ~tCompressedPosition();
	// HYPOTHESIS: vtable slot 1, tStreamable's StreamOut (the exe's vtable 0x007b084c shares
	// the body 0x0054e0af with tHexPoint's).
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	// HYPOTHESIS: vtable slot 2, tStreamable's StreamIn.
	virtual void StreamIn( nDataStore::tInput& input );
	// HYPOTHESIS: reads the two coordinates from the stream; the exe's vtable names it.
	void fn_005b6a41( nDataStore::tInput& input );
	// HYPOTHESIS: the coordinate getters 0x005e009a calls on this class; tHexPoint has them too.
	// MATCH-ONLY: they are named on tHexPoint, whose symbols the calls must name.
	long fn_0055f269() const { return reinterpret_cast<const tHexPoint*>( this )->fn_0055f269(); }
	long fn_005e8f21() const { return reinterpret_cast<const tHexPoint*>( this )->fn_005e8f21(); }

	// HYPOTHESIS: the two coordinates, as in tHexPoint.
	int m_0c;
	int m_10;
};

#endif
