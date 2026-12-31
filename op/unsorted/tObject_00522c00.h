//	tObject_00522c00.h: a one-member view of the object the pointer at 0x0090bed4 names.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_00522c00_h
#define tObject_00522c00_h 1

class tCommandDestination;

// HYPOTHESIS: 0x00522c00 is a member of fn_0090bed4_Object (this in ecx); it is reached through this one-member class until that header declares it.
class tObject_00522c00 {
public:
	char fn_00522c00(void *pEntity, tCommandDestination *pDestination);
};

#endif	// tObject_00522c00_h
