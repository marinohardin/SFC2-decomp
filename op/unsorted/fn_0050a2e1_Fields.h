//	fn_0050a2e1_Fields.h: one line of a HUD text (tHUDText_SFC). Its constructor, 0x0050a2e1, is in
//	unsorted/fn_0050A297.cpp; tHUDText_SFC::fn_0050a552 makes the lines.

#ifndef fn_0050a2e1_Fields_h
#define fn_0050a2e1_Fields_h 1

// HYPOTHESIS: the class of this constructor-like function is unknown; layout from the bytes only.
struct fn_0050a2e1_Fields
{
	long m00;
	long m04;
	long m08;
	long m0c;
	unsigned char m10[4];
	long m14;

	// MATCH-ONLY: throw(); the original's new-expression (0x0050a552) has no unwind frame.
	fn_0050a2e1_Fields(long a, long b, const unsigned char* c, long d) throw();
};

#endif // fn_0050a2e1_Fields_h
