//	fn_0046de63_Object.h
//
#if !defined( fn_0046de63_Object_h )
#define fn_0046de63_Object_h

#include <windows.h>

// HYPOTHESIS: the owner of 0x0046de63 is a reference-counted object with a virtual
// destructor at slot 0 and its count at +4; its real class is not known yet.
class fn_0046de63_Object
{
public:
	virtual ~fn_0046de63_Object();
	void fn_0046de63();
#ifdef TELEMENT_006DBC40_COPY	// MATCH-ONLY: declared only for the unit of 0x006dcd00, which calls it
	fn_0046de63_Object* fn_006dcde0();	// HYPOTHESIS: takes a reference and returns the object
#endif

private:
	LONG fRefCount;
};

#endif
