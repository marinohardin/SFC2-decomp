//	fn_0046b742_Owner.h: the object at 0x00c690d0, as the units that show and hide a frame use it.
// Evidence:  virtual calls (original name and file unknown)

#ifndef fn_0046b742_Owner_h
#define fn_0046b742_Owner_h 1

// HYPOTHESIS: slot 4 takes the frame to show, slot 5 the frame to hide and a flag. The frame is
// a tVisObject (0x004c7a85 passes a tip text); tMapDisplay::tMapFrame has no base declared yet,
// so the parameter is a plain pointer. Other units declare only non-virtual members for the object.
class fn_0046b742_Owner {
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5( void* frame );
	virtual void vfunction6( void* frame, bool flag );
};

extern fn_0046b742_Owner* g_00c690d0;

#endif	// fn_0046b742_Owner_h
