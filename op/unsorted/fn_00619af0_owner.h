#ifndef fn_00619af0_owner_h
#define fn_00619af0_owner_h 1

#include <exception>

// The context's constructor (0x00619a20) zeroes three longs and a byte.
// HYPOTHESIS: its name and the field names are unknown; 0x00619a50 writes the message to the
// debugger when the byte is set.
class fn_00619a20_Context
{
public:
	// MATCH-ONLY: throw(); 0x00619ab0 has no unwind frame around this call.
	fn_00619a20_Context() throw();
	long fA;
	long fB;
	long fC;
	char fD;
};

// HYPOTHESIS: a std::exception class with vtable 0x007b6640 and no name in the exe. The context is
// a second base: 0x00619ab0 constructs it before it stores the vftable.
class fn_00619af0_owner : public exception, public fn_00619a20_Context
{
public:
	// HYPOTHESIS: 0x00619a50; the argument types come from its callers' throw sites.
	fn_00619af0_owner( const char* pName, const fn_00619a20_Context& context );
	// HYPOTHESIS: 0x00619ab0, which the copy constructor 0x006107f0 of a derived class calls.
	fn_00619af0_owner( const fn_00619af0_owner& other );
	virtual ~fn_00619af0_owner();
};

#endif	// fn_00619af0_owner_h
