//	tObject_006e3000_shared.h: the interlocked reference-counted object, shared with the unit of 0x006e08f0.

#if !defined( tObject_006e3000_shared_h )
#define tObject_006e3000_shared_h

// HYPOTHESIS: an interlocked reference-counted object; slot 0 of its vtable is
// the deleting destructor.
class tObject_006e3000_shared
{
public:
	virtual ~tObject_006e3000_shared();
	void fn_006e08f0(long value);
	tObject_006e3000_shared* fn_addref();
	void fn_release();

	long mRefCount;
	char m08[0x20];
	long m28;
};

#endif // tObject_006e3000_shared_h
