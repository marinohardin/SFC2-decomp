//	tHexPoint.h: tHexPoint, a 0x14-byte map position.
// Evidence:  class name from the exe's RTTI (.?AVtHexPoint@@) and its assert text "location != tHexPoint( -1, -1 )"; original file unknown

#ifndef tHexPoint_h
#define tHexPoint_h 1
#include <vector>
#include "Common/DataStore/Streamable.h"
// tHexPoint is 0x14 bytes on a tStreamable base: RTTI lists nDataStore::tStreamable as its base,
// its constructors call tStreamable's (0x006f8eb0), 0x005b6a36 jumps to ~tStreamable, and vtable
// 0x007b4230 slots 1 and 2 (StreamOut, StreamIn) hold bodies the exe shares with other classes.
// HYPOTHESIS: the constructor at 0x005b6a12 stores its two arguments at +0xc and +0x10.
class tHexPoint : public nDataStore::tStreamable {
public:
	tHexPoint();
	// HYPOTHESIS: the two coordinates; their types are not known.
	tHexPoint(int x, int y);
	// HYPOTHESIS: 0x005b6973 is the copy constructor (0x005bc50f passes the source).
	tHexPoint(const tHexPoint &other);
	// The exe's vtable 0x007b4230 holds the scalar deleting destructor in slot 0, and the vector
	// of these destroys each element through it (0x0053a83f).
	virtual ~tHexPoint();
	tHexPoint &operator=(const tHexPoint &other);
	// HYPOTHESIS: 0x005b69d7, called by 0x00543a20 before it stores a new point.
	bool operator!=(const tHexPoint &other) const;
	// HYPOTHESIS: 0x005b8a41 compares a character's point with ( -1, -1 ) through it.
	// HYPOTHESIS: 0x005b69e9, true when the two points are the same (0x005e63bd).
	bool fn_005b69e9(const tHexPoint &other) const;
	// HYPOTHESIS: sets the two coordinates (tMetaMapHex's StreamIn, old version).
	bool fn_005b6b62(int x, int y);
	// HYPOTHESIS: each sets one coordinate, the first and the second (0x005e7778).
	bool fn_005b6b75(int x);
	bool fn_005b6b81(int y);
	// HYPOTHESIS: a member taking two arguments, both passed as 0 by 0x00543445,
	// which returns its result as tServCharacter's bool.
	bool fn_005b6a5c(int a, int b);
	// HYPOTHESIS: taken to be this class's: it reads the two coordinates of both points.
	bool fn_005b6a8b( const tHexPoint& point, int width, int height, int range );
	// HYPOTHESIS: two numbers that tMetaMapHex's and tBattles's SQLFillInsertStream write and
	// tAsyncDatabaseSingle::vfunction13 matches against a hex; the stream takes them as long.
	long fn_0055f269() const;
	long fn_005e8f21() const;
	virtual void StreamOut(nDataStore::tOutput &output) const;
	virtual void StreamIn(nDataStore::tInput &input);
	int m_0c;
	int m_10;
};

// Written out in unsorted/fn_0042B000.cpp (0x0042b0af).
template<>
std::vector< tHexPoint >::~vector();
// Written out in unsorted/fn_005A9544.cpp (0x005a9959).
template<>
std::vector< tHexPoint >& std::vector< tHexPoint >::operator=( const std::vector< tHexPoint >& _X );

// Its push_back (0x0042b0e4).
#include "unsorted/fn_0042c10c_Vector.h"

#endif
