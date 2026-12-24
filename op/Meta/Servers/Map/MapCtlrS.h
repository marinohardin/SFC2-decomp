//	MapCtlrS.h
//
//	tMapCtlrS, the map server's controller.
//
#if !defined( MapCtlrS_h )
#define MapCtlrS_h

#include <vector>
#include <string>
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/SmartPtr.h"
#include "Common/Database/DatabaseObject.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMapSettings.h"
#include "unsorted/tAICharacterParameters.h"
#include "unsorted/c_004280f1.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_005bc161_tree.h"
#include "unsorted/fn_005bc1d5_tree.h"
#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
#include "unsorted/nSwitch__tAddress.h"

class tChatChannel;
class tObject_005391b0;

// HYPOTHESIS: the class of the member at tMapCtlrS +0x574; its name is not recovered. ~tMapCtlrS
// destroys a c_0045275f at +0x48 of it, then calls ~tDatabaseObject. It declares no destructor:
// the original stores no vftable there.
class fn_0054e4dc_Object : public nDatabase::tDatabaseObject
{
public:
	void fn_0054e4dc( unsigned long param_1 );

	c_0045275f m_48;
};

// MATCH-ONLY: the two trees' destructors are claimed as plain members (0x005bbccb, 0x005bbe0a);
// these make the compiler call them where it destroys the members.
struct fn_005bbccb_tree : public fn_005bc161_tree
{
	~fn_005bbccb_tree() { FUN_005bbccb(); }
};

struct fn_005bbe0a_tree : public fn_005bc1d5_tree
{
	~fn_005bbe0a_tree() { FUN_005bbe0a(); }
};

// HYPOTHESIS: the wrapper at tMapCtlrS +0x5d4 holds a vector of tChatChannel, whose Delete
// (0x005bd28c) ~tMapCtlrS calls.
// MATCH-ONLY: its Lock is folded with other wrappers' and claimed for the vector of int
// (0x0042c709), so this calls it by that name.
class fn_005b9f5c_wrapper : public tSingleAccessWrapper< std::vector< tChatChannel > >
{
public:
	tSingleAccessWrapper< std::vector< int > >::iPtr Lock()
	{
		return ( (tSingleAccessWrapper< std::vector< int > >*)this )->Lock();
	}
};

// HYPOTHESIS: the class of the two objects ~tMapCtlrS deletes through their first virtual
// function; its name is not recovered.
class fn_005b72e8_object
{
public:
	virtual ~fn_005b72e8_object();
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
	// HYPOTHESIS: the member types follow the destructor; the ranges kept as char arrays are
	// never destroyed.
	fn_005bbccb_tree m_04;
	tOptex m_18;
	char m_2c[0x30 - 0x18 - sizeof( tOptex )];
	// The original reads the vector bounds at +0x34 and +0x38, then indexes 0xd0-byte hexes.
	std::vector< tMetaMapHex > m_30;
	long m_40;
	char m_44[0x4];
	std::string m_48;
	fn_005717f7_vector m_58;
	fn_005717f7_vector m_68;
	fn_005717f7_vector m_78;
	fn_005717f7_vector m_88;
	fn_005717f7_vector m_98;
	char m_a8[0x4];
	fn_005bbe0a_tree m_ac;
	fn_005aae14_vector m_c0;
	tMapSettings m_d0;
	char m_554[0x574 - 0xd0 - sizeof( tMapSettings )];
	fn_0054e4dc_Object m_574;
	char m_5cc[0x5d4 - 0x574 - sizeof( fn_0054e4dc_Object )];
	fn_005b9f5c_wrapper m_5d4;
	fn_005b72e8_object* m_5ec;
	fn_005b72e8_object* m_5f0;
	tSingleAccessWrapper< tObject_005391b0 > m_5f4;
	char m_60c[0x4];
	// HYPOTHESIS: the pointee; its tRefCount is at +0xc, as tAddress's is.
	tSmartPtr< nSwitch::tAddress > m_610;
	std::vector< tAICharacterParameters > m_614;
	std::vector< nDatabase::tID > m_624;
	char m_634[0x650 - 0x634];
	std::vector< tHexPoint > m_650[0x19];
	std::vector< tHexPoint > m_7e0;
};

// The map relay's constructor (0x005c0ba9) allocates 0x7f0 bytes.
typedef char tMapCtlrS_size_is_0x7f0[ sizeof( tMapCtlrS ) == 0x7f0 ? 1 : -1 ];

#endif
