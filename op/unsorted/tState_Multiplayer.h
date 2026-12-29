//	tState_Multiplayer.h: tState_Namespace_Multiplayer::tState_Multiplayer, the multiplayer state.
// Evidence:  class (RTTI; vtable 0x0079f32c), the constructor 0x004737c7 and the destructor 0x00473a04

#ifndef tState_Multiplayer_h
#define tState_Multiplayer_h 1

#include "Tiger/tstring.h"
#include "unsorted/tValueI.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tGameState.h"
#include "unsorted/tShipUI.h"
#include "unsorted/fn_005717f7_vector.h"

// MATCH-ONLY: unsorted/fn_00458736.cpp sets the switch and sees a class of its own in place of
// C_004729a6_ship: with that class declared, 0x00458b0c compiles one register apart.
#ifdef TSTATE_MULTIPLAYER_OWN_ENTRY
// HYPOTHESIS: C_004729a6_ship (unsorted/C_004729a6.h) under another name.
class fn_0047296f_entry
{
public:
	// body at 0x0047292b
	fn_0047296f_entry();
	// body at 0x0047296f
	~fn_0047296f_entry();

	// HYPOTHESIS: the two strings the destructor destroys, as C_004729a6_ship's.
	char m00[8];
	tString m08;
	tString m30;
	char m58[4];
};
#define tState_Multiplayer_entry fn_0047296f_entry
#else
#include "unsorted/C_004729a6.h"
#define tState_Multiplayer_entry C_004729a6_ship
#endif

// MATCH-ONLY: the padding byte before tState_Multiplayer's field_14. Its constructor, inline in
// unsorted/tState_Namespace_Multiplayer__tState_Multiplayer_0047301E.cpp, makes the call that initializes the ten bytes after it: the methods read
// field_14 as a plain array, which cannot have a constructor of its own.
struct fn_004737c7_pad
{
	fn_004737c7_pad();
	char m_0;
};

namespace tState_Namespace_Multiplayer
{

// Derives from tGameState alone. The single global instance is at 0x0090e438 (constructed by
// 0x004737bd, destroyed by 0x00473c2a); the next global in the image starts at 0x00910648, which
// gives the size, 0x2210, and the last offset the methods use is +0x220c. Members are placed by
// what the constructor (0x004737c7) and destructor (0x00473a04) build and by the offsets the
// methods use; the gaps the original never touches in those two are char arrays.
//
// The vtable at 0x0079f32c overrides slot 0 (0x004739e8) and slots 1, 2, 3, 5, 12 and 14; every
// other slot keeps tGameState's. The virtual functions are named as the vtable export names them
// (slot N is vfunctionN+1).
class tState_Multiplayer : public tGameState
{
public:
	tState_Multiplayer();
	// No destructor is declared: the original's (0x00473a04) stores no vtable, so it is the
	// compiler's own.

	// 0x0046ed6a (slot 1)
	virtual bool vfunction2();
	// 0x0046f292, 6,108 bytes (slot 2)
	virtual void vfunction3();
	// 0x0046f197 (slot 3)
	virtual bool vfunction4();
	// 0x004714b7 (slot 5)
	virtual void vfunction6(int param_1);
	// 0x0046ed64: six bytes, so it returns a constant (the name slot of the other states).
	virtual char *vfunction13();
	// 0x0047156b (slot 14)
	virtual void vfunction15(c_0046aa10_message *param_1);

	// HYPOTHESIS: 0x0046f24b is a method; it reads the flags at +0x2200.
	int fn_0046f24b( int param_1 );
	void fn_00470b59( unsigned char param_1 );
	void fn_00470c38( unsigned char param_1 );
	// HYPOTHESIS: 0x00473049 is a method taking a pointer to a list entry of field_e64.
	char fn_00473049( void *entry );
	// HYPOTHESIS: 0x00472e88 makes an object (stored through the first argument) and returns its index.
	int fn_00472e88( char **param_1, int param_2 );
	void fn_00472356();
	// HYPOTHESIS: takes the number of a player's control; adds a computer player's team or removes it.
	void fn_004725e5( int param_1 );
	// 0x00472136 copies 10 bytes from +0xe0 of the record 0x00432cea returns to +0x14, then
	// calls fn_00472356.
	void fn_00472136();
	// 0x00472ce4 passes its argument to fn_00473194 and calls fn_00472deb on each 0x5c-byte
	// entry it returns; its caller tests +0x1f80 and +0x1f84 of this class first.
	void fn_00472ce4( tState_Multiplayer *param_1 );
	void fn_00472deb( char *entry, unsigned int i );
	// HYPOTHESIS: a method that ignores this; 0x0047339f loads this into ecx before calling it.
	int FUN_0047316a( tState_Multiplayer *param_1 );
	// HYPOTHESIS: a method that ignores this; 0x004734c7 loads this into ecx before both calls.
	int FUN_0047378b( int param_1 );
	// HYPOTHESIS: sets a player's ready flag here and sends it to the others.
	void fn_004730ba( int param_1, unsigned char param_2 );
	// HYPOTHESIS: ignores this; turns a player away with the reason the game's state gives.
	void fn_00473302( int param_1 );
	// HYPOTHESIS: 0x00458b0c passes the field of a tNetMsg_kReadyPolling.
	void fn_004733f4( int param_1 );
	// HYPOTHESIS: handles the connection events; true when there is nothing left to wait for.
	bool fn_004734c7();
	// HYPOTHESIS: 0x004729e5 and 0x00472a28 set field_938 on this, from a string table entry
	// or from a plain string; no caller is known.
	void fn_004729e5( char *spec, long index );
	void fn_00472a28( const char *name );
	// HYPOTHESIS: adds up a player's ships' costs and the table at +0xd94; no caller is known.
	int fn_00472a94( int param_1 );
	// HYPOTHESIS: closes the gaps in a player's six ships; no caller is known.
	void fn_00472ba9( int param_1 );
	// HYPOTHESIS: fills an entry of the six from the ship field_e64 shows; no caller is known.
	void fn_00472d0e( char *entry, unsigned int i );
	// HYPOTHESIS: shows the vessel library for a ship class (kept at +0xd90); 0x0047301e
	// passes what it makes of a control's number.
	void fn_00472f2e( int param_1 );
	void fn_00470e13();
	// HYPOTHESIS: takes the number of the control that was used, and opens the vessel library.
	void fn_004715c5( int param_1 );
	void fn_004716c1();
	// HYPOTHESIS: goes back to the screen before this one; false when there is none.
	bool fn_004717da();
	void fn_004718a2();
	void fn_00471be3();
	void fn_00471e9f();
	void fn_00471f15();
	// HYPOTHESIS: takes a player's index, as 0x0046ed6a passes it.
	void fn_00472b2b( int param_1 );
	void fn_00472161();
	void fn_0047328b();
	void fn_0047339f();
	// HYPOTHESIS: collects the ship names in use; no caller is known.
	void fn_004731cb();
	void fn_00470d4c();
	// HYPOTHESIS: sends a player's BPV limit; the symbol table gives it to the message it builds.
	void fn_00473243( int param_1, int param_2 );

	int field_0c;
	unsigned char field_10;
	unsigned char field_11;
	unsigned char field_12;
	fn_004737c7_pad fPad_13;
	// HYPOTHESIS: 0x84 bytes that begin with the ten bytes 0x004309ad initializes (see fPad_13); the
	// methods read bytes at +0x1d (tested against 1 and 2) and the players' numbers after them.
	char field_14[0x84];
	// Six at a time, built by the vector constructor 0x00736367 with 0x0043d2ef and destroyed with
	// 0x0043ac79 (tValueI<tString>'s).
	tValueI< tString > field_98[6];
	tValueI< tString > field_218[6];
	// HYPOTHESIS: 0x18 bytes the constructor leaves alone; 0x0047134d takes the address of +0x398.
	char field_398[0x18];
	tValueI< tString > field_3b0[6];
	// tValue<long> (0x00473c3a builds each, 0x004a719c destroys).
	tValue< long > field_530[6];
	tValueI< tString > field_5d8[6];
	tValueI< tString > field_758[6];
	char field_8d8[0x20];
	tValueI< tString > field_8f8;
	tValueI< tString > field_938;
	tValueI< tString > field_978[6];
	tValueI< tString > field_af8[6];
	tValueI< tString > field_c78;
	tValueI< tString > field_cb8;
	tValueI< tString > field_cf8;
	tValueI< tString > field_d38;
	char field_d78[0x18];
	// A state number: 0x00470b74 and 0x00470c53 test it and set it to 0 to 3.
	int field_d90;
	char field_d94[0x90];
	tValueI< tString > field_e24;
	// A tShipUI (0x004cd034, destroyed by 0x004cd115); its size is where the next member starts.
	tShipUI field_e64;
	// The destructor (0x00571a7a) is the one shared by every vector of pointers.
	fn_005717f7_vector field_1f68;
	// +0x1f7c to +0x1f8c are ints the methods compare and store; +0x1f90, +0x1f98 and +0x1fa0 are
	// read and written too (width not known).
	char field_1f78[0x20];
	// HYPOTHESIS: the clock time 0x004734c7 stores when the player is let in, 2000000 later when known.
	double field_1f98;
	char field_1fa0[4];
	// Six elements of 0x5c bytes, built with 0x0047292b and destroyed with 0x0047296f.
	tState_Multiplayer_entry field_1fa4_entries[6];
	// MATCH-ONLY: the same array read as bytes, as 0x00470d4c does; the destructor (0x00473a04)
	// needs the element type above. Not a member of its own: it takes no space.
#ifdef TSTATE_MULTIPLAYER_OWN_ENTRY
	char *get_field_1fa4() { return field_1fa4_entries[0].m00; }
#else
	char *get_field_1fa4() { return (char *)field_1fa4_entries; }
#endif
	__declspec( property( get = get_field_1fa4 ) ) char *field_1fa4;
	int field_21cc;
	int field_21d0;
	tString field_21d4;
	unsigned char field_21fc;
	// HYPOTHESIS: flags; 0x00471fb4 tests bit 2.
	int field_2200;
	int field_2204;
	int field_2208;
	int field_220c;
};

typedef char tState_Multiplayer_size_check[ sizeof( tState_Multiplayer ) == 0x2210 ? 1 : -1 ];

}	// namespace tState_Namespace_Multiplayer

#endif	// tState_Multiplayer_h
