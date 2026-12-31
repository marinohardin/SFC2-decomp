//	fn_006e7d90_object.h: shared by fn_006E7000.cpp and fn_006E4000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e7d90_object_h
#define fn_006e7d90_object_h 1

#include <map>

// HYPOTHESIS: a timer table like the one 0x006e28e0 destroys (the same two trees and flag), the one
// WONAPI::AsyncOpWithTracker holds; whether it is the same class, and the trees' types, are not known.
class fn_006e7d90_object
{
public:
	fn_006e7d90_object();

	std::multimap< unsigned long, void* > m00;
	std::map< void*, void* > m14;
	bool m28;
};

#endif	// fn_006e7d90_object_h
