//	fn_006d5c50_owner.h: the class of unsorted/fn_006D5000.cpp and unsorted/fn_006D6000.cpp that
//	keeps three maps and a list of byte blocks under a lock.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d5c50_owner_h
#define fn_006d5c50_owner_h 1

#include <windows.h>
#include <string>

#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006dced0_owner.h"
#include "unsorted/tObject_006dbc70.h"

class tObject_006e3240;
struct fn_006d5c50_node;

// MATCH-ONLY: the map around fn_006dc5c0_tree, whose begin() the original shares (0x006dc5c0).
typedef std::map< nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock > fn_006d5c50_map;

// HYPOTHESIS: a class with a lock, three maps and a list. Whether it is the class of the other
// functions of fn_006D5000.cpp is not known; only the lock at +8 is the same.
class fn_006d5c50_owner
{
public:
	void fn_006d5c50( tObject_006e3240& buffer );
	bool fn_006d5fe0();	// reads the list from its file
	bool fn_006d6230();	// writes the list to its file
	void fn_006d6320( tObject_006e3240& buffer );	// writes the list
	void fn_006d6410( const void* data );	// puts a block of eight bytes at the front of the list
	void fn_006d6540( const void* data );	// takes the block with these bytes out of the list
	void fn_006d6630( long now, long delay );	// takes out the blocks whose time has come

	// MATCH-ONLY: the list by its own type; its size is read as field_ac too.
	tObject_006dbc70& blocks() { return *reinterpret_cast< tObject_006dbc70* >( m_a4 ); }

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0x60 - 0x20 ];
	std::wstring field_60;
	std::wstring field_70;
	std::string field_80;	// the name of the list's file
	fn_006d5c50_map field_90;
	char m_a4[ 0xac - 0xa4 ];	// the list, which ends with field_ac
	unsigned int field_ac;	// the list's size
	char m_b0[ 0xb4 - 0xb0 ];
	fn_006dced0_node* field_b4;	// the second map's head node
	char m_b8[ 0xc8 - 0xb8 ];
	fn_006d5c50_node* field_c8;	// the third map's head node
};

#endif	// fn_006d5c50_owner_h
