//	tFlashButton.cpp: tFlashButton's constructor and destructor unit.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFlashButton.h"

// The implicit destructor is compiled here, with the vtable the constructor (0x004c9ef5)
// refers to. Its scalar deleting destructor (0x004c9f3e) is left unclaimed: there is no
// destructor definition to stack the annotation on.
// FUNCTION: STARFLEETOP 0x004c9ef5
tFlashButton::tFlashButton()
{
	field_40 |= 8;
}

// FUNCTION: STARFLEETOP 0x004c9f3e ??_GtFlashButton@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004c9f9e ??1tFlashButton@@UAE@XZ

// The adjustor thunks of the deleting destructor, in the other bases' vftables.
// FUNCTION: STARFLEETOP 0x004cacf1 ??_EtFlashButton@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004cacfc ??_EtFlashButton@@WBIA@AEPAXI@Z
