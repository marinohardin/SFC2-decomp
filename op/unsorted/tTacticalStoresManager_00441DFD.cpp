// Unit:      unsorted/tTacticalStoresManager_00441DFD.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tEntity.h"
#include "unsorted/tTacticalStoresManager.h"
#include "unsorted/tNetMsg_kRemoveItemFromStores.h"
#include "unsorted/tNetMsg_kAddItemToStores.h"
#include "unsorted/tNetMsg_kSetItemInStores.h"
#include "unsorted/tNetMsg_kGetItemAmountFromStores.h"
#include "unsorted/tNetMsg_kGetItemAmountFromStoresAtMark.h"
#include "unsorted/tNetMsg_kClearPreviousStoresTrigger.h"

// HYPOTHESIS: the handlers are claimed on the message classes, but run on this object.
// FUNCTION: STARFLEETOP 0x00441dfd
bool tTacticalStoresManager::fn_00441dfd( tObject_0041018e_arg *header, const unsigned char *buffer )
{
	// The type byte is read signed here, unlike in tEntity's vfunction7.
	switch( (char)header->fType )
	{
	case 0x5f:
		{
			tNetMsg_kRemoveItemFromStores msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kRemoveItemFromStores *)this)->fn_00442913( msg.field_0x4, msg.field_0x8, msg.field_0xc );
		}
		break;
	case 0x60:
		{
			tNetMsg_kAddItemToStores msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kAddItemToStores *)this)->fn_004429a1( msg.field_0x4, msg.field_0x8, msg.field_0xc );
		}
		break;
	case 0x61:
		{
			tNetMsg_kSetItemInStores msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kSetItemInStores *)this)->fn_00442a2d( msg.field_0x4, msg.field_0x8, msg.field_0xc );
		}
		break;
	case 0x62:
		{
			tNetMsg_kGetItemAmountFromStores msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kGetItemAmountFromStores *)this)->fn_00442a5f( msg.field_0x4, msg.field_0x8, msg.field_0xc );
		}
		break;
	case 0x63:
		{
			tNetMsg_kGetItemAmountFromStores msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kGetItemAmountFromStores *)this)->fn_00442a96( msg.field_0x4, msg.field_0x8, msg.field_0xc );
		}
		break;
	case 0x65:
		{
			tNetMsg_kGetItemAmountFromStoresAtMark msg;
			msg.mStreamFrom( buffer );
			// MATCH-ONLY: the original pushes the two flag bytes unwidened, as for byte parameters;
			// the callee is claimed with int ones.
			((tNetMsg_kGetItemAmountFromStoresAtMark *)this)->fn_00442b3b( msg.field_0x4, msg.field_0x8, *(int *)&msg.field_0xc, *(int *)&msg.field_0xd );
		}
		break;
	case 0x66:
		{
			tNetMsg_kClearPreviousStoresTrigger msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kClearPreviousStoresTrigger *)this)->fn_004423ac( msg.field_0x4, msg.field_0x8 );
		}
		break;
	}
	return false;
}
