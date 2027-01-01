//	fn_006d2810_list.h: the destructor of the library's list of threads, as the units that emit it have it.
// Evidence:  library (STL)

#ifndef fn_006d2810_list_h
#define fn_006d2810_list_h 1

#include <list>

// The library's list destructor (<list>) for the list of threads.
class tThread;
// FUNCTION: STARFLEETOP 0x006d2810
template<> inline std::list< tThread* >::~list()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

#endif	// fn_006d2810_list_h
