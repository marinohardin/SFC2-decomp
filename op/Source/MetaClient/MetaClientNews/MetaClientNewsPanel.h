//	Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h: tMetaClientNewsPanel, the
//	metaclient's news panel. Its functions are in MetaClientNewsPanel.cpp and
//	unsorted/tMetaClientNewsPanel.cpp.

#if !defined( MetaClientNewsPanel_h )
#define MetaClientNewsPanel_h

#include "unsorted/tMetaClientPanel.h"

class tMetaClientNewsCtlrC;
class tNewsStory;

// Name from the exe's RTTI (.?AVtMetaClientNewsPanel@@, derived from tMetaClientPanel, which
// derives from tRelay); 0xdc bytes by the class recovery. Its vtable 0x007b4d2c overrides slots
// 3 and 4 (0x005df134, 0x005df17a) and tMetaClientPanel's slots 14, 15, 18 and 19 (0x005df3bc,
// 0x005df479, 0x005df2d0, 0x005df35f); the constructor is 0x005df04e, the destructor 0x005df0bf.
class tMetaClientNewsPanel : public tMetaClientPanel
{
public:
	tMetaClientNewsPanel();
	virtual ~tMetaClientNewsPanel();

	// Slot 3 (0x005df134).
	virtual bool	fn_slot3( void );

	// Slot 4 (0x005df17a): registers the three members below as callbacks 0, 2 and 3.
	virtual void	fn_slot4( void );

	// Slot 14 (0x005df3bc): the panel's buttons.
	virtual void	fn_slot14( long id, long, long, long, long, long, long, long );

	// Slot 15 (0x005df479).
	virtual void	fn_slot15( void );

	// Slot 18 (0x005df2d0): loads the panel's controls and fills them.
	virtual void	fn_slot18( void );

	// Slot 19 (0x005df35f).
	virtual void	fn_slot19( void );

	void fn_005df230();

	// HYPOTHESIS: the result of the last call is unused here; no caller is known.
	void fn_005df2b3( const tNewsStory& story );

	// The callbacks slot 4 registers (0x005df484, 0x005df4ee, 0x005df557).
	// HYPOTHESIS: their argument is the tAsyncProcedure** tMemberCallback hands on, as in
	// tPlayerInfoPanel's slot 4.
	void fn_005df484( nSwitch::tAsyncProcedure** result );
	void fn_005df4ee( nSwitch::tAsyncProcedure** result );
	void fn_005df557( nSwitch::tAsyncProcedure** result );

protected:
	// +0xd8: deleted by the destructor; slot 15 passes it to tMetaClientNewsCtlrC's fn_005dd4bb.
	tMetaClientNewsCtlrC*	field_d8;
};

typedef char tMetaClientNewsPanel_size_is_0xdc[sizeof(tMetaClientNewsPanel) == 0xdc ? 1 : -1];

#endif
