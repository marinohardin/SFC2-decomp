// Unit:      unsorted/ParseTabData__OutlineNode.cpp
// Functions: 0x0050e4b6 to 0x0050e4e5, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/ParseSFCSoundTable.h"

// FUNCTION: STARFLEETOP 0x0050e4e5
// FUNCTION: STARFLEETOP 0x0050e4b6
ParseTabData::OutlineNode::~OutlineNode()
{
	OutlineNode *node = field_0008;
	while ( node )
	{
		OutlineNode *next = node->field_0004;
		delete node;
		node = next;
	}
	field_0004 = 0;
	field_0008 = 0;
}
