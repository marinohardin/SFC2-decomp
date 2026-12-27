//	fn_006dfe90_map.h: the map whose constructor (STARFLEETOP 0x006dfe90) sits in unsorted/fn_006DF000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dfe90_map_h
#define fn_006dfe90_map_h 1

#include <map>

// HYPOTHESIS: a std::map with 8-byte values; its key and value types are not known, so it is
// written on a stand-in's map. WONAPI::Auth2Certificate holds two.
typedef std::map<unsigned long, unsigned long>::_Imp fn_006dfe90_base;

class fn_006dfe90_map : public fn_006dfe90_base
{
public:
	fn_006dfe90_map( const std::less<unsigned long>& pred = std::less<unsigned long>(), const std::allocator<unsigned long>& al = std::allocator<unsigned long>() );
	~fn_006dfe90_map();
};

#endif	// fn_006dfe90_map_h
