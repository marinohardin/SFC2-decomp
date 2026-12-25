#ifndef TMETACLIENTPLAYERLISTPANEL_H
#define TMETACLIENTPLAYERLISTPANEL_H

#include "Switch/Switch.h"

// HYPOTHESIS: the player list panel. The name is the exe's: RTTI names the nested
// tMetaClientPlayerListPanel::tAddItem and the creator and tRemoveItem name the outer class.
// Only the members the units in this lane use are declared; the other fields are filler.
class fn_00602e18_message;

class tListBox_Base;

// The panel is a tMetaClientPanel; its destructor (0x006024da) shows the base and the members.
// MATCH-ONLY: 0x00602e18 names two of the base's fields through the reduced declaration, so only
// the panel's own unit defines TMETACLIENTPLAYERLISTPANEL_WITH_BASES to see the real one.
#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_BASES
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tAddItem.h"
#include "unsorted/tMetaClientPanel.h"

class fn_00604423_elem;

#define tMetaClientPlayerListPanel tMetaClientPlayerListPanel : public tMetaClientPanel
#endif
class tMetaClientPlayerListPanel
{
#undef tMetaClientPlayerListPanel
public:
#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_BASES
#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_ADD_ITEM
	// MATCH-ONLY: the nested class hides the vector's name, which 0x00602914 uses unqualified, so
	// only the unit that defines it (unsorted/tMetaClientPlayerListPanel__tAddItem.cpp) sees it.
	class tAddItem;
#endif
	virtual ~tMetaClientPlayerListPanel();
	virtual void	fn_slot15( void );				// STARFLEETOP 0x00602bc7
	virtual void	fn_slot18( void );				// STARFLEETOP 0x00602914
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
	void fn_00603bfb( int32u id );

protected:
#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_BASES
	fn_004d2636_object	field_d8;
	// HYPOTHESIS: a list box; the slots called on it are those of tListBox_Base.
	tListBox_Base*	field_13c;
	// HYPOTHESIS: the first keys of the list box's plain colours and of the halved ones; +0x144
	// and +0x14c are only seen set to the number of colours.
	int32	field_140;
	int32	field_144;
	int32	field_148;
	int32	field_14c;
	fn_005717f7_vector	field_150;	// HYPOTHESIS: the records listed
	// HYPOTHESIS: three guarded lists, by what each Delete (0x0060432e, 0x0060435f, 0x00604390)
	// destroys.
	tSingleAccessWrapper< std::vector< fn_00604423_elem > >	field_160;
	tSingleAccessWrapper< fn_005717f7_vector >	field_178;
	tSingleAccessWrapper< ::tAddItem >	field_190;
#else
	int8u field_00[0xac];
	tSmartPtr<nSwitch::tAddress> field_ac;
	int8u field_b0[0x1c];
	nSwitch::tSwitch* field_cc;
	int8u field_d0[0x13c - 0xd0];
	// HYPOTHESIS: a list box; the slots called on it are those of tListBox_Base.
	tListBox_Base* field_13c;
#endif
};

#ifdef TMETACLIENTPLAYERLISTPANEL_WITH_BASES
typedef char tMetaClientPlayerListPanel_size_is_0x1a8[ sizeof( tMetaClientPlayerListPanel ) == 0x1a8 ? 1 : -1 ];
#else
// The extent the declared members reach (field_13c ends at 0x140); not the original's full size.
typedef char tMetaClientPlayerListPanel_size_is_0x140[ sizeof( tMetaClientPlayerListPanel ) == 0x140 ? 1 : -1 ];
#endif

#endif
