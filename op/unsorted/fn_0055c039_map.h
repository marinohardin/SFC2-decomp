//	fn_0055c039_map.h: the map from tID to tStoresState whose operator[] is 0x0055c039.
// Evidence:  its own functions (original class unknown)

#if !defined( fn_0055c039_map_h )
#define fn_0055c039_map_h

#include "unsorted/fn_0055c249_tree.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: the operator[] of the map from tID to tStoresState whose tree insert is 0x0055c249;
// the insert is declared on the pair's first member, and the node's value is the whole pair.
class fn_0055c039_map
{
public:
	tStoresState& dc_GetOrInsertStores( const nDatabase::tID& key );

	fn_0055c249_tree m_0x00;
};

#endif
