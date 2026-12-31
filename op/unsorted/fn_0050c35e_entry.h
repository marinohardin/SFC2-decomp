// HYPOTHESIS: one pair of the list at 0x009691e0; the exe gives no names.

#ifndef fn_0050c35e_entry_h
#define fn_0050c35e_entry_h 1

struct fn_0050c35e_entry
{
	long field_0;
	long field_4;

#if defined( fn_0050c35e_entry_CTOR )	// MATCH-ONLY: the list's unit initializes it as an aggregate
	fn_0050c35e_entry() { field_0 = 0; field_4 = 0; }
#endif
};

#endif	// fn_0050c35e_entry_h
