//	fn_0059a25d_Object.h
//
//	The object 0x0059a25d destroys, a member of tCharacterCtlrS at +0x304. Its functions are in
//	unsorted/fn_0059A000.cpp.
//
#if !defined( fn_0059a25d_Object_h )
#define fn_0059a25d_Object_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the class is not named by the exe; only its destructor, the thunk at 0x0059a468, is known.
class fn_0059a468_Object
{
public:
	~fn_0059a468_Object();
};

// HYPOTHESIS: the class is not named by the exe; an owned object at +0x00 and an optex at +0x04,
// outliving the call to 0x0059a416.
class fn_0059a25d_Object
{
public:
	~fn_0059a25d_Object();
	void fn_0059a416();

	fn_0059a468_Object* m_00;
	tOptex m_04;
};

#endif
