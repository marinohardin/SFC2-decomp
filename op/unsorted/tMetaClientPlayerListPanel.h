#ifndef TMETACLIENTPLAYERLISTPANEL_H
#define TMETACLIENTPLAYERLISTPANEL_H

#include <vector>
#include "Switch/Switch.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/tMetaClientPanel.h"
#include "unsorted/tObject_00583828.h"

class fn_00602e18_message;

// The player list panel. The name and the base are from the exe's RTTI (vtable 0x007b5ed0).
// HYPOTHESIS: the members' types follow the constructor (0x006023c4); their names are not known.
class tMetaClientPlayerListPanel : public tMetaClientPanel
{
public:
	tMetaClientPlayerListPanel();
	virtual ~tMetaClientPlayerListPanel();

	// Name from the exe's RTTI (vtable 0x007b5f48); defined in fn_00603000.cpp.
	class tRemoveItem;
	// Name from the exe's RTTI (vtable 0x007b5f58); defined in
	// tMetaClientPlayerListPanel__tRemoveItem.cpp.
	class tAddRemoveItem;

	void fn_00602670();
	void fn_00602e18(fn_00602e18_message* message );
	void fn_00603aac( int32 param_1 );
	void fn_00603b91( int32 id );
	void fn_00603bfb( int32u id );

protected:
	fn_004d2636_object field_d8;
	// +0x13c: the list control that 0x00603978 removes a record from.
	void* field_13c;
	int32 field_140;
	int32 field_144;
	int32 field_148;
	int32 field_14c;
	// +0x150: the records the panel owns; 0x006032e7 deletes them.
	std::vector< void* > field_150;
	// +0x160, +0x178, +0x190: three locked lists, each built over a new, empty vector.
	tObject_00583828 field_160;
	tObject_00583828 field_178;
	tObject_00583828 field_190;
};

typedef char tMetaClientPlayerListPanel_size_is_0x1a8[ sizeof( tMetaClientPlayerListPanel ) == 0x1a8 ? 1 : -1 ];

#endif
