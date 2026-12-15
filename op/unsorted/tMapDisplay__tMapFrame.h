//	tMapDisplay__tMapFrame.h: tMapDisplay::tMapFrame, the frame a map display draws in.
// Evidence:  class (RTTI .?AVtMapFrame@tMapDisplay@@, vtable 0x0079ed74; original file unknown)

#ifndef tMapDisplay__tMapFrame_h
#define tMapDisplay__tMapFrame_h 1

class fn_0046b6ac_Object;

// HYPOTHESIS: tMapFrame is likely a tVisObject (0x64 bytes, as allocated; its unit holds
// tObjBase's inline virtuals, and RTTI gives tObjBase as its parent), but the call to slot 8 in
// 0x0046b776 sign-extends the four shorts to int, which tObjBase::vfunction9 as declared (short
// parameters) does not give. Only the slots used are declared, and the size is kept. Its
// constructor (0x0046c3ed) takes the creating object.
class tMapDisplay {
public:
	class tMapFrame {
	public:
		tMapFrame( fn_0046b6ac_Object* owner );
		virtual void vfunction1();
		virtual void vfunction2();
		virtual void vfunction3();
		virtual ~tMapFrame();
		virtual void vfunction5();
		virtual void vfunction6();
		virtual void vfunction7();
		virtual void vfunction8();
		virtual void vfunction9( int left, int top, int right, int bottom );
		char pad04[0x60];
	};
};

// 0x64: the size 0x0046b776 allocates.
typedef char tMapDisplay_tMapFrame_size_is_0x64[sizeof(tMapDisplay::tMapFrame) == 0x64 ? 1 : -1];

#endif	// tMapDisplay__tMapFrame_h
