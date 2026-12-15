//	tMapCtlrS.h
//
//	tMapCtlrS, the map server's controller. Its functions are in MapCtlrS.cpp (the assertion
//	path) and unsorted/tMapCtlrS.cpp.
//
//	Name from the exe's RTTI (.?AVtMapCtlrS@@, no base). Its vtable 0x007b4250 holds only the
//	scalar deleting destructor (0x005b72c2; the destructor is 0x005b72e8), so the class starts
//	with a vtable pointer.

#if !defined( tMapCtlrS_h )
#define tMapCtlrS_h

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

// HYPOTHESIS: the functions of MapCtlrS.cpp that lock +0x18 belong to tMapCtlrS (named after the
// file; its estimated size covers these offsets). Only the members used are declared.
class tMapCtlrS
{
public:
	virtual ~tMapCtlrS();

	void fn_005b9549( tMetaMapHex hex );
	void fn_005b9980( unsigned long param_1 );
	void fn_005b9f12( unsigned long param_1 );
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b9f5c();
	int fn_005baa25( const std::string& param_1 );
	char m_04[0x18 - 0x4];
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
	// HYPOTHESIS: not recovered; the size is the class recovery's estimate.
	char m_5ec[0x7f0 - 0x5d4 - sizeof( tSingleAccessWrapper< std::vector< int > > )];
};

// HYPOTHESIS: 0x7f0 bytes, the class recovery's estimate (no allocation seen).
typedef char tMapCtlrS_size_is_0x7f0[sizeof(tMapCtlrS) == 0x7f0 ? 1 : -1];

#endif
