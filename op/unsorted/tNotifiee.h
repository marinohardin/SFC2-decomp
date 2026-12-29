//	tNotifiee.h: tNotifiee, the base of the objects a tNotifier tells about changes
//	(RTTI, vtable 0x007a0ecc).
// Evidence:  class (RTTI; the shadow classes and tVisNotifiee derive from it; original file unknown)

#ifndef tNotifiee_h
#define tNotifiee_h 1

class tNotifier;

// HYPOTHESIS: the vtable holds two slots, a function that only returns (0x00401038, `ret 4`,
// shared with many classes) and the scalar deleting destructor (0x004a039a). Slot 0 is the
// notification: the shadow classes (unsorted/tShadowValues.h) override it, and each acts on
// codes 1 and 3. vfunctionN is slot N-1. The destructor is inline: it stores the vtable and
// calls 0x004a0384, which asks the tNotifier at +0x4 to drop this object (tNotifier 0x00671410)
// and clears the pointer. The scalar deleting destructor and the derived classes' destructors
// expand it (0x004a95f7); 0x004a049e is an out-of-line copy. Constructors clear +0x4 inline.
class tNotifiee
{
public:
	tNotifiee() { field_0x4 = 0; }
	virtual void vfunction1( long param_1 );
#ifdef TNOTIFIEE_PLAIN_DESTRUCTOR
	// MATCH-ONLY: for speed-built units that store the vftables of this class and its derived ones but
	// hold none of their destructors in the exe: a plain function in the deleting destructor's slot, so
	// that VC6 makes no copies of them (0x004a039a, 0x004c7d96 and 0x004c7db2 are built for size).
	virtual void *fn_004a039a( unsigned int flags );
	~tNotifiee();
#else
	virtual ~tNotifiee() { fn_004a0384(); }
#endif
	// HYPOTHESIS: the member of the destructor body, called by the two destructors.
	void fn_004a0384();
	// HYPOTHESIS: follow another tNotifier: leave the old one, join the new one, remember it.
	void fn_004a68e2( tNotifier *aNotifier );

	tNotifier *field_0x4;
};

typedef char tNotifiee_size_is_0x8[ sizeof( tNotifiee ) == 0x8 ? 1 : -1 ];

#endif	// tNotifiee_h
