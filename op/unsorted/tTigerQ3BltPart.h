//	tTigerQ3BltPart.h
//
//	The blit part of the 3D driver glue. Names from the exe's RTTI: tTigerQ3BltPart (vftable
//	0x007b7a08), its base tBltPart (vftable 0x007b79cc) and tPart.
//
#if !defined( tTigerQ3BltPart_h )
#define tTigerQ3BltPart_h

#include "Tiger/tpart.h"

// HYPOTHESIS: of the virtuals only the destructor is declared: it is inline, as the derived destructor 0x00673880
// stores this class's vftable and calls tPart's. The further virtuals are not declared yet.
class tBltPart : public tPart
{
public:
	virtual ~tBltPart();
	GenAbstractBinding( tBltPart );
#ifdef TBLTPART_FURTHER_VIRTUALS	// MATCH-ONLY: seen by the unit of 0x00693a00 alone
	// HYPOTHESIS: slots 6 to 13 (vfunctionN is at offset 4 * (N - 1)). 0x00693a00 calls the last
	// three: 12 before the blits, 13 for each (0x006738f0 here, tTigerQ3BltPart's is 0x00694530) and
	// 14 after them. Pure here so that nothing is emitted; in the vftable only slot 6 is pure.
	virtual void vfunction7() = 0;
	virtual void vfunction8() = 0;
	virtual void vfunction9() = 0;
	virtual void vfunction10() = 0;
	virtual void vfunction11() = 0;
	virtual void vfunction12() = 0;
	virtual unsigned char vfunction13( int srcX, int srcY, int width, int height, int x, int y ) = 0;
	virtual void vfunction14() = 0;
#endif
#ifdef TBLTPART_FN_006738F0	// MATCH-ONLY: seen by the unit that defines it (unsorted/tBltPart.cpp)
	// HYPOTHESIS: slot 12 of the vftable, vfunction13 above, declared non-virtual; the argument types.
	unsigned char fn_006738f0( int, int, int, int, int, int );
#endif

	// 0x00693640 reads +0xd to +0x1c through this class. HYPOTHESIS: the types, and the inline
	// members, whose names are not known: it takes each value before the next part lookup.
	char get_field_0d() const { return field_0d; }
	char *get_field_10() const { return field_10; }
	unsigned int get_field_14() const { return field_14; }
	unsigned int get_field_18() const { return field_18; }
	int get_field_1c() const { return field_1c; }

	char field_0c;
	char field_0d;
	char *field_10;	// the bits
	unsigned int field_14;	// HYPOTHESIS: the pitch in bytes
	unsigned int field_18;	// the width
	int field_1c;	// the height
};

// FUNCTION: STARFLEETOP 0x00673920
// FUNCTION: STARFLEETOP 0x00673910
inline tBltPart::~tBltPart()
{
}

// Layout from the constructor 0x006943d0. HYPOTHESIS: the types, and that the members at
// +0x20 and +0x22 are this class's and not the base's.
class tTigerQ3BltPart : public tBltPart
{
public:
	tTigerQ3BltPart();
	virtual ~tTigerQ3BltPart();
	virtual iTruth mIsValid( void );
	virtual iTruth mIsReady( void );
	virtual void mActivate( void );
	virtual void mDeactivate( void );

	// HYPOTHESIS: slots 6, 7, 9 and 12 of the vftable 0x007b7a08, declared non-virtual here.
	unsigned char fn_00694430( int arg1, int arg2, unsigned int width, int height );
	void fn_00694490();
	unsigned char fn_00694500( int arg1 );
	unsigned char fn_00694530( int arg1, int arg2, int width, int height, int x, int y );

	short field_20;
	short field_22;
	int field_24[0x100];
	// HYPOTHESIS: the function 0x00694530 calls with a rectangle and +0x428.
	void (*field_424)( void *rect, int arg );
	int field_428;
	char *field_42c;
	int field_430;
};

// HYPOTHESIS: 0x434, the end of the last member; no allocation confirms it.
typedef char tTigerQ3BltPart_size_is_0x434[ sizeof( tTigerQ3BltPart ) == 0x434 ? 1 : -1 ];

#endif
