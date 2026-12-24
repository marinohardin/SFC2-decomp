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

	char field_0c;
	char field_0d;
	int field_10[4];
	short field_20;
	short field_22;
	int field_24[0x100];
	int field_424[4];
};

// HYPOTHESIS: 0x434, the end of the last member; no allocation confirms it.
typedef char tTigerQ3BltPart_size_is_0x434[ sizeof( tTigerQ3BltPart ) == 0x434 ? 1 : -1 ];

#endif
