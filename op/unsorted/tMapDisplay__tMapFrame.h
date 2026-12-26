//	tMapDisplay__tMapFrame.h: tMapDisplay::tMapFrame, the frame a map display draws in.
// Evidence:  class (RTTI .?AVtMapFrame@tMapDisplay@@, vtable 0x0079ed74; original file unknown)

#ifndef tMapDisplay__tMapFrame_h
#define tMapDisplay__tMapFrame_h 1

#ifdef TMAPFRAME_FROM_TOBJBASE
#include "unsorted/tVisObject.h"
#endif

class fn_0046b6ac_Object;

// MATCH-ONLY: the base is chosen by macro so that the class has one declaration; the empty class
// stands in where the base must stay unseen, and takes no room.
#ifdef TMAPFRAME_FROM_TOBJBASE
#define TMAPFRAME_BASE tObjBase
#else
class fn_0046c3ed_nobase {};
#define TMAPFRAME_BASE fn_0046c3ed_nobase
#endif

// HYPOTHESIS: tMapFrame's base is tObjBase (0x0046c3ed calls its constructor and RTTI names it),
// but the call to slot 8 in 0x0046b776 sign-extends the four shorts to int, which
// tObjBase::vfunction9 as declared (short parameters) does not give. Its own unit defines
// TMAPFRAME_FROM_TOBJBASE and sees the base; the others see the slots they use, at the same size.
// Its constructor takes the creating object.
class tMapDisplay {
public:
	class tMapFrame : public TMAPFRAME_BASE {
	public:
		tMapFrame( fn_0046b6ac_Object* owner );
#ifdef TMAPFRAME_FROM_TOBJBASE
		fn_0046b6ac_Object* field_60;
#else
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
#endif
	};
};

// 0x64: the size 0x0046b776 allocates.
typedef char tMapDisplay_tMapFrame_size_is_0x64[sizeof(tMapDisplay::tMapFrame) == 0x64 ? 1 : -1];

#endif	// tMapDisplay__tMapFrame_h
