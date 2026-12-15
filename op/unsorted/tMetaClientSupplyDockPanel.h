//	unsorted/tMetaClientSupplyDockPanel.h
//
//	tMetaClientSupplyDockPanel, the metaclient's supply dock panel. Its functions are in
//	unsorted/tMetaClientSupplyDockPanel.cpp; its creator is in
//	unsorted/tMetaClientSupplyDockPanelCreator.cpp.
//
//	Name from the exe's RTTI (.?AVtMetaClientSupplyDockPanel@@, derived from tMetaClientPanel).
//	Its vtable 0x007b57b4 keeps tMetaClientPanel's (0x007b619c) slots 0 to 2, 5 to 9, 11 to 13,
//	16, 17 and 20, and replaces slots 3 (0x005f5155), 4 (0x005f5222), 14 (0x005f55f4),
//	15 (0x005f5848), 18 (0x005f54c6), 19 (0x005f5594) and the destructor (slot 10, 0x005f4ff2).
//	0x1cc bytes: the creator's operator new (0x005f6d72).

#if !defined( tMetaClientSupplyDockPanel_h )
#define tMetaClientSupplyDockPanel_h

#include "Common/BaseTypes.h"
#include "unsorted/tMetaClientPanel.h"

class tMetaClientSupplyDockPanel : public tMetaClientPanel
{
public:
	tMetaClientSupplyDockPanel();
	virtual ~tMetaClientSupplyDockPanel();			// STARFLEETOP 0x005f500e

	// HYPOTHESIS: the overrides take the base's signatures; their bodies are not written yet.
	virtual bool	fn_slot3( void );					// 0x005f5155
	virtual void	fn_slot4( void );					// 0x005f5222
	virtual void	fn_slot14( long, long, long, long, long, long, long, long );	// 0x005f55f4
	virtual void	fn_slot15( void );					// 0x005f5848
	virtual void	fn_slot18( void );					// 0x005f54c6
	virtual void	fn_slot19( void );					// 0x005f5594

protected:
	// +0xd8: the members are not recovered.
	int8u	field_d8[0x1cc - 0xd8];
};

typedef char tMetaClientSupplyDockPanel_size_is_0x1cc[sizeof(tMetaClientSupplyDockPanel) == 0x1cc ? 1 : -1];

#endif
