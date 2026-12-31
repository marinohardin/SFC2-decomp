//	WONAPI__RefCount.h: WONAPI::RefCount, the base of the counted classes.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__RefCount_h
#define WONAPI__RefCount_h 1

// HYPOTHESIS: the member's name.
namespace WONAPI { class RefCount
	{
	public:
#ifdef WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: for a unit whose code shows that the base sets the count (0x006d41f0); for the others the classes declare it themselves
		RefCount() : m_count( 0 ) {}

		long m_count;
#else
		RefCount() {}
#endif
		virtual ~RefCount();
	};
}

#ifndef WONAPI_REFCOUNT_DTOR_DECLARED	// MATCH-ONLY: for the unit whose original calls it (0x006d42c0)
// FUNCTION: STARFLEETOP 0x006d2860
inline WONAPI::RefCount::~RefCount() {}
#endif

#endif	// WONAPI__RefCount_h
