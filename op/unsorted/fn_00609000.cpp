// Unit:      unsorted/fn_00609000.cpp
// Functions: 0x0060907d to 0x006094a3, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: this unit must emit no copy of the single-node erase (0x0060ac82)
#include <map>
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/fn_004c2264_owner.h"
#include "unsorted/fn_004c2275_owner.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tShadowBase.h"	// tValueIntStat

// The tree of a std::map<unsigned long, int>; its clear (0x0060aa8d) is claimed in
// unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
typedef std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> > fn_006094a3_tree;
template<> void std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> >::clear();

bool fn_004d31ed( const char* name, int arg, void* p, int width, int height );
void fn_004d35ac( tValueBase* value, const char* name );
tValueBase* fn_004d35bf( const char* arg1, bool arg2 );
void fn_004d35e3( const char* name, const char* group, int n );
void fn_004d35fa( const char* arg1 );
void fn_004d3306( long arg1 );
long fn_004d406d( const char* name );

// HYPOTHESIS: a table of 30 records, the two names 0x004d35e3 takes; 0x0060918d reads the second.
struct fn_0087b6e0_entry
{
	const char*	field_00;
	const char*	field_04;
};
struct fn_0060810e_entry;
extern fn_0060810e_entry* g_00c3a68c;
extern c_00c690d0_Object* g_p00c690d0;
extern fn_0087b6e0_entry g_0087b6e0[30];
extern void* g_0087b684;	// points to "InitialMeta"
extern void* g_0087b694;
extern void* g_0087b698;

// Binds the chat text, registers the 30 names of the table, loads the first panel and keeps its
// position.
// FUNCTION: STARFLEETOP 0x0060907d
void tPanelMgr::fn_0060907d()
{
	fn_00609107();
	fn_004d35ac( &m_0x234, "MetaChatText" );
	for( int i = 0; i < 30; i++ )
		fn_004d35e3( g_0087b6e0[i].field_00, g_0087b6e0[i].field_04, 0 );
	fn_004d31ed( (const char*)g_0087b684, 1, g_00c3a68c, 800, 600 );

	long id = fn_004d406d( (const char*)g_0087b684 );
	tObjBase* object = g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0;
	if( object )
		m_0x27a = (const c_tPanelMgr_27a&)object->field_3C;
}

// Gives the four drop lists their entries and binds them to their names.
// MATCH-ONLY: the casts reach folded setters under the names they are claimed with, as
// unsorted/tDropListData.cpp does.
// FUNCTION: STARFLEETOP 0x00609107
void tPanelMgr::fn_00609107()
{
	for( int i = 0; i < 4; i++ )
	{
		( (fn_004c2275_owner*)&m_0x04c[i] )->fn_004c2275( (int)&m_0x00c[i] );
		( (fn_004c2264_owner*)&m_0x04c[i] )->fn_004c2264( 0x10013 + i, 0x10017 + i );
		( (tValueIntStat*)&m_0x04c[i] )->fn_004cf594( 0 );
	}
	fn_004d35ac( &m_0x04c[0], "MetaDropListZero" );
	fn_004d35ac( &m_0x04c[1], "MetaDropListOne" );
	fn_004d35ac( &m_0x04c[2], "MetaDropListTwo" );
	fn_004d35ac( &m_0x04c[3], "MetaDropListThree" );
}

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
