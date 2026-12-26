//	tMetaClientMapPanel.h
//
//	The map panel of the meta client and the objects it holds. Only the members the rebuilt
//	functions use are placed.
//
#if !defined( tMetaClientMapPanel_h )
#define tMetaClientMapPanel_h

#include <functional>
#include <memory>
#include "Common/Callback.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaMapControl.h"
#include "unsorted/tVisObject.h"
#include "unsorted/fn_005ea9ce_pred.h"
#include "unsorted/tMetaClientPanel.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_005e8f9a_tree.h"
#include "unsorted/fn_005e95b8_object.h"
#include "unsorted/fn_005e9771_object.h"
#include "unsorted/fn_005e49e3_Object.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"

class fn_005e6642_record;
class fn_005e78c6_object;
class tMovementArrow;
namespace nAsyncClientMapProcedures
{
	class tTurnBreak;
	class tMapChange;
	class tMoveResponse;
	class tRequestLogonInformation;
	class tPlayerChange;
	class tUpdateFleetIcons;
	class tGetEmpireInfo;
}
// HYPOTHESIS: only the members read here are placed; the class at 0x1b8 and its argument are not recovered. The member at 0xfc is some container; only its 0x54b6cf method is placed. Its +0x24 takes the panel's new value (0x005e8e55); that object's size is unknown. The wrapper at +0x78 (0x174 in the panel) holds an object of unknown type whose 0x005e907e takes the panel's argument (0x005e6469).
// HYPOTHESIS: the object at +0xd8 is an address: the panel's destructor calls 0x00717d90 on it and
// releases the tRefCount at +0xc.
// Inline in the SDK; Common/SmartPtr.h declares it only.
template<> inline nSwitch::tAddress* tSmartPtr< nSwitch::tAddress >::operator->() const
{
	return fObject;
}
// MATCH-ONLY: the destructor of the tree at +0x1a4 is 0x005e8f9a, claimed as a plain member. The
// constructor is the library map's, written out over the raw storage; its _Init is 0x005d6e96.
class fn_005e8f9a_member
{
public:
	__forceinline fn_005e8f9a_member( const std::less< int >& pred = std::less< int >(), const std::allocator< tHexPoint >& al = std::allocator< tHexPoint >() )
	{
		fn_005e9771_object* tree = (fn_005e9771_object*) this;
		*(std::allocator< tHexPoint >*) &tree->m_0 = al;
		*(std::less< int >*) &tree->m_1 = pred;
		tree->m_c = false;
		tree->fn_005d6e96();
	}
	~fn_005e8f9a_member() { field_0.fn_005e8f9a(); }
	fn_005e8f9a_tree field_0;
};
class fn_005e907e_object
{
public:
	void fn_005e907e( long arg );
};
class tMetaClientMapQueueMember
{
public:
	void fn_005e8e55( int arg );
	unsigned char field_0;
};
class tMetaClientMapSub
{
public:
	// HYPOTHESIS: a library container: its allocator, then four words.
	__forceinline tMetaClientMapSub( const std::allocator< long >& al = std::allocator< long >() )
	{
		*(std::allocator< long >*) field_0 = al;
		*(long*) ( field_0 + 0x4 ) = 0;
		*(long*) ( field_0 + 0x8 ) = 0;
		field_c = 0;
		field_10 = 0;
	}
	// MATCH-ONLY: the queue's destructor (0x005e95b8) is claimed on the class fn_005e95b8_object.
	~tMetaClientMapSub() { ( (fn_005e95b8_object*) this )->fn_005e95b8_object::~fn_005e95b8_object(); }
	void fn_005e94ef( long arg );
	void fn_005e9499();
	void fn_005e9b99( unsigned int count );
	void fn_005ea5e5();
	unsigned char field_0[ 0xc ];
	void* field_c;
	long field_10;
};
// The base is from the panel's constructor, which calls 0x005e49e3 on the queue.
class tMetaClientMapQueue : public fn_005e49e3_Object
{
public:
	void fn_0054b6cf( long arg );
	const tHexPoint& fn_0058c2e1();
	int fn_005e8efa();
	int fn_00423402();
	int fn_005e8efe();
	int fn_0055f269();
	// MATCH-ONLY: 0x0054b6cf is written with the base's bytes as an array of this name.
	unsigned char* get_field_0() { return (unsigned char*) this; }
	__declspec( property( get = get_field_0 ) ) unsigned char* field_0;
	tMetaClientMapQueueMember field_24;
	unsigned char field_25[ 0x48 - 0x25 ];
	// MATCH-ONLY: the three wrappers are the panel's own members (+0x144, +0x15c, +0x174), as the
	// states of its destructor show; these names reach them for the functions written before that.
	tSingleAccessWrapper< std::vector< tMetaMapNormalHex > >& get_field_48() { return *(tSingleAccessWrapper< std::vector< tMetaMapNormalHex > >*) ( (char*) this + 0x48 ); }
	tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >& get_field_60() { return *(tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >*) ( (char*) this + 0x60 ); }
	tSingleAccessWrapper< fn_005e907e_object >& get_field_78() { return *(tSingleAccessWrapper< fn_005e907e_object >*) ( (char*) this + 0x78 ); }
	__declspec( property( get = get_field_48 ) ) tSingleAccessWrapper< std::vector< tMetaMapNormalHex > > field_48;
	__declspec( property( get = get_field_60 ) ) tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > > field_60;
	__declspec( property( get = get_field_78 ) ) tSingleAccessWrapper< fn_005e907e_object > field_78;
};
// HYPOTHESIS: a cursor over the list at 0x1b8 (node pointer, list pointer) and the receiver of its result.
class tMetaClientMapCursor
{
public:
	long fn_005e9cb0();
	void* fNode;
	tMetaClientMapSub* fList;
};
class tMetaClientMapMember
{
public:
	void fn_005b69b0( void* source );
	unsigned char field_0[ 0x14 ];
};
class tMetaClientMapReceiver
{
public:
	tMetaClientMapReceiver* fn_005e5ba6( long arg );
	long field_0;
	tMetaClientMapMember field_4;
	tMetaClientMapMember field_18;
	long field_2c;
};
// The base is from the destructor (0x005e506f), which ends in tMetaClientPanel's. Of the vtable
// 0x007b520c this class's own slots are declared only where a function is written.
class tMetaClientMapPanel : public tMetaClientPanel
{
public:
	// HYPOTHESIS: 0x005e4dec is this constructor: tMetaClientMapPanelCreator builds a 0x1e4-byte object with it (0x005eb7b8) and it sits just before this class's destructors.
	tMetaClientMapPanel();
	virtual ~tMetaClientMapPanel();
	// Slot 3 (0x005e51db): sends a notice about the player's character.
	virtual bool fn_slot3( void );
	// Slot 4 (0x005e5296): registers the callbacks 0 to 8.
	virtual void fn_slot4( void );
	// Slot 14 (0x005e57b2): hands the eight words, as a block, to the map control.
	virtual void fn_slot14( long, long, long, long, long, long, long, long );
	// HYPOTHESIS: 0x005e5800 and 0x005e58f6 are the overrides of the base's slots 18 and 19; they are
	// claimed under these names, which the base does not have.
	virtual void vfunction19();
	virtual void vfunction20();
	void fn_005e5497( nSwitch::tAsyncProcedure** out );
	void fn_005e54fb( nSwitch::tAsyncProcedure** out );
	void fn_005e5430( nAsyncClientMapProcedures::tTurnBreak** out );
	void fn_005e555f( nAsyncClientMapProcedures::tMapChange** out );
	void fn_005e55be( nAsyncClientMapProcedures::tMoveResponse** out );
	void fn_005e5622( nAsyncClientMapProcedures::tRequestLogonInformation** out );
	void fn_005e5686(nAsyncClientMapProcedures::tUpdateFleetIcons** out );
	void fn_005e56ea(nAsyncClientMapProcedures::tPlayerChange** out );
	void fn_005e574e( nAsyncClientMapProcedures::tGetEmpireInfo** out );
	int fn_005e5957( unsigned long flag );
	bool fn_005e5a8f();
	void fn_005e5abe();
	void fn_005e5ae0( long arg );
	bool fn_005e5b2d( tMetaClientMapReceiver* receiver );
	void fn_005e5bd7( long arg );
	void fn_005e5bfe( long arg );
	void fn_005e5c25( long arg );
	void fn_005e5c72( const tHexPoint& position );
	tHexPoint fn_005e5ced();
	tHexPoint fn_005e5d7a();
	long fn_005e5dde();
	long fn_005e5e01();
	void fn_005e5e24( int arg );
	void fn_005e5edc();
	void fn_005e5ee7( char arg );
	void fn_005e8c29( const tRect& area );
	// HYPOTHESIS: returns a position made from the one given; 0x005e7778 assigns it to its corner.
	tHexPoint fn_005e8acc( const tHexPoint& position );
	void fn_005e6091();
	void fn_005e78c6( tSmartPtr< fn_005e78c6_object > object, int flag, int unused );
	void fn_005e5ef4();
	void fn_005e80ef();
	void fn_005e8140( long param_1, const std::string& message );
	void fn_005e818f();
	// HYPOTHESIS: takes the answer to the request 0x005e7d80 sends; the members it reads (a result,
	// an identifier, a hex and a number of seconds) fit that class.
	void fn_005e81db( nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse& response );
	// HYPOTHESIS: the callers in unsorted/tMetaMapControl.cpp pass these the lists and areas they
	// hold; the classes of the arguments are not recovered.
	void fn_005e6aeb( int param_1, std::vector<tMetaMapNormalHex>& list );
	void fn_005e6dea( int param_1, std::vector<tMetaMapNormalIcon>& list );
	void fn_005e7539( const tRect* area, tMovementArrow* object );
	void fn_005e7778( int param_1, const tRect* area );
	// HYPOTHESIS: asks the map server to move the player's character to the hex.
	void fn_005e7d80( const tHexPoint& position );
	void fn_005e7f60( const tPoint* point, const tRect* area );
	void fn_005e800f( const tPoint* point, const tRect* area );
	void fn_005e8376( long value );
	// HYPOTHESIS: takes the hex 0x005e7925 filled in for a point; 0x005e800f uses no result of it.
	void fn_005e843a( tMetaMapNormalHex& hex );
	// HYPOTHESIS: 0x005e09cd passes a map data hex's two bytes, its position, its number and its four values.
	void fn_005e6131( int param_1, int param_2, long x, long y, long param_5, float param_6, float param_7, float param_8, float param_9 );
	void fn_005e620c( long x, long y, bool* changed ); // HYPOTHESIS: 0x005e65e5 tests a position and 0x005e7925 turns it into a hex; argument types are not recovered.
	bool fn_005e65e5( const tPoint* point, const tRect* area );
	void fn_005e62c4( const fn_005ea9ce_elem& entry );
	void fn_005e63bd( const fn_005ea9ce_elem& entry );
	void fn_005e6469( long arg );
	bool fn_005e64ea();
	bool fn_005e653d( const tHexPoint& position );
	tHexPoint fn_005e7925( long x, long y, int arg );
	bool fn_005e6642( const fn_005e6642_record& record );
	void fn_005e66b7( const fn_005ea9ce_elem& entry );
	void fn_005e6a41();
	// HYPOTHESIS: 0x005e6991 moves every entry with the id to the position.
	void fn_005e67a8( const nDatabase::tID& id, const tHexPoint& position, long value, nDatabase::tID other );
	void fn_005e6991( const nDatabase::tID& id, const tHexPoint& position );
	tSmartPtr< nSwitch::tAddress > field_d8;
	tOptex field_dc;
	tCallback< nSwitch::tAddress::tStatusChangeInfo >* field_f0;
	long field_f4; // HYPOTHESIS: the number of the callback registered with the address.
	tMetaMapControl* fpMetaMapControl;
	tMetaClientMapQueue field_fc;
	tSingleAccessWrapper< std::vector< tMetaMapNormalHex > > field_144;
	tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > > field_15c;
	tSingleAccessWrapper< fn_005e907e_object > field_174;
	bool field_18c;
	// MATCH-ONLY: 0x005e78c6 is written with the flag as an array; the constructor initializes it.
	void put_field_18d( int, unsigned char value ) { fField_18d = value; }
	__declspec( property( put = put_field_18d ) ) unsigned char field_18d[];
	unsigned char fField_18d;
	unsigned char field_18e[ 0x190 - 0x18e ];
	long field_190;
	long field_194;
	unsigned char field_198[ 0x1a0 - 0x198 ];
	int field_1a0;
	fn_005e8f9a_member field_1a4;
	tMetaClientMapSub field_1b8;
	char field_1cc;
	unsigned char field_1cd[ 0x1d0 - 0x1cd ];
	tHexPoint field_1d0;
};

typedef char tMetaClientMapPanel_size_is_0x1e4[ sizeof( tMetaClientMapPanel ) == 0x1e4 ? 1 : -1 ];

#endif
