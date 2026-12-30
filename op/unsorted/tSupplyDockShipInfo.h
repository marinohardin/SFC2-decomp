//	tSupplyDockShipInfo.h: tSupplyDockShipInfo, one owned ship's page of the supply dock with
//	its four item panels.
// Evidence:  RTTI names the class and its destructor (0x00487be4); vtable 0x0079fdc0 has one
//            slot (0x00487f84); the layout from the constructor's stores (0x00487784); the class
//            was declared in Source/states/SupplyDockItem.cpp (original file unknown)

#ifndef tSupplyDockShipInfo_h
#define tSupplyDockShipInfo_h 1

#include <string>
#include "Tiger/tstring.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/tStoresState.h"
#include "unsorted/tStoresState__tFighterInfo.h"
#include "unsorted/tSupplyDockItem.h"
#include "unsorted/tValueI.h"

// HYPOTHESIS: vtable 0x0079fdc0 has one slot (0x00487f84); layout from the constructor's stores.
class tSupplyDockShipInfo
{
public:
	// The validate text names the limit tSupplyDockShipInfo::kMaxDisplayableOwnedShips.
	enum { kMaxDisplayableOwnedShips = 3 };

	tSupplyDockShipInfo( long arg1, long arg2, long arg3, long shipIndex, long arg5, long arg6, long arg7, const char *arg8, const char *arg9, long arg10, const tStoresState::tItemRates& arg11, long arg12, long arg13 );
	~tSupplyDockShipInfo();

	// Arguments follow the call to m08.fn_004d269b at 0x00487f84.
	virtual void vfunction1( void *a, bool b );
	void dc_ResetShownItemPanel();
	long dc_GetTotalCost();
	// HYPOTHESIS: 0x00484e77 passes a stores state and adds the result to the total cost.
	long dc_GetTotalCostAndStores( tStoresState *stores );
	long dc_SelectShip( long panel );
	void dc_SetSelected( unsigned char selected );
	long dc_GetShownItemPanel();
	long fn_00487de4( long panel );
	long dc_GetRepairCost();
	void dc_SetRepairCost( long cost );
	long dc_GetTradeInValue();
	void dc_EnableTradeIn( long enabled );
	// HYPOTHESIS: 0x00487e4c passes arg1 and the value of m220.
	void dc_SetTradeInValue( long enabled, long value );
	std::string dc_GetShipName();
	long dc_GetShipID();
	long dc_ShowItemPanel( long panel );
	void dc_HideShownItemPanel();

	long m04;
	tObject_0045e574 m08;
	tShipSystemMask m6c;
	tSupplyDockItem *m15c[4];
	long m16c;
	long m170;
	long m174;
	tValueI< tString > m178;
	long m1b8;
	long m1bc;
	tStoresState::tItemRates m1c0;
	// HYPOTHESIS: the constructor leaves these two words alone; the item rates end at +0x218.
	long m218;
	long m21c;
	long m220;
	long m224;
};
typedef char tSupplyDockShipInfo_size_is_0x228[ sizeof( tSupplyDockShipInfo ) == 0x228 ? 1 : -1 ];

#endif // tSupplyDockShipInfo_h
