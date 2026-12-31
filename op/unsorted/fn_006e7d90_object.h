//	fn_006e7d90_object.h: shared by fn_006E4000.cpp, 5000 and 7000.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e7d90_object_h
#define fn_006e7d90_object_h 1

#ifdef WONAPI_HTTPGETOP_MEMBERS
#include "unsorted/fn_005d9200_object.h"
#else
#include <map>
#endif

// HYPOTHESIS: a timer table like the one 0x006e28e0 destroys (the same two trees and flag), the one
// WONAPI::AsyncOpWithTracker holds; whether it is the same class, and the trees' types, are not known.
class fn_006e7d90_object
{
public:
	fn_006e7d90_object();

#ifdef WONAPI_HTTPGETOP_MEMBERS	// MATCH-ONLY: unsorted/fn_006E5000.cpp calls the trees' destructor where it is claimed (0x005d9200)
	fn_005d9200_object m00;
#else
	std::multimap< unsigned long, void* > m00;
	std::map< void*, void* > m14;
#endif
	bool m28;
};

#endif	// fn_006e7d90_object_h
