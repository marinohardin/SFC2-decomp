//	MapCtlrS.h
//
//	tMapCtlrS, the map server's controller.
//
#if !defined( MapCtlrS_h )
#define MapCtlrS_h

#include <list>
#include <vector>
#include <string>
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/SmartPtr.h"
#include "Common/Database/DatabaseObject.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMapSettings.h"
#include "unsorted/tAICharacterParameters.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/fn_0042511e_tree.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_005bc161_tree.h"
#include "unsorted/fn_005bc1d5_tree.h"
#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
#include "unsorted/nSwitch__tAddress.h"

class tChatChannel;
class fn_0054dc44_list;
class tObject_005391b0;
namespace nSwitch { class tSwitch; }

// MATCH-ONLY: the two trees' set-ups (0x0042511e, 0x005bc8e8) and destructors (0x005bbccb,
// 0x005bbe0a) are claimed as plain members; these make the compiler call them where it builds and
// destroys the members, with the library map's inline constructor, as unsorted/fn_00424ea9_map.h.
// HYPOTHESIS: the key type; the comparison and the allocator are empty classes.
struct fn_005bbccb_tree
{
	explicit fn_005bbccb_tree( const std::less<int>& pred = std::less<int>(), const std::allocator<int>& al = std::allocator<int>() )
		: fAllocator( al ), fCompare( pred ), fMulti( false ) { ( (fn_0042511e_tree*)this )->fn_0042511e(); }
	~fn_005bbccb_tree() { ( (fn_005bc161_tree*)this )->FUN_005bbccb(); }

	std::allocator<int> fAllocator;
	std::less<int> fCompare;
	char fPad[2];
	void* fHead;
	void* fNil;
	bool fMulti;
	unsigned int fSize;
};

struct fn_005bbe0a_tree
{
	explicit fn_005bbe0a_tree( const std::less<int>& pred = std::less<int>(), const std::allocator<int>& al = std::allocator<int>() )
		: fAllocator( al ), fCompare( pred ), fMulti( false ) { ( (fn_005bc1d5_tree*)this )->FUN_005bc8e8(); }
	~fn_005bbe0a_tree() { ( (fn_005bc1d5_tree*)this )->FUN_005bbe0a(); }

	std::allocator<int> fAllocator;
	std::less<int> fCompare;
	char fPad[2];
	void* fHead;
	void* fNil;
	bool fMulti;
	unsigned int fSize;
};

// HYPOTHESIS: the wrapper at tMapCtlrS +0x5d4 holds a vector of tChatChannel, whose Delete
// (0x005bd28c) ~tMapCtlrS calls.
// MATCH-ONLY: its Lock is folded with other wrappers' and claimed for the vector of int
// (0x0042c709), so this calls it by that name.
class fn_005b9f5c_wrapper : public tSingleAccessWrapper< std::vector< tChatChannel > >
{
public:
	// MATCH-ONLY: the wrapper's own constructor (0x00583828, one body for every wrapper), declared
	// and not defined: an inline one that calls the base's loads this before it pushes the pointer.
	fn_005b9f5c_wrapper( std::vector< tChatChannel >* pointer );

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
	// 0x005b7740, named by the assertion text in 0x005b2e77 ("fpMapCtlrS->IsInitFinished()").
	bool IsInitFinished();
	// HYPOTHESIS: 0x005b8e01 uses the same object for the point, ID and move calls.
	void fn_005b8e01( fn_005430ad_owner& character );
	// HYPOTHESIS: taken to be this class's: the empire status procedure (0x005abad3) calls it on the
	// controller with the request's empire and tests AL.
	bool fn_005b775f( long empire );
	// HYPOTHESIS: both helpers take the ID and write a tHexPoint, returning a flag in AL.
	bool fn_005b919c( int id, tHexPoint& point );
	bool fn_005b8f68( int id, tHexPoint& point );
	// HYPOTHESIS: taken to be this class's, from its place among its functions; 0x005b3ad5 calls it.
	void fn_005b90b4();
	// HYPOTHESIS: taken to be this class's: 0x005b919c calls it on the controller. It returns the
	// hex of the vector nearest to the point; the last argument, when given, receives the distance.
	tHexPoint fn_005b9428( std::vector< tHexPoint >& points, const tHexPoint& point, unsigned int* distance );
	void fn_005b9549( tMetaMapHex hex );
	// HYPOTHESIS: the three below are taken to be this class's: the map initialize procedure calls
	// them on the controller (0x005adcf2, 0x005adbfe). The two numbers of 0x005ba77c are the
	// settings' news ranges.
	void fn_005b9610();
	void fn_005ba598();
	void fn_005ba77c( float low, float high );
	// HYPOTHESIS: 0x005aafca takes the vector it returns.
	fn_005aae14_vector fn_005b9727();
	// HYPOTHESIS: this and 0x005b9ec0 are taken to be this class's, from their place among its
	// functions. 0x005b3556 assigns the list, copied into the result by 0x005bbecc, and the
	// matrix to the hex terrain response.
	fn_0054dc44_list fn_005b9779( tHexPoint location );
	void fn_005b9980( unsigned long param_1 );
	// HYPOTHESIS: taken to be this class's: it reads the settings at +0xd0 and calls 0x005baa25.
	void fn_005b99ca( tPoliticalTensionMatrix::tPoliticalTensionVector& tensions );
	// HYPOTHESIS: taken to be this class's: the map initialize procedure (0x005ad971) calls it on
	// the controller between 0x005b9980 and 0x005b9ec0, with no arguments.
	void fn_005b9c7a();
	// HYPOTHESIS: taken to be this class's: the political tension procedure (0x005ac33f) calls it on
	// the controller and destroys the matrix it returns by value.
	tPoliticalTensionMatrix fn_005b9ec0();
	void fn_005b9f12( unsigned long param_1 );
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b9f5c();
	// HYPOTHESIS: taken to be this class's: the battle procedure (0x005b0ff0) calls it on the
	// controller after 0x005b9549, with no arguments.
	void fn_005b9f79();
	// HYPOTHESIS: taken to be this class's: it locks the same optex and calls 0x005b9f5c. 0x005ab63a
	// calls it on the controller, with no arguments.
	void fn_005ba488();
	int fn_005baa25( const std::string& param_1 );
	// HYPOTHESIS: taken to be this class's: the battle procedure (0x005b1c10) calls it on the
	// controller with an empire, and passes the 16-byte result, taken to be a string, on by value.
	std::string fn_005bac96( int32 param_1 );
	// HYPOTHESIS: taken to be this class's: same optex, and it indexes the vectors at +0x650.
	tHexPoint fn_005bb183( int param_1 );
	// HYPOTHESIS: taken to be this class's: the AI move procedure (0x005ae6ac) calls it on the
	// controller with a character's number (0x005434a3) and hex, and moves it to the hex returned.
	tHexPoint fn_005bb2f7( int param_1, const tHexPoint& param_2 );
	// HYPOTHESIS: taken to be this class's, with the two below: the same optex, map size and
	// vectors. It counts the hexes around param_2 whose value under the key 0 is param_1.
	int fn_005bb704( int param_1, tMetaMapHex* param_2 );
	// HYPOTHESIS: each sends the last elements of a vector (+0x614, +0x624) to the address at
	// +0x610 and erases them; the argument limits their number.
	void fn_005bb8c4( unsigned int param_1 );
	void fn_005bb9d5( unsigned int param_1 );
	// The callback the constructor builds (tMemberCallback<tMapCtlrS, unsigned long>, RTTI).
	void fn_005bbb07( unsigned long param_1 );
	// HYPOTHESIS: the member types follow the destructor; the ranges kept as char arrays are
	// never destroyed.
	fn_005bbccb_tree m_04;
	tOptex m_18;
	bool m_2c;
	// The original reads the vector bounds at +0x34 and +0x38, then indexes 0xd0-byte hexes.
	std::vector< tMetaMapHex > m_30;
	long m_40;
	long m_44;
	std::string m_48;
	fn_005717f7_vector m_58;
	fn_005717f7_vector m_68;
	fn_005717f7_vector m_78;
	fn_005717f7_vector m_88;
	fn_005717f7_vector m_98;
	void* m_a8;	// the constructor's argument
	fn_005bbe0a_tree m_ac;
	fn_005aae14_vector m_c0;
	tMapSettings m_d0;
	char m_554[0x574 - 0xd0 - sizeof( tMapSettings )];
	tPoliticalTensionMatrix m_574;
	fn_005b9f5c_wrapper m_5d4;
	fn_005b72e8_object* m_5ec;
	fn_005b72e8_object* m_5f0;
	// HYPOTHESIS: a tCampaignInfo, which the constructor allocates; the wrapper keeps the pointee
	// its Delete is claimed for.
	tSingleAccessWrapper< tObject_005391b0 > m_5f4;
	nSwitch::tSwitch* m_60c;
	// HYPOTHESIS: the pointee; its tRefCount is at +0xc, as tAddress's is.
	tSmartPtr< nSwitch::tAddress > m_610;
	std::vector< tAICharacterParameters > m_614;
	std::vector< nDatabase::tID > m_624;
	// 0x005bbb07 divides it as an unsigned number.
	unsigned int m_634;
	int m_638;
	int m_63c;
	// The settings' three numbers at +0x48c, +0x490 and +0x494.
	int m_640;
	int m_644;
	int m_648;
	bool m_64c;
	bool m_64d;
	std::vector< tHexPoint > m_650[0x19];
	std::vector< tHexPoint > m_7e0;
};

// The map relay's constructor (0x005c0ba9) allocates 0x7f0 bytes.
typedef char tMapCtlrS_size_is_0x7f0[ sizeof( tMapCtlrS ) == 0x7f0 ? 1 : -1 ];

#endif
