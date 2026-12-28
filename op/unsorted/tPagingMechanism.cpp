#include "Tiger/tpaging.h"

// The destructor is inline in Tiger/tpaging.h: the original expands it here.
// FUNCTION: STARFLEETOP 0x00434fbe ??_GtPagingMechanism@@UAEPAXI@Z

// MATCH-ONLY: the compiler emits the vftable, and with it the deleting destructor
// (0x00434fbe), only in a unit that constructs the class.
tPagingMechanism* fn_new_paging_mechanism()
{
	return new tPagingMechanism;
}
