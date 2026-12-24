//	MapCtlrS.h
//
//	tMapCtlrS, the map server's controller.
//
#if !defined( MapCtlrS_h )
#define MapCtlrS_h

#include <vector>
#include <string>
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the class of the member at tMapCtlrS +0x574; its name is not recovered, only the
// callee at 0x0054e4dc is known.
class fn_0054e4dc_Object
{
public:
	void fn_0054e4dc( unsigned long param_1 );
};

#include "unsorted/fn_005430ad_owner.h"

// HYPOTHESIS: the functions of this unit that lock +0x18 belong to tMapCtlrS (RTTI name, named
// after the file; its estimated size covers these offsets). Only the members used are declared.
class tMapCtlrS
{
public:
	// HYPOTHESIS: the parameter's type; 0x005b6f8a pops one.
	tMapCtlrS( void* param_1 );
	virtual ~tMapCtlrS();	// 0x005b72e8, vftable 0x007b4250
	tMapCtlrS* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: 0x005b8e01 uses the same object for the point, ID and move calls.
	void fn_005b8e01( fn_005430ad_owner& character );
	// HYPOTHESIS: both helpers take the ID and write a tHexPoint, returning a flag in AL.
	bool fn_005b919c( int id, tHexPoint& point );
	bool fn_005b8f68( int id, tHexPoint& point );
	void fn_005b9549( tMetaMapHex hex );
	void fn_005b9980( unsigned long param_1 );
	void fn_005b9f12( unsigned long param_1 );
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b9f5c();
	int fn_005baa25( const std::string& param_1 );
	char m_04[0x18 - 0x4];	// HYPOTHESIS: the constructor builds a tree at +0x4
	tOptex m_18;
	char m_2c[0x30 - 0x18 - sizeof( tOptex )];
	// The original reads the vector bounds at +0x34 and +0x38, then indexes 0xd0-byte hexes.
	std::vector< tMetaMapHex > m_30;
	long m_40;
	char m_44[0x574 - 0x44];
	fn_0054e4dc_Object m_574;
	char m_575[0x5d4 - 0x574 - sizeof( fn_0054e4dc_Object )];
	// HYPOTHESIS: the element type is not recovered; the Lock called on it (0x0042c709) is shared
	// by several wrappers and is named for the vector of int.
	tSingleAccessWrapper< std::vector< int > > m_5d4;
	// HYPOTHESIS: further locked containers, not recovered.
	char m_5ec[0x7f0 - 0x5ec];
};

// The map relay's constructor (0x005c0ba9) allocates 0x7f0 bytes.
typedef char tMapCtlrS_size_is_0x7f0[ sizeof( tMapCtlrS ) == 0x7f0 ? 1 : -1 ];

#endif
