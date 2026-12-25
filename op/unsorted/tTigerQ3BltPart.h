//	tTigerQ3BltPart.h
//
//	The blit part of the 3D driver glue. Names from the exe's RTTI: tTigerQ3BltPart (vftable
//	0x007b7a08), its base tBltPart (vftable 0x007b79cc) and tPart.
//
#if !defined( tTigerQ3BltPart_h )
#define tTigerQ3BltPart_h

#include "Tiger/tpart.h"

// HYPOTHESIS: only the destructor is declared: it is inline, as the derived destructor 0x00673880
// stores this class's vftable and calls tPart's. The further virtuals are not declared yet.
class tBltPart : public tPart
{
public:
	virtual ~tBltPart();
};

// FUNCTION: STARFLEETOP 0x00673920
// FUNCTION: STARFLEETOP 0x00673910
inline tBltPart::~tBltPart()
{
}

// Layout from the constructor 0x006943d0. HYPOTHESIS: the types, and that the members before
// +0x24 are this class's and not the base's.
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

	char field_0c;
	char field_0d;
	char *field_10;	// the bits
	unsigned int field_14;	// HYPOTHESIS: the pitch in bytes
	unsigned int field_18;
	int field_1c;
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
