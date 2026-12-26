// Unit:      unsorted/fn_00609000.cpp
// Functions: 0x0060907d to 0x006094a3, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: this unit must emit no copy of the single-node erase (0x0060ac82)
#include <map>
#include "unsorted/tPanelMgr.h"

// The tree of a std::map<unsigned long, int>; its clear (0x0060aa8d) is claimed in
// unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
typedef std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> > fn_006094a3_tree;
template<> void std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> >::clear();

tValueBase* fn_004d35bf( const char* arg1, bool arg2 );
void fn_004d35fa( const char* arg1 );
void fn_004d3306( long arg1 );

// HYPOTHESIS: a table of 30 records; only the second word, a name, is read here.
struct fn_0087b6e0_entry
{
	long		field_00;
	const char*	field_04;
};
extern fn_0087b6e0_entry g_0087b6e0[30];
extern void* g_0087b694;
extern void* g_0087b698;

// HYPOTHESIS: looks up six named controls, then removes the 30 of the table.
// FUNCTION: STARFLEETOP 0x0060918d
void tPanelMgr::fn_0060918d()
{
	fn_004d35bf( "MetaCommandDropListOne", false );
	fn_004d35bf( "MetaChatText", false );
	fn_004d35bf( "MetaDropListZero", false );
	fn_004d35bf( "MetaDropListOne", false );
	fn_004d35bf( "MetaDropListTwo", false );
	fn_004d35bf( "MetaDropListThree", false );
	for( int i = 0; i < 30; i++ )
		fn_004d35fa( g_0087b6e0[i].field_04 );
}

// FUNCTION: STARFLEETOP 0x006094a3
void tPanelMgr::fn_006094a3()
{
	( (fn_006094a3_tree*)&m_0x1b4 )->clear();
	fn_004d3306( (long)g_0087b694 );
	fn_004d3306( (long)g_0087b698 );
}
