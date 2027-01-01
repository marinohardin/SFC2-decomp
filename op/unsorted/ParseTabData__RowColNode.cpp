// Unit:      unsorted/ParseTabData__RowColNode.cpp
// Functions: 0x0050e1b0 to 0x0050e1b0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/ParseSFCSoundTable.h"

// 0x0050e1b0, the destructor, is claimed on its inline definition in ParseSFCSoundTable.h.
// MATCH-ONLY: never called; the call is kept out of line so that the unit emits that copy.
#pragma inline_depth( 0 )
void fn_emit_0050e1b0( ParseTabData::RowColNode *node )
{
	node->RowColNode::~RowColNode();
}
#pragma inline_depth()
