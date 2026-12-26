//	tEvtMgr.h: tEvtMgr, the event queue at 0x00c69828.
// Evidence:  class (RTTI; original file unknown)

#ifndef tEvtMgr_h
#define tEvtMgr_h 1

struct fn_006932f0_Event;
class tObjBase;

// The virtuals follow the vftable at 0x007b8910: 0x00693120 clears the manager, 0x00693140 only
// calls slot 0, the destructor is slot 2 and 0x006933d0 takes an event.
class tEvtMgr
{
public:
	// The global's initializer (0x006930d0) stores the vftable and calls slot 0.
	tEvtMgr() { vfunction1(); }
	virtual bool vfunction1();
	virtual bool vfunction2();
	virtual ~tEvtMgr();
	virtual void vfunction4(fn_006932f0_Event *event);

	// HYPOTHESIS: 0x006932f0 is called on the global at 0x00c69828; it posts the event.
	void fn_006932f0(fn_006932f0_Event *event);
	// HYPOTHESIS: clears +0x4 and keeps the first value in +0x8, after asking the player when the
	// second is set; false when the answer is no. 0x004d3e92 passes it 0 and 1.
	bool fn_00693150(int arg1, bool arg2);
	// HYPOTHESIS: 0x00693350 copies the next event out and answers whether there was one.
	bool fn_00693350(fn_006932f0_Event *event);
	// HYPOTHESIS: a member of this class, since it calls slot 3 on this with an event of type 0x15
	// after handing it to the target; without a target it posts the event.
	bool fn_00693400(int arg1, int arg2, int arg3, tObjBase *target, int kind, int *data);

	// HYPOTHESIS: the members' types; 0x00693120 sets them.
	bool field_04;
	int field_08;
};

extern tEvtMgr g_00c69828;

// Inline: the global's destructor (0x00693100) and the deleting one both store the vftable and
// call slot 1 themselves.
// FUNCTION: STARFLEETOP 0x00693490
inline tEvtMgr::~tEvtMgr()
{
	vfunction2();
}

#endif	// tEvtMgr_h
