//	WONAPI__RefCount.h: WONAPI::RefCount, the base of the counted classes.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__RefCount_h
#define WONAPI__RefCount_h 1

namespace WONAPI { class RefCount
	{
	public:
		RefCount() {}
		virtual ~RefCount() {}
	};
}

#endif	// WONAPI__RefCount_h
