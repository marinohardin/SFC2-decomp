//	tStoresState.h: tStoresState and the classes nested in it that the supply dock uses.
// Evidence:  RTTI names tStoresState, tStoresState::tMissileInfo and tStoresState::tItemRates;
//            the classes were declared in Source/states/SupplyDockItem.cpp (original file
//            unknown). tStoresState's own vtable (0x007982bc, four slots) and members, and
//            tStoresState::tFighterInfo (vtable 0x0079e0f4, three slots) is defined in its own unit.

#ifndef tStoresState_h
#define tStoresState_h 1

// HYPOTHESIS: RTTI names the class tStoresState::tMissileInfo; its constructor (0x004514fd)
// and 0x0045154e are used in Source/states/SupplyDockItem.cpp, and the unwind frame there shows
// a destructor. 0x0045154e is called both as m80.fn( m7c ) and m7c->fn( &m80 ), so 0x0055e60f
// returns one too; tSupplyDockMissiles's constructor sets its bytes at +0xc and +0xd to 1.
class tStoresState
{
public:
	class tFighterInfo;

	class tMissileInfo
	{
	public:
		tMissileInfo();
		~tMissileInfo();
		void fn_0045154e( tMissileInfo *info );
		long fn_004517e1();
		void fn_0045189f( long count );
		long fn_00451a8b();
		double fn_00451aa6( long arg5 );
		double fn_00451aef( long arg5 );
		long fn_00451c03();
		long fn_00451c18();
		short fn_00451c2d();
		short fn_00451c45();
		void fn_00451d07( bool value );
		void fn_00451dcd( long value );
		void fn_00451904( long count );
		void fn_00451dee( long value );

		char m00[0xc];
		bool m0c;
		bool m0d;
		char m0e;
		char m0f;
		short m10;
		char m12[2];
		short m14;
		// tSupplyDockMissiles is 0x164 bytes (ShipInfo's new), so this is 0xe4.
		char m16[0xce];
	};

	// RTTI names the class; tSupplyDockShipInfo holds one at +0x1c0 (0x60 bytes).
	class tItemRates
	{
	public:
		tItemRates( long arg1 );
		~tItemRates();

		char m00[0x60];
	};
};
typedef char tMissileInfo_size_is_0xe4[ sizeof( tStoresState::tMissileInfo ) == 0xe4 ? 1 : -1 ];
typedef char tItemRates_size_is_0x60[ sizeof( tStoresState::tItemRates ) == 0x60 ? 1 : -1 ];

#endif // tStoresState_h
