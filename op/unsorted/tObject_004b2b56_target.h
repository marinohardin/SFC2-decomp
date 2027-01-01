//	tObject_004b2b56_target.h: the class tMyHud3D's slot 11 calls its eighteen objects through.
// HYPOTHESIS: a stand-in; only slot 0 is known.

#ifndef tObject_004b2b56_target_h
#define tObject_004b2b56_target_h 1

class tObject_004b2b56_target
{
public:
	virtual void vfunction0(int aA, int aB, int aC);
};

// MATCH-ONLY: the original stores the reticles' addresses into these pointers at startup; a plain
// address initializer is stored by the compiler in the data instead, an inline function's result not.
inline tObject_004b2b56_target *fn_emit_004b2b56( void *object )
{
	return (tObject_004b2b56_target *)object;
}

#endif	// tObject_004b2b56_target_h
