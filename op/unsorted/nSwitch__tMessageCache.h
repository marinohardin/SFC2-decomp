//	nSwitch__tMessageCache.h: name from the RTTI; original file unknown.

#ifndef nSwitch__tMessageCache_h
#define nSwitch__tMessageCache_h 1

// HYPOTHESIS: only the members the deleting destructor needs.
namespace nSwitch { class tMessageCache
	{
	public:
		virtual ~tMessageCache();
		tMessageCache* scalar_deleting_destructor( unsigned char flags );
	};

};

#endif	// nSwitch__tMessageCache_h
