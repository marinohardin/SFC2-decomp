//	WONAPI__RefCount.h: WONAPI::RefCount, the base of the counted classes.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__RefCount_h
#define WONAPI__RefCount_h 1

// MATCH-ONLY: the vftable by address, stored by the constructor's and destructor's own statements: a unit that
// expands them otherwise emits the vftable, and with it a speed-built copy of the claimed deleting destructor
// (0x005d53f3).
#ifdef WONAPI_REFCOUNT_VFTABLE_BY_ADDRESS
extern const void* const g_007b4a74[];
namespace WONAPI { class __declspec( novtable ) RefCount; }
#define WONAPI_REFCOUNT_STORE_VFTABLE *reinterpret_cast< const void* const** >( this ) = g_007b4a74;
#else
#define WONAPI_REFCOUNT_STORE_VFTABLE
#endif

// HYPOTHESIS: the member's name.
namespace WONAPI { class RefCount
	{
	public:
#ifdef WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: for a unit whose code shows that the base sets the count (0x006d41f0); for the others the classes declare it themselves
		RefCount() : m_count( 0 ) { WONAPI_REFCOUNT_STORE_VFTABLE }

		long m_count;
#else
		RefCount() { WONAPI_REFCOUNT_STORE_VFTABLE }
#endif
		virtual ~RefCount();
	};
}

#ifndef WONAPI_REFCOUNT_DTOR_DECLARED	// MATCH-ONLY: for the unit whose original calls it (0x006d42c0)
// FUNCTION: STARFLEETOP 0x006d2860
inline WONAPI::RefCount::~RefCount() { WONAPI_REFCOUNT_STORE_VFTABLE }
#endif

#endif	// WONAPI__RefCount_h
