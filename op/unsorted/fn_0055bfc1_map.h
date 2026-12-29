//	fn_0055bfc1_map.h: the map from tID to string whose operator[] is 0x0055bfc1.
// Evidence:  its own functions (original class unknown)

#if !defined( fn_0055bfc1_map_h )
#define fn_0055bfc1_map_h

#include <string>
#include "unsorted/fn_0055c1a4_tree.h"

// HYPOTHESIS: the operator[] of the map from tID to string whose tree insert is 0x0055c1a4.
class fn_0055bfc1_map
{
public:
	std::string& dc_GetOrInsertString( const nDatabase::tID& key );

	fn_0055c1a4_tree m_0x00;
};

#endif
