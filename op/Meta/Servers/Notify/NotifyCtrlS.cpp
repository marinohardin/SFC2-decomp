#include "unsorted/tNotify.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the 0x8c-byte entries walked by 0x005ccaf2. The constructor at
// 0x005cc836 copies a tNotify and retains the address used by the switch send
// at 0x005ccbc8. The reference count is at +0xc in the pointed-to object.
struct fn_005ccab3_entry
{
	~fn_005ccab3_entry();

	tNotify notify;
	tSmartPtr<nSwitch::tAddress> address;
};

// MATCH-ONLY: VC6 releases the address before destroying the embedded notification.
// FUNCTION: STARFLEETOP 0x005ccab3
fn_005ccab3_entry::~fn_005ccab3_entry()
{
}
