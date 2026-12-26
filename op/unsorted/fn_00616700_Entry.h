#ifndef UNSORTED_FN_00616700_ENTRY_H
#define UNSORTED_FN_00616700_ENTRY_H

#include "unsorted/fn_0060f640_str.h"

class fn_00616700_Provider;

// HYPOTHESIS: the value kept in the map under key 3 (the modem); +0x1c holds its provider.
class fn_00616700_Entry
{
public:
	fn_00616700_Entry();
	// HYPOTHESIS: 0x006187d0 is its destructor; 0x00616fd0 calls it before deleting the entry.
	~fn_00616700_Entry();
	fn_0060f640_str f0;
	fn_0060f640_str fC;
	long f18;
	fn_00616700_Provider* fProvider;
	char f20;
};

#endif
