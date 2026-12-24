#ifndef fn_00619af0_owner_h
#define fn_00619af0_owner_h 1

#include <exception>

class fn_00619a20_Context;

// HYPOTHESIS: a std::exception class with vtable 0x007b6640 and no name in the exe.
class fn_00619af0_owner : public exception
{
public:
	// HYPOTHESIS: 0x00619a50; the argument types come from its callers' throw sites.
	fn_00619af0_owner( const char* pName, const fn_00619a20_Context& context );
	// HYPOTHESIS: 0x00619ab0, which the copy constructor 0x006107f0 of a derived class calls.
	fn_00619af0_owner( const fn_00619af0_owner& other );
	virtual ~fn_00619af0_owner();
};

#endif	// fn_00619af0_owner_h
