//	fn_004d6eb6_Base.h: a class that nothing names, as 0x004d6eb6 constructs it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004d6eb6_Base_h
#define fn_004d6eb6_Base_h 1

// HYPOTHESIS: a flag byte and four words, which 0x004d6eb6 clears; 0x00428771 calls it as its
// base class's constructor.
struct fn_004d6eb6_Base
{
	char field_00;
	char pad_01[3];
	int field_04[4];
	fn_004d6eb6_Base();
};

#endif // fn_004d6eb6_Base_h
