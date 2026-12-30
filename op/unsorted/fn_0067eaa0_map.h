//	fn_0067eaa0_map.h: the map 0x0067eaa0 builds.
// Evidence:  calls (c_00678500 at +0x10, tConnector at +0x4; original file unknown)

#ifndef fn_0067eaa0_map_h
#define fn_0067eaa0_map_h 1

#include <functional>
#include <memory>

class tString;

// HYPOTHESIS: the constructor of the map in c_00678500 (0x0067eaa0), out of line here.
struct fn_0067eaa0_map
{
	fn_0067eaa0_map* fn_0067eaa0( const std::less< tString >& less, const std::allocator< int >& al );

	char	m_pad[ 0x14 ];
};

#endif	// fn_0067eaa0_map_h
