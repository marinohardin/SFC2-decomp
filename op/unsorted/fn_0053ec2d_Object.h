//	fn_0053ec2d_Object.h
//
//	The constructor is in unsorted/tPreparedMissions.cpp.
//
#if !defined( fn_0053ec2d_Object_h )
#define fn_0053ec2d_Object_h

// HYPOTHESIS: a nameless pair of a 4-byte value and a flag, both passed by value. It lies between
// tPreparedMissions' destructor and its stream functions, and the symbol table gives it no class.
// The member types are guesses from the access widths.
struct fn_0053ec2d_Object
{
	fn_0053ec2d_Object( unsigned long a, bool b );

	unsigned long m00;
	bool m04;
};

#endif
