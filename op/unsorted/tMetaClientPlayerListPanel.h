#ifndef TMETACLIENTPLAYERLISTPANEL_H
#define TMETACLIENTPLAYERLISTPANEL_H

#include "Switch/Switch.h"

// HYPOTHESIS: the player list panel. The name is the exe's: RTTI names the nested
// tMetaClientPlayerListPanel::tAddItem and the creator and tRemoveItem name the outer class.
// Only the members the units in this lane use are declared; the other fields are filler.
class fn_00602e18_message;

class tListBox_Base;

class tMetaClientPlayerListPanel
{
public:
	bool fn_006025f4();
	void fn_00602670();
	void fn_00602afd();
	// HYPOTHESIS: the eight words of the panel's message slot, as tMetaClientPanel::fn_slot14.
	void fn_00602b51( long message, long sender, long item, long type, long, long, long, long );
	void fn_00602e18(fn_00602e18_message* message );
	void fn_00603aac( int32 param_1 );
	void fn_00603bfb( int32u id );

protected:
	int8u field_00[0xac];
	tSmartPtr<nSwitch::tAddress> field_ac;
	int8u field_b0[0x1c];
	nSwitch::tSwitch* field_cc;
	int8u field_d0[0x13c - 0xd0];
	// HYPOTHESIS: a list box; the slots called on it are those of tListBox_Base.
	tListBox_Base* field_13c;
};

// The extent the declared members reach (field_13c ends at 0x140); not the original's full size.
typedef char tMetaClientPlayerListPanel_size_is_0x140[ sizeof( tMetaClientPlayerListPanel ) == 0x140 ? 1 : -1 ];

#endif
