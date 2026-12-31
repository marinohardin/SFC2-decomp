// The mode list fn_006c6ad0 (STARFLEETOP 0x006c6ad0) returns; shared by its callers.
#ifndef UNSORTED_FN_006C6AD0_MODE_H
#define UNSORTED_FN_006C6AD0_MODE_H

// HYPOTHESIS: one parsed channel mode; the layout is taken from the stores in fn_006c6ad0.
struct fn_006c6ad0_mode
{
	int m_type;
	int m_enable;
	void *m_param;
};

#endif
