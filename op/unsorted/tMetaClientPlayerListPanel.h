#ifndef TMETACLIENTPLAYERLISTPANEL_H
#define TMETACLIENTPLAYERLISTPANEL_H

#include <vector>
#include "Switch/Switch.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/tMetaClientPanel.h"
#include "unsorted/tObject_00583828.h"

class fn_00602e18_message;
class tListBox_Base;

// MATCH-ONLY: the units that lock the three lists at the end define TMETACLIENTPLAYERLISTPANEL_WITH_BASES
// to see what they hold; the constructor's unit builds them as plain locked pointers.
#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_BASES
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tAddItem.h"

class fn_00604423_elem;
#endif

// The player list panel. The name and the base are from the exe's RTTI (vtable 0x007b5ed0); the
// destructor (0x006024da) and the constructor (0x006023c4) show the members.
// HYPOTHESIS: the members' types; their names are not known.
class tMetaClientPlayerListPanel : public tMetaClientPanel
{
public:
	tMetaClientPlayerListPanel();
	virtual ~tMetaClientPlayerListPanel();
	virtual void	fn_slot15( void );				// STARFLEETOP 0x00602bc7
	virtual void	fn_slot18( void );				// STARFLEETOP 0x00602914

	// Name from the exe's RTTI (vtable 0x007b5f48); defined in fn_00603000.cpp.
	class tRemoveItem;
	// Name from the exe's RTTI (vtable 0x007b5f58); defined in
	// tMetaClientPlayerListPanel__tRemoveItem.cpp.
	class tAddRemoveItem;

#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_BASES
#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_ADD_ITEM
	// MATCH-ONLY: the nested class hides the vector's name, which 0x00602914 uses unqualified, so
	// only the unit that defines it (unsorted/tMetaClientPlayerListPanel__tAddItem.cpp) sees it.
	class tAddItem;
#endif
	// HYPOTHESIS: adds the characters listed to the panel. The symbol table gives the address as
	// tAddItem's destructor, but 0x00602914 calls it on the panel with the list.
	void fn_00603a5f( ::tAddItem* characters );
	void fn_00602f16( tClientCharacter* character );
#endif
	bool fn_006025f4();
	void fn_00602670();
	void fn_00602afd();
	// HYPOTHESIS: the eight words of the panel's message slot, as tMetaClientPanel::fn_slot14.
	void fn_00602b51( long message, long sender, long item, long type, long, long, long, long );
	void fn_00602e18(fn_00602e18_message* message );
	void fn_00603aac( int32 param_1 );
	void fn_00603b91( int32 id );
	void fn_00603bfb( int32u id );

protected:
	fn_004d2636_object	field_d8;
	// HYPOTHESIS: a list box; the slots called on it are those of tListBox_Base. 0x00603978 removes
	// a record from it.
	tListBox_Base*	field_13c;
	// HYPOTHESIS: the first keys of the list box's plain colours and of the halved ones; +0x144
	// and +0x14c are only seen set to the number of colours.
	int32	field_140;
	int32	field_144;
	int32	field_148;
	int32	field_14c;
#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_BASES
	fn_005717f7_vector	field_150;	// HYPOTHESIS: the records listed
	// HYPOTHESIS: three guarded lists, by what each Delete (0x0060432e, 0x0060435f, 0x00604390)
	// destroys.
	tSingleAccessWrapper< std::vector< fn_00604423_elem > >	field_160;
	tSingleAccessWrapper< fn_005717f7_vector >	field_178;
	tSingleAccessWrapper< ::tAddItem >	field_190;
#else
	// +0x150: the records the panel owns; 0x006032e7 deletes them.
	std::vector< void* >	field_150;
	// +0x160, +0x178, +0x190: three locked lists, each built over a new, empty vector.
	tObject_00583828	field_160;
	tObject_00583828	field_178;
	tObject_00583828	field_190;
#endif
};

typedef char tMetaClientPlayerListPanel_size_is_0x1a8[ sizeof( tMetaClientPlayerListPanel ) == 0x1a8 ? 1 : -1 ];

#endif
