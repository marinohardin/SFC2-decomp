//	tNetControl.h: tNetControl, the network control, and its object at 0x008f5b98.
// Evidence:  class (original file unknown)

#ifndef tNetControl_h
#define tNetControl_h 1

#include "unsorted/fn_005717f7_vector.h"	// includes <vector>

#include "Tiger/tstring.h"

class c_0043127f_node;
class c_0043127f_src;
class c_00432e26;
struct fn_004309ad_Object;
class c_0043127f_src_name;
class fn_0060f640_str;
class tSFCCallback;
struct tNetMsg;
struct c_tNetControl_8CC4_entry;	// HYPOTHESIS: defined in c_tNetControl_8CC4_entry.h

// HYPOTHESIS: an entry of the port list fn_004329af returns; 0x0060f6d0 returns its name.
// tNetControl.cpp declares a class with the same getter only inside that unit.
// HYPOTHESIS: 0x00616700 destroys the entries through slot 0 of a vtable and assigns them with
// 0x0060f790.
class c_004329af_entry
{
public:
	virtual ~c_004329af_entry();
	c_004329af_entry &operator=( const c_004329af_entry &other );
	const char *fn_0060f6d0();
	char m04[0x8];
};

// HYPOTHESIS: a node of the list fn_0043257a returns: the next node, then a name the game
// state compares with protocol names.
struct c_0043257a_node
{
	c_0043257a_node *next;
	char *name;
};

// HYPOTHESIS: the object at tNetControl+0x8d00; only the virtual slots its
// callers use are known.
class c_tNetControl_8D00
{
public:
	virtual void fn_vtbl_00();
	virtual void fn_vtbl_04();
	virtual void fn_vtbl_08();
	virtual void fn_vtbl_0C();
	virtual int fn_vtbl_10( int a, fn_005717f7_vector *b, int c );	// HYPOTHESIS: fn_00432a9e lists the sessions with it; 0 on success
	// HYPOTHESIS: opens a session (its name, 0x20000000, the password, a count, the settings and
	// their size); returns 0 on success.
	virtual int fn_vtbl_14( fn_0060f640_str *a, int b, fn_0060f640_str *c, int d, void *e, int f );
	// HYPOTHESIS: joins a session (its record, 0, the password); returns 0 on success.
	virtual int fn_vtbl_18( void *a, int b, fn_0060f640_str *c );
	virtual void fn_vtbl_1C( int a );	// HYPOTHESIS: fn_00431bf8 passes the local player's id
	// HYPOTHESIS: argument types from fn_00433eb7's pushes only.
	virtual void fn_vtbl_20( int a, int *b );
	virtual void fn_vtbl_24( int a, int *b );	// HYPOTHESIS: argument types from fn_00432316's pushes only
	virtual void fn_vtbl_28();
	// HYPOTHESIS: argument types from fn_00433c7e's pushes only.
	virtual void fn_vtbl_2C( int a, fn_0060f640_str *b, short c, int d, int e );
	// HYPOTHESIS: argument types from fn_00433dde's pushes only; fn_00433ca0 tests the result.
	virtual int fn_vtbl_30( int a, c_00432e26 *b );
	virtual void fn_vtbl_34( int a );	// HYPOTHESIS: fn_00431c42 passes the local player's id
	virtual int fn_vtbl_38( std::vector< c_0043127f_src * > *list, int a, int b );
	virtual int fn_vtbl_3C();
	virtual bool fn_vtbl_40();	// HYPOTHESIS: 0x00468c49 tests the result in al
	// HYPOTHESIS: argument types from fn_00433f5c's pushes only.
	virtual int fn_vtbl_44( fn_0060f640_str *a, fn_0060f640_str *b );
	// HYPOTHESIS: argument type unknown; passed through from fn_00433fca.
	virtual void fn_vtbl_48( int a );
	// HYPOTHESIS: argument types from fn_00433fdc's pushes only.
	virtual void fn_vtbl_4C( int a, fn_0060f640_str *b );
	virtual void fn_vtbl_50();
	virtual void fn_vtbl_54( int a );	// HYPOTHESIS: fn_00434042 passes the local player's id
	// HYPOTHESIS: argument types from fn_00433e51's pushes only.
	virtual int fn_vtbl_58( fn_0060f640_str *a, fn_0060f640_str *b, fn_0060f640_str *c, bool *d, int e );
	virtual void fn_vtbl_5C();
	virtual int fn_vtbl_60( int a );	// HYPOTHESIS: fn_00433eb7 passes 0 or 1 and tests the result
	virtual void fn_vtbl_64();
	virtual void fn_vtbl_68();
	virtual void fn_vtbl_6C( int n );
	virtual void fn_vtbl_70();
	// HYPOTHESIS: fn_00431917 passes the session type and a flag of the object at 0x0090b730.
	virtual void fn_vtbl_74( c_0043127f_src_name *a, bool b );
	virtual void fn_vtbl_78( fn_0060f640_str *a, fn_0060f640_str *b );	// HYPOTHESIS: fn_004319c0 passes the player's name
	virtual void fn_vtbl_7C();
	virtual void fn_vtbl_80();
	virtual void fn_vtbl_84( tSFCCallback *a );	// HYPOTHESIS: fn_00431917 passes the callback
	virtual void fn_vtbl_88( std::vector< c_tNetControl_8CC4_entry > *a, fn_0060f640_str *b );	// HYPOTHESIS: fn_004329af lists the ports with it
	virtual void fn_vtbl_8C();
	virtual void fn_vtbl_90();
	virtual void fn_vtbl_94();
	// HYPOTHESIS: argument types unknown; both are passed through from fn_004317ce.
	virtual void fn_vtbl_98( int a, int b );
	// HYPOTHESIS: argument types unknown; both are passed through from fn_004317eb.
	virtual void fn_vtbl_9C( int a, int b );
	// HYPOTHESIS: argument type unknown; passed through from fn_00431808.
	virtual void fn_vtbl_A0( int a );
#ifdef c_tNetControl_8D00_DESTRUCTOR
	// MATCH-ONLY: the base destructor whose unwind state 0x0060f950 has; only that unit sets the
	// switch. One of the slots above holds the virtual one; which is not known.
	~c_tNetControl_8D00() {}
#endif
};

class tNetControl
{
public:
	tNetControl();
	virtual ~tNetControl();
	// HYPOTHESIS: sets field_10 to field_11 plus an offset, kept within 1..6 (6 otherwise).
	void fn_00431159( unsigned char n );
	void fn_00431200();
	void fn_00431227();
	void fn_0043124e();
	void fn_0043127f();
	// HYPOTHESIS: finds the node in the field_8CB8 list with the given id, or 0.
	c_0043127f_node *fn_004314f5( int id );
	// HYPOTHESIS: finds the node in the field_8CB8 list whose field_70 equals the argument, or 0.
	c_0043127f_node *fn_00431523( int id );
	c_0043127f_node *fn_00431551();
	void fn_00431571();
	void fn_004315ee();
	void fn_004316cf();
	void fn_00431708();
	void fn_00431ee0();
	int fn_004317bd();
	bool fn_004317c3();	// HYPOTHESIS: returns a flag (tested in al)
	void fn_004317ce( int a, int b );
	void fn_004317eb( int a, int b );
	void fn_00431808( int a );
	void fn_004321fd( int n );
	bool fn_00432597();	// HYPOTHESIS: returns a flag (tested in al)
	int fn_004326a4();
	int fn_004324ab();	// HYPOTHESIS: 0x0060cb1b passes the result as the player number
	void fn_00431821();
	bool fn_0043268d();	// HYPOTHESIS: returns a flag (tested in al)
	const char *fn_00432f5a();	// HYPOTHESIS: 0x00461c67 builds a tString from the result
	void fn_00431bf8();	// HYPOTHESIS: 0x00461c67 calls it unless fn_004326a4 returns 3 or 4
	void fn_00431c42();	// HYPOTHESIS: like fn_00431bf8, through slot 13 of field_8D00
	void fn_00431917();
	bool fn_004319c0();	// HYPOTHESIS: opens a session; returns a flag in al, which 0x0047a6de tests
	void fn_00433d8a();	// 0x00534fc1 calls it with gNetControl in ecx and no arguments
	c_0043257a_node *fn_0043257a();
	// HYPOTHESIS: returns a vector of 0xc-byte entries, each named by a C string ("COM%d").
	std::vector< c_004329af_entry > *fn_004329af();
	void fn_0043258a( int n );
	bool fn_004325a9( int n );	// HYPOTHESIS: returns a flag (kept in bl)
	// HYPOTHESIS: the string is passed by reference, then an optional second string (0x00468c49
	// passes the modem address, 0x0046860d none); returns a flag (stored from al).
	bool fn_004326aa( const tString &s, const tString *t );
	// 0x00472a84 calls it with gNetControl in ecx and tests al. It clears the byte at 0x008f5b89
	// under the lock at 0x008fe8d8 and says whether it was set; it never reads this.
	bool fn_00432470();
	// 0x00472136 calls it with gNetControl in ecx; it reads field_8D00 and returns the static
	// record at 0x008f59c8. HYPOTHESIS: the record's type; 0x0043244f reads a short at +0xde and
	// 0x00472136 ten bytes at +0xe0.
	char *fn_00432cea();
	// HYPOTHESIS: (name, value, then three strings); all passed by reference after the first.
	bool fn_004327a7( const char *name, const tString &a, const tString &b, const tString &c, const tString &d );
	bool fn_0043289d();	// sets al on return
	bool fn_00432a9e( int n );	// HYPOTHESIS: argument and return types, from 0x00432cce's push and store
	// HYPOTHESIS: sets the player's field_6C, then the byte at 0x008f5b89 under the lock.
	void fn_00432fcf( int aPlayer, unsigned char aValue );
	// HYPOTHESIS: like fn_00431e6e, and stores the player the event is about (0x0047ad51 streams it as a long).
	int fn_00431e04( long *aPlayer );
	int fn_00431e3c();	// HYPOTHESIS: like fn_00431e6e, for another kind of event (0x004ada57 acts on 3)
	int fn_00431e6e();	// HYPOTHESIS: returns the next connection event, 0 when none
	// HYPOTHESIS: each sets one field of the player's node (field_70, field_74, field_7C, field_90),
	// then the byte at 0x008f5b89 under the lock at 0x008fe8d8.
	void fn_00433033( int aPlayer, int aValue );
	void fn_0043307e( int aPlayer, int aValue );
	void fn_004330c9( int aPlayer, int aValue );
	void fn_0043316c( int aPlayer, int aValue );
	// HYPOTHESIS: for a player who joined: rejects one whose address is in the list at field_8CF0,
	// then sends it every other player's information. The symbol table calls this
	// tNetMsg::~tNetMsg, from the message's vtable.
	void fn_00433685( int aPlayer );
	// HYPOTHESIS: sends a line of session chat: "/name text" goes to that player only, "/team text"
	// or a team letter to one team, and anything else to every player (the sender's team only when
	// the flag is set). The symbol table calls this tNetMsg::~tNetMsg, from the message's vtable.
	void fn_0043386b( int aPlayer );	// 0x00473302 calls it before it rejects the player
	void fn_004338f8( tString &aText, bool aTeamOnly, char aKind );
	bool fn_0043301a();	// HYPOTHESIS: says whether every player's field_6C is set
	void fn_00433114( int aPlayer, int aValue1, int aValue2 );	// HYPOTHESIS: argument types unknown
	void fn_0043363a( int aPlayer, unsigned char aValue );	// HYPOTHESIS: argument type unknown
	// HYPOTHESIS: adds a line of chat from a player to the text, with the player's name before it
	// unless the flag is set, and passes it to the chat's buffer of lines.
	void fn_00433b8b( int aPlayer, tString aLine, bool aNoName, int aValue, tString *aText );
	// HYPOTHESIS: copies the settings of the session with the given name (the current one when 0).
	bool fn_00433ca0( fn_004309ad_Object *aSettings, const char *aName );
	bool fn_00433dde();	// HYPOTHESIS: returns a flag (kept in bl)
	void fn_00433c46();
	void fn_00433c7e( int a, short b );	// HYPOTHESIS: the first type
	void fn_00434042();	// 0x0047a6de calls it with gNetControl in ecx and no arguments
	void fn_00433f3e();	// 0x0046ed6a and 0x0045bed7 call it with gNetControl in ecx and no arguments
	// HYPOTHESIS: vtable slot 5, declared plain until slots 1..4 are known; keeps the larger value.
	void fn_00433f49( unsigned int n );
	void fn_00433fca( int a );	// HYPOTHESIS: argument type unknown
	// HYPOTHESIS: argument types from the pushes of 0x0045bed7 only; the first is a c_str(). It
	// returns a byte: al is cleared on one path and holds 0x004584d9's int, not normalized, on the other.
	unsigned char fn_004343b4( const char *a, const char *b, int c );
	// HYPOTHESIS: sets the flag when a result is ready; returns nonzero on success.
	int fn_00432cce( bool *ready, int n );
	bool fn_0043290e( const tString &s );	// sets al on return
	// Vtable slots 5 and 6, declared plain as 0x00433f49 is; 0x00469979 calls them to pause and resume.
	void fn_00434289();
	void fn_004342ad();
	// HYPOTHESIS: each sets its own flag and then field_8D04; names are unknown.
	float fn_004343a3();	// HYPOTHESIS: returns field_C when field_8 is set, else zero
	void fn_0043454b( const tString &s );	// HYPOTHESIS: sets field_8D08 and then field_8D04
	void fn_0043452d();
	void fn_0043453c();
	unsigned char fn_00434439( const char *name );	// HYPOTHESIS: takes a recording's file name; returns a flag
	// HYPOTHESIS: whether a queued message is of kind 0x12. MATCH-ONLY: only its own unit declares it.
#ifdef TNETCONTROL_FN_00431EA9
	bool fn_00431ea9( void *aMessage );
#endif
	bool fn_00434568();
	bool fn_0043456f();	// HYPOTHESIS: returns a flag (tested in al)
	bool fn_00434576();	// HYPOTHESIS: returns a flag
	tString &fn_0043457d();	// HYPOTHESIS: returns a string compared with ""
	int fn_00431c7f();	// HYPOTHESIS: 0x0047685b tests the result against zero
	int fn_00431c79();	// HYPOTHESIS: 0x0047685b passes the result as the player number
	bool fn_00433e51();	// HYPOTHESIS: returns a flag (0x0047ba63 tests al)
	int fn_00433f5c( const char *a );	// HYPOTHESIS: argument and return types
	void fn_00433fdc( int a, const char *b );	// HYPOTHESIS: argument types
	bool fn_00433eb7();	// HYPOTHESIS: returns a flag (0x00473e87 tests al)
	// HYPOTHESIS: (message, command, destination, time); 0x00413541 passes 0.0 as the time.
	void mQueueMsg(tNetMsg *aMsg, int aCommand, int aDestination, double aTime);
	// HYPOTHESIS: (message, command, player, destination, time); sends to one player's entry
	// at 0x008f5b48 instead of every player.
	void mQueueMsg(tNetMsg *aMsg, int aCommand, int aPlayer, int aDestination, double aTime);
#ifdef TNETCONTROL_FN_004342EB
	// MATCH-ONLY: declared for unsorted/fn_00458736.cpp alone, as this header is widely included.
	// HYPOTHESIS: the next message that has arrived, or 0; its size goes to the argument unless null.
	const unsigned char *fn_004342eb( unsigned long *aSize );
	// HYPOTHESIS: sets four values of a player.
	void fn_004331ba( int aPlayer, int aValue1, int aValue2, int aValue3, char aValue4 );
#endif

	// HYPOTHESIS: field types are from the constructor's stores only; names are unknown.
	// The double at +0x8d38 aligns the class to 8, so the vfptr slot is padded to +0x8.
	unsigned char field_8;
	float field_C;
	unsigned char field_10;
	unsigned char field_11;
	unsigned char field_12[ 0x8cb4 - 0x12 ];
	int field_8CB4;
	int field_8CB8;
	int field_8CBC;
	int field_8CC0;
	std::vector< c_tNetControl_8CC4_entry > field_8CC4;
	int field_8CD4;
	int field_8CD8;
	int field_8CDC;
	int field_8CE0;
	int field_8CE4;
	int field_8CE8;
	float field_8CEC;
	fn_005717f7_vector field_8CF0;	// HYPOTHESIS: a vector of pointers: destroyed through 0x00571a7a
	c_tNetControl_8D00 *field_8D00;
	bool field_8D04;
	bool field_8D05;
	bool field_8D06;
	tString field_8D08;
	unsigned char field_8D30;
	double field_8D38;
};

// The network control object at 0x008f5b98.
extern tNetControl gNetControl;

#endif	// tNetControl_h
