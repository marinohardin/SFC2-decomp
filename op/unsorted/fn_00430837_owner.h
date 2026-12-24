//	fn_00430837_owner.h: the class 0x00430837 is called through.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00430837_owner_h
#define fn_00430837_owner_h 1

// HYPOTHESIS: the owner is a tMetaClientMapQueue whose member is not in the header; takes a queued packet off the list it is given.
class fn_00430837_owner
{
public:
	void fn_00430837( void * list );
};

#endif	// fn_00430837_owner_h
