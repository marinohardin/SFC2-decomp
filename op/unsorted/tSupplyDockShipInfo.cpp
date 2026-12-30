//	tSupplyDockShipInfo.cpp: tSupplyDockShipInfo's members outside every evidenced unit
//	(original file unknown).

#include "unsorted/tSupplyDockShipInfo.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004d27fa_owner.h"

void fn_004d3306( long arg1 );
long fn_004d33a8( long arg1, long arg2 );

// HYPOTHESIS: per-ship names indexed by the ship index, as in the constructor (0x00487784).
extern const char *g_0084bb1c[3];

// FUNCTION: STARFLEETOP 0x00487be4
tSupplyDockShipInfo::~tSupplyDockShipInfo()
{
	dc_SetSelected( 0 );
	fn_004d3306( (long) g_0084bb1c[m174] );
	for( long i = 0; i < 4; i++ )
	{
		if( m15c[i] )
		{
			delete m15c[i];
			m15c[i] = NULL;
		}
	}
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m15c/m224 uses; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487cb9
void tSupplyDockShipInfo::dc_ResetShownItemPanel()	// called for the "Reset" control
{
	if( m224 != -1 )
		m15c[m224]->vfunction4();
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m15c use; sums slot 6 over the item panels.
// FUNCTION: STARFLEETOP 0x00487cd1
long tSupplyDockShipInfo::dc_GetTotalCost()
{
	long total = 0;
	for( long i = 0; i < 4; i++ )
	{
		if( m15c[i] )
			total += m15c[i]->vfunction6();
	}
	return total;
}

// MATCH-ONLY: slot 4 of tSupplyDockItem (vfunction5) returns a long, but is declared void on the
// class; this view calls it with the return value.
class tSupplyDockItemCostView
{
public:
	virtual long vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual long vfunction5( tStoresState *stores );
};

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m15c use; sums slot 4 over the item panels.
// FUNCTION: STARFLEETOP 0x00487cf8
long tSupplyDockShipInfo::dc_GetTotalCostAndStores( tStoresState *stores )
{
	long total = 0;
	for( long i = 0; i < 4; i++ )
	{
		if( m15c[i] )
			total += ((tSupplyDockItemCostView *)m15c[i])->vfunction5( stores );
	}
	return total;
}

// HYPOTHESIS: each pointer is the first argument to the panel's slot 0.
extern void *g_0084bc40[4];

// FUNCTION: STARFLEETOP 0x00487d25
long tSupplyDockShipInfo::dc_SelectShip( long panel )
{
	long shown = -1;
	for( long i = 0; i < 4; ++i )
	{
		if( m15c[i] && ( i == panel || shown == -1 ) )
			shown = i;
		vfunction1( g_0084bc40[i], m15c[i] != 0 );
	}
	dc_ShowItemPanel( shown );
	dc_SetSelected( 1 );
	return m224;
}

// HYPOTHESIS: m174 and m224 identify the class. Only the low byte of the argument is used.
// FUNCTION: STARFLEETOP 0x00487d9b
void tSupplyDockShipInfo::dc_SetSelected( unsigned char selected )	// the ship's button and its item panel
{
	fn_004d33a8( m174 + 0x11004, selected );
	if( !selected && m224 != -1 )
	{
		dc_HideShownItemPanel();
		m224 = -1;
	}
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m224 use; returns the shown item panel's index.
// FUNCTION: STARFLEETOP 0x00487ddd
long tSupplyDockShipInfo::dc_GetShownItemPanel()
{
	return m224;
}

// HYPOTHESIS: a member of tSupplyDockShipInfo, since it hands its this to dc_ShowItemPanel; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487de4
long tSupplyDockShipInfo::fn_00487de4( long panel )
{
	return dc_ShowItemPanel( panel );
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m1bc use; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487df0
long tSupplyDockShipInfo::dc_GetRepairCost()	// shown in "SD_RepairCost_Ship_<n>"
{
	return m1bc;
}

// HYPOTHESIS: the constructor's per-ship text names (four per ship) and the two per-ship globals
// passed to slot 0; their types are not known.
extern void *g_0084bc00[12];
extern void *g_0084bb34[3];
extern void *g_0084bb40[3];

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m1bc and m174 uses.
// FUNCTION: STARFLEETOP 0x00487df7
void tSupplyDockShipInfo::dc_SetRepairCost( long cost )
{
	m1bc = cost;
	((fn_004d27fa_owner *)&m08)->fn_004d288f( (const char *)g_0084bc00[m174 * 4 + 2] )->fn_004d25af( cost );
	vfunction1( g_0084bb34[m174], m1bc > 0 );
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m220 use and its place in the class's address range; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487e45
long tSupplyDockShipInfo::dc_GetTradeInValue()	// shown in "SD_TradeInValue_Ship_<n>"
{
	return m220;
}

// FUNCTION: STARFLEETOP 0x00487e4c
void tSupplyDockShipInfo::dc_EnableTradeIn( long enabled )
{
	dc_SetTradeInValue( enabled, dc_GetTradeInValue() );
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m220 use. The first argument is handed to
// slot 0 as its flag without a test, so it is read as a bool.
// FUNCTION: STARFLEETOP 0x00487e64
void tSupplyDockShipInfo::dc_SetTradeInValue( long enabled, long value )
{
	m220 = value;
	vfunction1( g_0084bb40[m174], (bool &)enabled );
	((fn_004d27fa_owner *)&m08)->fn_004d288f( (const char *)g_0084bc00[m174 * 4 + 3] )->fn_004d25af( dc_GetTradeInValue() );
}

// HYPOTHESIS: 0x00487eb6 constructs the string result from the value at +0x190.
// FUNCTION: STARFLEETOP 0x00487eb6
std::string tSupplyDockShipInfo::dc_GetShipName()	// bound to "SD_ShipNameText_Ship_<n>"
{
	return std::string( m178.m18.mCharStr() );
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m1b8 use and its place in the class's address range; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487ef8
long tSupplyDockShipInfo::dc_GetShipID()
{
	return m1b8;
}

// HYPOTHESIS: shows the item panel of the given index; m16c and m170 hold names.
// FUNCTION: STARFLEETOP 0x00487eff
long tSupplyDockShipInfo::dc_ShowItemPanel( long panel )
{
	if( panel != -1 && m15c[panel] )
	{
		if( panel == m224 )
			return m224;
		dc_HideShownItemPanel();
		m224 = panel;
		m15c[panel]->vfunction1();
	}
	fn_004d3564( (const char *) m16c, (const char *) m170, m224 + 1 );
	return m224;
}

// HYPOTHESIS: hides the shown item panel before another is shown.
// FUNCTION: STARFLEETOP 0x00487f68
void tSupplyDockShipInfo::dc_HideShownItemPanel()
{
	if( m224 != -1 && m15c[m224] )
		m15c[m224]->vfunction2();
}

// FUNCTION: STARFLEETOP 0x00487f84
void tSupplyDockShipInfo::vfunction1( void *a, bool b )
{
	m08.fn_004d269b( m16c, a, b );
}
