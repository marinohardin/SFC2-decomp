//	unsorted/tMedalsPanel.h
//
//	tMedalsPanel, the metaclient's medals panel. Its functions are in unsorted/tMedalsPanel.cpp
//	and unsorted/fn_00600F8D.cpp.
//
//	Name from the exe's RTTI (.?AVtMedalsPanel@@, derived from tMetaClientPanel). Its vtable
//	0x007b5c9c keeps tMetaClientPanel's (0x007b619c) slots and replaces slots 18 (0x00600ea9),
//	19 (0x00600f61) and the destructor (slot 10, 0x00600e82). The constructor 0x00600e70 calls
//	tMetaClientPanel's and sets the vtable; the destructor 0x00600e9e sets it and calls
//	tMetaClientPanel's, so the class adds no member: 0xd8 bytes, as the class recovery says.

#if !defined( tMedalsPanel_h )
#define tMedalsPanel_h

#include "unsorted/tMetaClientPanel.h"

class fn_0042a480_object;

class tMedalsPanel : public tMetaClientPanel
{
public:
	tMedalsPanel();
	virtual ~tMedalsPanel();

	// HYPOTHESIS: the base's signatures. Slot 19 (0x00600f61) hands two global strings to
	// 0x004d3306.
	virtual void	fn_slot18( void );
	virtual void	fn_slot19( void );

	// 0x00600f90: for each of the 13 medals the character has, calls FUN_00600fba( medal + 1 ).
	void FUN_00600f90( fn_0042a480_object* character );
	// 0x00600fba: shows the medal's button.
	void FUN_00600fba( int index );
};

typedef char tMedalsPanel_size_is_0xd8[sizeof(tMedalsPanel) == 0xd8 ? 1 : -1];

#endif
