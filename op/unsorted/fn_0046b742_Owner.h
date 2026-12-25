//	fn_0046b742_Owner.h: the object at 0x00c690d0, as the units that show and hide a frame use it.
// Evidence:  virtual calls (original name and file unknown)

#ifndef fn_0046b742_Owner_h
#define fn_0046b742_Owner_h 1

// HYPOTHESIS: slot 4 takes the frame to show, slot 5 the frame to hide and a flag. The frame is
// a tVisObject (0x004c7a85 passes a tip text); tMapDisplay::tMapFrame has no base declared yet,
// so the parameter is a plain pointer. Other units declare only non-virtual members for the object.
// Slot 50 (+0xc8) is given the page, the browser's name, the browser and the place of the result by
// 0x0068b3d0, which loads the page itself only when the slot returns false.
class tString;
class tBrowser;
class fn_0046b742_Owner {
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5( void* frame );
	virtual void vfunction6( void* frame, bool flag );
	virtual void vfunction7(); virtual void vfunction8(); virtual void vfunction9(); virtual void vfunction10();
	virtual void vfunction11(); virtual void vfunction12(); virtual void vfunction13(); virtual void vfunction14();
	virtual void vfunction15(); virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18();
	virtual void vfunction19(); virtual void vfunction20(); virtual void vfunction21(); virtual void vfunction22();
	virtual void vfunction23(); virtual void vfunction24(); virtual void vfunction25(); virtual void vfunction26();
	virtual void vfunction27(); virtual void vfunction28(); virtual void vfunction29(); virtual void vfunction30();
	virtual void vfunction31(); virtual void vfunction32(); virtual void vfunction33(); virtual void vfunction34();
	virtual void vfunction35(); virtual void vfunction36(); virtual void vfunction37(); virtual void vfunction38();
	virtual void vfunction39(); virtual void vfunction40(); virtual void vfunction41(); virtual void vfunction42();
	virtual void vfunction43(); virtual void vfunction44(); virtual void vfunction45(); virtual void vfunction46();
	virtual void vfunction47(); virtual void vfunction48(); virtual void vfunction49(); virtual void vfunction50();
	virtual bool vfunction51( tString &page, tString &name, tBrowser *browser, tBrowser **result );
};

extern fn_0046b742_Owner* g_00c690d0;

#endif	// fn_0046b742_Owner_h
