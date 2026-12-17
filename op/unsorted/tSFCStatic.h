//	tSFCStatic.h: tSFCStatic, a static text of the game's panels.
// Evidence:  class (RTTI: type descriptor named tSFCStatic; vftable 0x007a5180, and 0x007a5174 for
// the tVisNotifiee part at +0x70: its destructor 0x004cc17e stores both; original file unknown)

#ifndef tSFCStatic_h
#define tSFCStatic_h 1

#include "unsorted/tVisStateObject.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee

// The destructor (0x004cc17e) frees the block at +0xa0 when it is set, calls slot 11 of the
// object at +0xb0 and clears the pointer, destroys the tVisNotifiee part at +0x70, and runs
// tVisObject's (tVisStateObject, its RTTI base, declares none). tHKEntry's destructor (0x004ccc7d) jumps to it.
class tSFCStatic : public tVisStateObject, public tVisNotifiee
{
public:
	tSFCStatic();	// 0x004cc0a5
	virtual ~tSFCStatic();
	// 0x004cc212: tObjBase's slot 7, the draw inside the area given.
	virtual void vfunction8( const tRect *area );
	// HYPOTHESIS: vfunction24 sets the static's text, as 0x004c3a36 calls it.
	virtual void vfunction22();
	virtual void *vfunction23();
	virtual void vfunction24(const tString &s);
	// HYPOTHESIS: slots 37 to 42 (+0x90 to +0xa4); declared so that slot 43 (+0xa8) has its place.
	// tVisObject declares vfunction37 non-virtual; its vftable holds it at slot 37.
	virtual void vfunction37( tAsset *asset );
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41();
	virtual void vfunction42();
	// HYPOTHESIS: returns the static's text: tHKEntry's notification (0x004cccba) hands it to slot 24.
	virtual tString vfunction43();

	// +0x70: the tVisNotifiee part.
	void *field_a0;	// HYPOTHESIS: a block the destructor frees
	int field_a4;
	int field_a8;
	int field_ac;
	tObjBase *field_b0;	// HYPOTHESIS: an object the destructor releases through slot 11
	unsigned char field_b4[ 0xbc - 0xb4 ];	// HYPOTHESIS: not read by the functions seen
};

// The size: 0x004ccb62 allocates 0xbc bytes for one and runs the constructor (0x004cc0a5).
// tHKEntry (0x004ccd50) reads a flag at +0xbc, past the members above.
typedef char tSFCStatic_size_is_0xbc[ sizeof( tSFCStatic ) == 0xbc ? 1 : -1 ];

#endif	// tSFCStatic_h
