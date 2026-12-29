//	tStoresState.h: tStoresState and the classes nested in it that the supply dock uses.
// Evidence:  RTTI names tStoresState, tStoresState::tMissileInfo and tStoresState::tItemRates;
//            the classes were declared in Source/states/SupplyDockItem.cpp (original file
//            unknown). tStoresState's own vtable (0x007982bc, four slots) and members, and
//            tStoresState::tFighterInfo (vtable 0x0079e0f4, three slots) is defined in its own unit.

#ifndef tStoresState_h
#define tStoresState_h 1

#include <string>
#include <vector>

#include "Common/DataStore/Streamable.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/fn_00447d69_assign.h"
#include "unsorted/tTransporterHoldItem.h"

// Written out in unsorted/fn_00428259.cpp (0x00428259); tStoresState's implicit copy constructor
// (0x00427db2) calls it, so it is declared here before the class.
template<>
std::vector< tTransporterHoldItem >::vector( const std::vector< tTransporterHoldItem >& _X );

// HYPOTHESIS: RTTI names the class tStoresState::tMissileInfo; its constructor (0x004514fd)
// and 0x0045154e are used in Source/states/SupplyDockItem.cpp, and the unwind frame there shows
// a destructor. 0x0045154e is called both as m80.fn( m7c ) and m7c->fn( &m80 ), so 0x0055e60f
// returns one too; tSupplyDockMissiles's constructor sets its bytes at +0xc and +0xd to 1.
// tStoresState's destructor (0x00451f47) destroys a tStreamable base, the missile info at +0xc
// (through ~tStreamable alone), a vector of hold items at +0xfc and two arrays of four strings.
class tStoresState : public nDataStore::tStreamable
{
public:
	class tFighterInfo;

	// 0x00451e1f; the constructors of tShip (0x00545737) and tShipSystemMask (0x004455d7) call it.
	tStoresState();
	// No copy constructor is declared: 0x00427db2 is the implicit one (it stores this class's
	// vtable after it copies the members). It is claimed in unsorted/fn_00427382.cpp.
	virtual ~tStoresState();
	// vtable 0x007982bc: slots 1 and 2 override tStreamable's pure stream functions.
	virtual void StreamOut( nDataStore::tOutput& output ) const;	// slot 1, 0x00451fce
	virtual void StreamIn( nDataStore::tInput& input );			// slot 2, 0x00452202
	// Returns in al whether the counts are in range and any of them is not zero.
	virtual bool vfunction4();								// slot 3

	void fn_004525bb();
	// HYPOTHESIS: takes over another state's values; tShipSystemMask's copy constructor
	// (0x004456a1) calls it as it calls tOfficerList's assignment.
	tStoresState& fn_004457b7( const tStoresState& source );

	// tStoresState's destructor destroys this member with ~tStreamable alone, so it derives from
	// tStreamable and its own destructor is the implicit one.
	class tMissileInfo : public nDataStore::tStreamable
	{
	public:
		tMissileInfo();
		// No copy constructor is declared: 0x004280f1 is the implicit one (it stores this class's
		// vtable after it copies the members). tStoresState's calls it for the member at +0xc; it
		// is claimed in unsorted/fn_00427382.cpp.
		// HYPOTHESIS: slots 1 and 2 (0x004515db, 0x004516b7) are the stream functions.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
		void fn_0045154e( tMissileInfo *info );
		long fn_004517e1();
		long fn_0045189f( long count );
		long fn_00451785( long from, long to, long count );
		long fn_00451763();
		long fn_0045176e( long index );
		void fn_00451818();
		long fn_00451b17( long index );
		void fn_00451b54();
		void fn_00451bc8();
		void fn_00451bef();
		short fn_00451cac();
		short fn_00451cdb();
		long fn_00451a8b();
		double fn_00451aa6( long arg5 );
		double fn_00451aef( long arg5 );
		long fn_00451c03();
		long fn_00451c18();
		short fn_00451c2d();
		// HYPOTHESIS: 0x005ee4d5 sign-extends its result from 16 bits.
		short fn_00451c40();
		short fn_00451c45();
		long fn_00451d07( long value );
		long fn_00451dcd( long value );
		// HYPOTHESIS: each answers the value it allows in place of the one asked for.
		long fn_00451b29( long value );
		short fn_00451b40( long value );
		void fn_00451904( long count );
		long fn_0045193a( long count );
		short fn_00451dee( long value );

		bool m0c;
		bool m0d;
		char m0e;
		char m0f;
		short m10;
		short m12;
		short m14;
		// 0x004514fd zeroes these and the four arrays of 25 below.
		short m16;
		short m18;
		short m1a[25];
		short m4c[25];
		short m7e[25];
		// tSupplyDockMissiles is 0x164 bytes (ShipInfo's new), so this is 0xe4.
		short mb0[25];
	};

	// RTTI names the class; tSupplyDockShipInfo holds one at +0x1c0. 0x58 bytes: 0x0054606f takes
	// one by value after two doubles and returns with ret 0x68, and the copy constructor copies
	// nothing past the vector at +0x48.
	// MATCH-ONLY: packed to 4 so the doubles do not raise tSupplyDockShipInfo's alignment, which
	// would move its members after the vtable pointer.
#pragma pack( push, 4 )
	class tItemRates : public nDataStore::tStreamable
	{
	public:
		// 0x0045120b calls tStreamable's constructor and stores its own vtable (0x0079e10c).
		tItemRates();
		// 0x00487b7d (the symbol table names it a constructor; 0x00487784 passes it its argument
		// as the source): copies tStreamable's members, the doubles at +0x10 and +0x30 as blocks
		// of 8 and 6 words and the vector at +0x48 (0x00487fc1), not the padding at +0xc.
#ifndef tItemRates_IMPLICIT_COPY
		// MATCH-ONLY: 0x00487b7d is the implicit copy constructor (it stores this class's vtable
		// after it copies the members). Its unit, unsorted/tStoresState__tItemRates_00487B7D.cpp, leaves the declaration
		// out; the others keep it so that they call it out of line.
		tItemRates( const tItemRates& source );
#endif
		// No destructor is declared: 0x00487be4 destroys the vector and the base in line and
		// stores no vtable, as the implicit destructor does.
		// HYPOTHESIS: slots 1 and 2 are the stream functions; slot 2 is 0x0045133a, which keeps
		// the name vfunction3 below.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
		void vfunction3( nDataStore::tInput& input );
		// HYPOTHESIS: a rate by index; 0x0045147a multiplies a fighter's value by it.
		double fn_0045139e( long index );
		// HYPOTHESIS: the same for the rates at +0x30, and the setters of the two arrays.
		double fn_004513a9( long index );
		void fn_004513b4( long index, double value );
		void fn_004513c3( long index, double value );
#ifdef TSTORESSTATE_ITEM_RATE_SETTERS	// MATCH-ONLY: for the unit that calls them, unsorted/fn_0058E2B1.cpp
		// The implicit assignment (0x0055a352), declared so that the unit calls the copy claimed in
		// unsorted/fn_0055A000.cpp and emits none.
		tItemRates& operator=( const tItemRates& source );
#endif
		// Finds a fighter by name, steps by -1, 0 or 1 to a neighbour in the list (it wraps) and
		// writes that one's name and value back.
		bool fn_004513d2( std::string& name, long* value, long step );
		// The same lookup without a step; the value is multiplied by a rate.
		bool fn_0045147a( const std::string& name, long* value );

		// Padding up to the doubles at +0x10, unnamed because the assignment (0x0055a352) skips it.
		int : 32;
		double m10[4];
		double m30[3];
		// The vector's copy (0x00487fc1) builds each 0x20-byte element with tFighterInfo's copy
		// constructor (0x00452d93), and its destructor (0x0045275f) is not vector<tHexPoint>'s
		// (0x0042b0af). A unit that destroys one includes unsorted/tStoresState__tFighterInfo.h.
		std::vector<tFighterInfo> m48;
	};
#pragma pack( pop )

	tMissileInfo m0c;
	// HYPOTHESIS: signed, as tMissileInfo's bytes are; the stream functions pass them as int8u.
	char mf0;
	char mf1;
	char mf2;
	char mf3;
	char mf4;
	char mf5;
	char mf6;
	char mf7;
	char mf8;
	char mf9;
	char mfa;
	char mfb;
	// The element is the transporter's hold item: 0x00427db2 copies the vector with 0x00428259, and
	// the stream functions pass it to that element's operators.
	std::vector<tTransporterHoldItem> mfc;
	// The constructor (0x00451e1f) and the stream functions walk the arrays below in three loops.
	char m10c[3];
	char m10f[3];
	char m112[3];
	short m116[25];
	short m148[25];
	char m17a[4];
	char m17e[4];
	char m182[4];
	char m186[4];
	std::string m18c[4];
	std::string m1cc[4];
};
typedef char tStoresState_size_is_0x20c[ sizeof( tStoresState ) == 0x20c ? 1 : -1 ];
typedef char tMissileInfo_size_is_0xe4[ sizeof( tStoresState::tMissileInfo ) == 0xe4 ? 1 : -1 ];
typedef char tItemRates_size_is_0x58[ sizeof( tStoresState::tItemRates ) == 0x58 ? 1 : -1 ];

#endif // tStoresState_h
