//	unsorted/tMetaClientPanel.h
//
//	tMetaClientPanel, the base of the metaclient's panels (tMetaClientNewsPanel,
//	tMetaClientMissionPanel, tMetaClientShipPanel, tMetaClientSupplyDockPanel,
//	tMetaClientChatPanel, tPlayerInfoPanel, tMetaClientHelpListPanel and others). Its functions
//	are in unsorted/tMetaClientPanel.cpp and unsorted/fn_00600F8D.cpp.
//
//	Name from the exe's RTTI (.?AVtMetaClientPanel@@). Its vtable 0x007b619c keeps tRelay's
//	(0x007b49bc) slots 0 to 2 and 4 to 13, replaces slot 3 and the destructor (slot 10,
//	0x006075c6) and adds slots 14 to 20, so tRelay is the base. The constructor is 0x0060757e,
//	the destructor 0x006075e2.

#if !defined( tMetaClientPanel_h )
#define tMetaClientPanel_h

#include "Common/BaseTypes.h"
#include "unsorted/tRelay.h"

class tPanelMgr;

class tMetaClientPanel : public tRelay
{
public:
	tMetaClientPanel();								// STARFLEETOP 0x0060757e
	virtual ~tMetaClientPanel();					// STARFLEETOP 0x006075e2
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tMetaClientPanel* scalar_deleting_destructor( unsigned char flags );

	// Slot 3 is 0x005eff00, a body the linker shares with tMissionRelayC.
	virtual bool	fn_slot3( void );

	// The slots this class adds, numbered from 0 as tDataHandler's are.
	// Slot 14 (0x00600f8d) returns at once and pops 0x20 bytes; tPlayerInfoPanel's (0x005fec24)
	// and tMetaClientNewsPanel's (0x005df3bc) take the same eight words.
	// HYPOTHESIS: their types are not recovered.
	virtual void	fn_slot14( long, long, long, long, long, long, long, long );
	// Slot 15 is 0x005d80e0, an empty body the linker shares with other classes.
	virtual void	fn_slot15( void );
	// Slots 16 (0x006076ea) and 17 (0x006076f0, shared) return 600 and 800; tPlayerInfoPanel's
	// slot 18 (0x005feaf3) passes them on as two long arguments.
	virtual long	fn_slot16( void );
	virtual long	fn_slot17( void );
	// Slots 18 and 19 share one body, 0x005ed4f7.
	// HYPOTHESIS: no argument and no result, as the derived panels' overrides.
	virtual void	fn_slot18( void );
	virtual void	fn_slot19( void );
	// Slot 20 (0x006076cf) stores its one argument's low byte and hands it to two members.
	// HYPOTHESIS: a bool; only that body confirms it.
	virtual void	fn_slot20( bool arg );

	// HYPOTHESIS: set and clear field_d4 under the optex, then call slot 18 or 19; public, since
	// tPanelMgr::vfunction4 calls the second.
	void	dc_EnterPanel();
	void	dc_LeavePanel();

protected:
	// HYPOTHESIS: the panel manager; tMetaClientMissionPanel's slot 14 (0x005ed106) calls 0x00609ecc on it.
	tPanelMgr*	field_d0;
	// Two flags the constructor clears and sets; slot 20 stores its argument in the second.
	// tPlayerInfoPanel's first member is at +0xd8.
	// HYPOTHESIS: the types, from the byte stores.
	bool	field_d4;
public:
	// HYPOTHESIS: read the two flags; no caller is known.
	bool	dc_IsEntered();
	bool	dc_IsButtonEnabled();
protected:
	bool	field_d5;
};

typedef char tMetaClientPanel_size_is_0xd8[sizeof(tMetaClientPanel) == 0xd8 ? 1 : -1];

#endif
