//	fn_004c2275_owner.h: the notifier 0x004c2275 sets a word of; shared with unsorted/tDropListData.cpp.

#ifndef fn_004c2275_owner_h
#define fn_004c2275_owner_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the owner derives from tNotifier (0x006712c0 is called on it); the value at +0x28 is
// set and then notified, the rest is unknown.
class fn_004c2275_owner : public tNotifier
{
public:
	void fn_004c2275(int a1);
	void body_004c2288();

	char	pad18[0x10];
	int	m_28;
};

#endif	// fn_004c2275_owner_h
