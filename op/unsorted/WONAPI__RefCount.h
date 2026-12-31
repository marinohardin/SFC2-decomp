//	WONAPI__RefCount.h: WONAPI::RefCount, the base of the counted classes.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__RefCount_h
#define WONAPI__RefCount_h 1

namespace WONAPI { class RefCount
	{
	public:
#ifdef WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: for a unit whose classes leave the count to this one; the others declare it themselves
		RefCount() : mRefCount( 0 ) {}
		virtual ~RefCount() {}

		long mRefCount;	// HYPOTHESIS: the member's name
#else
		RefCount() {}
		virtual ~RefCount() {}
#endif
	};
}

#endif	// WONAPI__RefCount_h
