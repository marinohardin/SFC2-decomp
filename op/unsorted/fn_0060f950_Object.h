//	fn_0060f950_Object.h: the class of the global at 0x00c3b478, which 0x0060f950 constructs and
//	0x00610000 destroys, and its maps.

#ifndef fn_0060f950_Object_h
#define fn_0060f950_Object_h

#include <list>
#include <vector>

#include "unsorted/MapObject.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_0060fd00_tree.h"
#include "unsorted/fn_006137d0_Tree.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_00614270_owner.h"
#include "unsorted/fn_006141b0_class.h"
#include "unsorted/tJobManager.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_00432c88_Object.h"

#include "unsorted/fn_00613850_tree.h"

// MATCH-ONLY: the library's constructor and destructor as specializations: the constructor calls
// _Init by its address, always expanded in 0x0060f950, and no copy of the destructor is emitted.
template<> __forceinline fn_0060fd00_imp::_Tree( const std::less<char>& _Parg, bool _Marg, const std::allocator<eMapObjectType>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	( (fn_00613850_tree *)this )->fn_00613850();
}
// MATCH-ONLY: its iterator's _Inc, by the shared copy the original calls (0x00613c70); here, so that
// every copy of the destructor (0x006127d0) names the same one.
template<> inline void fn_0060fd00_imp::iterator::_Inc()
{
	( (fn_00613c70_tree::iterator *)this )->_Inc();
}
#ifndef fn_0060f950_Object_TREE_DESTRUCTOR_BODY	// MATCH-ONLY: VC6 emits no body for one declared first
template<> fn_0060fd00_imp::~_Tree();	// 0x006127d0
#endif

class fn_0060fd00_map : public fn_0060fd00_tree<fn_0060fd00_map>
{
public:
	void	fn_0060fd00();
	void	fn_006137d0( _Nodeptr root );
	void	eraseRight( _Nodeptr root ) { fn_006137d0( root ); }
	// MATCH-ONLY: the library's range erase, which 0x0060f950 expands, with its _Erase by the
	// claimed name; __forceinline because VC6 leaves the plain form a call there.
	__forceinline iterator	eraseAll( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
			{
				// MATCH-ONLY: first++, by the shared _Inc the original calls (0x00613c70).
				iterator next = first;
				( (fn_00613c70_tree::iterator *)&first )->_Inc();
				erase( next );
			}
			return first;
		}
		else
		{
			( (fn_006137d0_Tree *)this )->fn_006137d0( (fn_006137d0_Node *)_Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
		}
	}
};

class fn_0060fdc0_map : public fn_0060fd00_tree<fn_0060fdc0_map>
{
public:
	void	fn_0060fdc0();
	void	eraseRight( _Nodeptr root ) { _Erase( root ); }
};

#include "unsorted/fn_0060fe80_map.h"
#include "unsorted/fn_0060ff40_map.h"

#ifdef fn_0060f950_Object_DESTRUCTOR
// MATCH-ONLY: for 0x00610000, which expands the first map's ~_Tree and calls that of the other
// three: the library's ~_Tree written out, with the range erase (0x00612d10) and the begin()
// (0x006dc5c0) by the names the symbol table has for them.
typedef std::map<long, long>::_Imp fn_00612d10_erase_tree;
template<> fn_00612d10_erase_tree::iterator fn_00612d10_erase_tree::erase( iterator first, iterator last );

class fn_00612d10_tree
{
public:
	typedef fn_00612d10_erase_tree::iterator iterator;

	~fn_00612d10_tree() { destroy(); }
	iterator	end() { return *(iterator *)&m_head; }
	void	freeNode( void *node ) { m_allocator.deallocate( node, 1 ); }
	void	destroy()
	{
		( (fn_00612d10_erase_tree *)this )->erase( *(iterator *)&( (fn_006dc5c0_tree *)this )->begin(), end() );
		freeNode( m_head );
		m_head = 0, m_size = 0;
		freeNode( m_nil );
		m_nil = 0;
	}

	std::allocator<long>	m_allocator;
	void	*m_head;
	void	*m_nil;
	bool	m_multi;
	unsigned int	m_size;
};
typedef fn_00612d10_tree	fn_0060f950_map5c;

// MATCH-ONLY: the ~_Tree of the other three maps, each a body of its own that calls its map's _Erase
// (0x00613280, 0x00613810, 0x006138b0).
class fn_006127d0_members
{
	std::allocator<void*>	m_allocator;
	void	*m_head;
	void	*m_nil;
	bool	m_multi;
	unsigned int	m_size;
};
class fn_006127d0_tree : public fn_006127d0_members { public: ~fn_006127d0_tree(); };
class fn_006128a0_tree : public fn_006127d0_members { public: ~fn_006128a0_tree(); };
class fn_00612950_tree : public fn_006127d0_members { public: ~fn_00612950_tree(); };
typedef fn_006127d0_tree	fn_0060f950_map80;
typedef fn_006128a0_tree	fn_0060f950_map94;
typedef fn_00612950_tree	fn_0060f950_map11c;

// MATCH-ONLY: the range erase of the map at +0x11c (0x00612dc0), under the name the library's
// template gives it for an unsigned key. HYPOTHESIS: the value type, one dword.
typedef std::map<unsigned long, void*>::_Imp fn_00612dc0_erase_tree;
template<> fn_00612dc0_erase_tree::iterator fn_00612dc0_erase_tree::erase( iterator first, iterator last );
#else
typedef fn_0060fd00_map	fn_0060f950_map5c;
typedef fn_0060fdc0_map	fn_0060f950_map80;
typedef fn_0060fe80_map	fn_0060f950_map94;
typedef fn_0060ff40_map	fn_0060f950_map11c;
#endif

class fn_00613f80_Target;
class tNetSessionBase;
struct fn_0060f950_Entry;	// HYPOTHESIS: an element of the list at +0xb0; its type is not known

// MATCH-ONLY: the library's ~list, with the erase under its shared name (0x00612ac0).
typedef std::list< tJobManager::tJob > fn_00612ac0_list;
template<> fn_00612ac0_list::iterator std::list< tJobManager::tJob >::erase( iterator first, iterator last );
template<> inline std::list< fn_0060f950_Entry* >::~list()
{
	fn_00612ac0_list* self = (fn_00612ac0_list*)this;
	self->erase( self->begin(), self->end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// HYPOTHESIS: a global at 0x00c3b478 of an unnamed class; its constructor 0x0060f950 and destructor 0x00610000 are out of line.
// Its vtable (0x007b64a8) has room for the 41 slots of c_tNetControl_8D00, and 0x0060f880 returns
// the object as one. The members' types are read from the constructor and the destructor; which map
// is of which type follows the order of the maps' destructors.
class fn_0060f950_Object : public c_tNetControl_8D00
{
public:
	fn_0060f950_Object();
	~fn_0060f950_Object();
	fn_0060f950_Object* fn_0060fce0( unsigned char flags );
	// Fills the list with the names of the valid connections; returns 0 on success.
	long fn_00610250( std::vector< c_004329af_entry >* list );
	// HYPOTHESIS: slot 2 of the vtable, which 0x004325a9 calls with a connection's name; returns 0
	// on success and 8 when a connection is already chosen.
	int fn_006104d0( fn_0060f640_str* name );
	// HYPOTHESIS: slot 5 of the vtable, which opens a session: its name, a value this does not
	// read, the password, a count, the settings and their size. Returns 0 on success.
	long fn_00610860( fn_0060f640_str* name, int b, fn_0060f640_str* password, int d, void* e, int f );
	// HYPOTHESIS: slot 6 of the vtable, which joins the session with the given id; it does not read
	// the second argument. Returns 0 on success.
	long fn_00610a00( const GUID* guid, int b, fn_0060f640_str* password );
	// HYPOTHESIS: slot 7 of the vtable, which leaves the session as the player with the given number.
	long fn_00610b80( long number );
	// HYPOTHESIS: adds the session's id to the list at +0x13c, which 0x00610a00 refuses to join, and
	// leaves the session as the player with the given number. The return type is not known.
	void fn_00610d20( long number );
	// HYPOTHESIS: copies the description of the session with the given id, this one or one of the
	// list at +0x70. Returns 0 on success.
	long fn_00611000( const GUID* guid, tNetSessionBase* session );
	// HYPOTHESIS: slot 11 of the vtable, which changes the session's flags and player limit.
	long fn_00610f50( int a, fn_0060f640_str* b, unsigned short c, int d, int e );
	// HYPOTHESIS: slot 14 of the vtable (fn_vtbl_38), which lists the players of the session with the
	// given id, or of this one when there is none. It does not read the last argument.
	long fn_006111e0( std::vector< c_0043127f_src* >* list, GUID* guid, int c );
	// HYPOTHESIS: finds a player by name in the session with the given id; 0 when there is none.
	int fn_00611670( GUID* guid, fn_0060f640_str* name );
	// HYPOTHESIS: starts COM and reads the network settings from the game's settings file. Returns 0
	// on success.
	int fn_00611770();
	// HYPOTHESIS: handles messages for at least the given time, in the unit of 0x00614330.
	int fn_006118a0( int time );
	// HYPOTHESIS: sends data to a player (0 for all with this one, -1 for all others). It does not
	// read the last argument.
	long fn_00611af0( int to, int from, const void* data, unsigned long size, int e, int kind, int g );
	// HYPOTHESIS: looks for sessions, a second time when the first search succeeds, and tells the
	// object at +0xbc how it went. Returns the first search's result.
	long fn_00611eb0();
	// HYPOTHESIS: its callee, which lists the sessions; the types are from its pushes only, and the
	// list's elements are not known beyond having no destructor.
	long fn_006149b0( std::vector< void* >* list, unsigned long flags, char* c, const char* d, int e );
	// HYPOTHESIS: fills in the chosen connection's address from the device's name, the address or
	// phone number and the port, then opens the connection.
	long fn_00611f90( fn_0060f640_str* device, fn_0060f640_str* address, int port );
	// HYPOTHESIS: its callee, which takes the kind of connection.
	long fn_00614630( int kind );
	// HYPOTHESIS: the callees of 0x00611670, 0x00611770 and 0x006118a0 to 0x00611eb0; the types are from their pushes only.
	void fn_00617e60( const void* data, unsigned long size );
	void fn_00617eb0();
	int fn_006183a0( const char* section, const char* key );
	int fn_00618480( int player );
	// HYPOTHESIS: the callees of 0x006111e0; the types are from its pushes only.
	long fn_00615140( GUID guid, unsigned long flags, int c );
	void fn_00617fb0( std::vector< c_0043127f_src* >* list, c_0043127f_src* player );
	// HYPOTHESIS: the callees of slots 5 and 11; the types are from their pushes only.
	long fn_00614f10( fn_0060f640_str* name, fn_0060f640_str* password, char* c, int d, void* e, int f );
	// HYPOTHESIS: opens the session the description names (flags 2 to create, 1 to join), then reads
	// its description back and keeps its id.
	long fn_00614d70( void* sessionInfo, unsigned long flags );
	void fn_00618290();
	// HYPOTHESIS: joins the session with the given id; it does not read this.
	long fn_00615060( const GUID* guid, char* password );
	// HYPOTHESIS: closes the session: cancels the messages, waits until both message queues are
	// empty, closes the DirectPlay object and forgets the players and the session's id.
	void fn_00615390( int a );
	// HYPOTHESIS: destroys a player and forgets its record; the map compares the ids unsigned.
	void fn_00615a00( unsigned long player );
	// HYPOTHESIS: reads a player's short and long name.
	void fn_00615c10( int player, fn_0060f640_str* shortName, fn_0060f640_str* longName );
	// HYPOTHESIS: sets a player's short name and keeps its long one.
	void fn_00615d00( int player, fn_0060f640_str* shortName );
	// HYPOTHESIS: the other callees of 0x00615390; the types are from its pushes only.
	void fn_00617140( std::vector<int>* list );
	void fn_00617210( fn_0060fdc0_map* players );
	void fn_0061a610();
	// HYPOTHESIS: creates a player with the given name and flags, and keeps the first one's record as
	// this machine's. It does not read the second argument. Returns the player's number.
	int fn_00615520( fn_0060f640_str* name, fn_0060f640_str* b, bool c, int flags );
	// This machine's first address; 0x00615520 calls it on itself, and it does not read the object.
	bool fn_00618420( unsigned long* pAddress );
	// HYPOTHESIS: lists the groups of the session with the given id into the map at +0x94.
	long fn_00615e00( GUID guid, unsigned long flags );
	// HYPOTHESIS: creates a group with the given name and flags, and keeps its id and name.
	long fn_00615ec0( const fn_0060f640_str& name, int b, fn_00614270_owner* c );
	long fn_00615ff0( int a, int b );
	long fn_00617960( long hr );
	// HYPOTHESIS: slot 23 of the vtable; it does not read the argument.
	long fn_00612710( int a );
	// HYPOTHESIS: slot 22 of the vtable (fn_vtbl_58): reads the lobby's connection settings, sets the
	// most players, and gives the names, the password and whether this machine creates the session.
	long fn_00612580( fn_0060f640_str* sessionName, fn_0060f640_str* password, fn_0060f640_str* playerName, bool* isHost, int maxPlayers );
	// HYPOTHESIS: slot 24 of the vtable (fn_vtbl_60): connects through the lobby and creates the player.
	long fn_00612680( bool isHost );
	// HYPOTHESIS: slots 36 and 40 of the vtable (0x007b6538 and 0x007b6548 hold their addresses).
	long fn_00612390();
	long fn_00612560( long* value );
	void fn_00617cd0( fn_00613f80_Target* desc, int d, int e );
	void fn_00618560();
	// HYPOTHESIS: small members, placed on this class by the offsets they use; 0x00610f20 and
	// 0x00610f30 leave their first argument unread.
	long fn_00610810();
	long fn_00610f20( int unused, fn_00432c88_Object** out );
	long fn_00610f30( int unused, long* out );
	int fn_006115d0();
	bool fn_006115e0();
	long fn_00611c20( int value );
	// HYPOTHESIS: takes the oldest message from the queue: the numbers of the players it is to and
	// from (0 for none), its data and its size. It does not read the first two arguments. Returns
	// 0x835 when a player is not known and 0x401 when the buffer is smaller than the message.
	long fn_006119c0( int a, int b, long* to, long* from, void* data, unsigned long capacity, unsigned long* size );
	// HYPOTHESIS: lists the names of the modems or the serial ports, for the kind of connection that
	// is chosen; it does not read the second argument.
	long fn_00611c30( std::vector< c_004329af_entry >* list, int unused );
	// HYPOTHESIS: lists sessions with flags chosen by the last argument; the first is not read.
	long fn_00610820( int unused, std::vector< void* >* list, bool flag );
	// HYPOTHESIS: creates a player with the flags 0x200.
	int fn_006115f0( fn_0060f640_str* name, fn_0060f640_str* b );
	// HYPOTHESIS: destroys the player with the given number.
	long fn_00611610( long number );
	// HYPOTHESIS: sets the short name of the player with the given number.
	long fn_00611640( long number, fn_0060f640_str* name );
	// HYPOTHESIS: marks this machine's record and sends its data; it does not read the argument.
	long fn_00611750( int unused );
	// HYPOTHESIS: its callee's arguments are this machine's player, 0 and 10.
	long fn_00611960();
	// HYPOTHESIS: keeps the two strings at +0xc0 and +0xcc.
	long fn_00611990( fn_0060f640_str* a, fn_0060f640_str* b );

	bool				field_04;
	fn_00432c88_Object	field_08;
	fn_00614270_owner	field_18;
	int					field_40;
	int					field_44;
	int					field_48;
	std::vector<c_004329af_entry>	field_4c;
	fn_0060f950_map5c	field_5c;
	std::vector<int>	field_70;
	fn_0060f950_map80	field_80;
	fn_0060f950_map94	field_94;
	int					field_a8;
	int					field_ac;	// HYPOTHESIS: a block of memory, freed by the destructor
	std::list<fn_0060f950_Entry*>	field_b0;
	int					field_bc;
	fn_0060f640_str		field_c0;
	fn_0060f640_str		field_cc;
	fn_006141b0_class	field_d8;
	fn_0060f950_map11c	field_11c;
	bool				field_130;
	int					field_134;
	unsigned char		field_138;	// 0x00611770 stores the low byte of an int
	std::vector<int>	field_13c;
	int					field_14c;
	int					field_150;
	int					field_154;
	float				field_158;
	int					field_15c;
	int					field_160;
	int					field_164;
	CRITICAL_SECTION	field_168;
	CRITICAL_SECTION	field_180;
	CRITICAL_SECTION	field_198;
};

#endif // fn_0060f950_Object_h
