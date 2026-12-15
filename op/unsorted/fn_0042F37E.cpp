#include "unsorted/t3DVisual.h"

// FUNCTION: STARFLEETOP 0x0042f37e
int t3DVisual::vfunction4()
{
	if (m04 > 0) {
		if (--m04 != 0) {
			return m04;
		}
		delete this;
	}
	return 0;
}
