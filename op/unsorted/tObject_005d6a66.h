//	tObject_005d6a66.h: the object whose destructor is 0x005d6a66.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_005d6a66_h
#define tObject_005d6a66_h 1

class fn_0046de63_object;

// HYPOTHESIS: the element type of the list FUN_006e3640 frees; its destructor
// is at 0x005d6a66. 0x005d4ee3 clears it and assigns it through 0x005d91cc, so it is a counted
// pointer.
class tObject_005d6a66
{
public:
#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )	// MATCH-ONLY: see Common/Thread/Thread.h
	tObject_005d6a66() : m_00( 0 ) {}
#endif
	~tObject_005d6a66();

	fn_0046de63_object* m_00;
};

#endif	// tObject_005d6a66_h
