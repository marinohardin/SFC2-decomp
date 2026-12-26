// Unit:      unsorted/fn_00609000.cpp
// Functions: 0x0060907d to 0x006094a3, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: this unit must emit no copy of the single-node erase (0x0060ac82)
#include <map>

// The index operator (0x0060a88f) and the insert (0x0060a9f6) claimed in
// unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
// MATCH-ONLY: the two maps are declared here with that one member and no body, as the vectors in
// unsorted/fn_005B6F8A.cpp are. With the library's template VC6 expands the insert and emits this
// unit's own copies of both, even where a member specialization or an extern template is declared.
template<> class std::map<unsigned long, int, std::less<unsigned long>, std::allocator<int> >
{
public:
	struct _Kfn;
	int& operator[]( const unsigned long& _Kv );
};
template<> class std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<unsigned long> >
{
public:
	typedef std::pair<const unsigned long, unsigned long> value_type;
	struct _Kfn
	{
		const unsigned long& operator()( const value_type& _X ) const { return ( _X.first ); }
	};
	typedef std::_Tree<unsigned long, value_type, _Kfn, std::less<unsigned long>, std::allocator<unsigned long> > _Imp;
	typedef std::pair<_Imp::iterator, bool> _Pairib;
	_Pairib insert( const value_type& _X );
};

#include "unsorted/c_00468677_source.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/fn_004c2264_owner.h"
#include "unsorted/fn_004c2275_owner.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include "unsorted/tShadowBase.h"	// tValueIntStat
#include "unsorted/tVisObject.h"

// The tree of a std::map<unsigned long, int>; its clear (0x0060aa8d) is claimed in
// unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
// MATCH-ONLY: declared with that one member and no body, as the maps above.
template<> class std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> >
{
public:
	void clear();
};
typedef std::_Tree<unsigned long, std::pair<const unsigned long, int>, std::map<unsigned long, int>::_Kfn, std::less<unsigned long>, std::allocator<int> > fn_006094a3_tree;

class fn_004d3ef7_object;
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );
bool fn_004d31b2( long arg1, long arg2 );
c_00468677_source* fn_004d3446( int id );
void fn_004d3564( const char* psz1, const char* psz2, int n );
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
extern void* g_0087b68c;	// points to "MetaMainNavigatorRadio"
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

// Takes the list box the message comes from, selects its row in all three lists of saved games and
// shows the name of that campaign.
// HYPOTHESIS: the member at +0x1b4 maps a control id to its list box; the tree functions it calls are
// claimed for maps of 4-byte types, so the pointers are cast here.
// FUNCTION: STARFLEETOP 0x006091ef
void tPanelMgr::fn_006091ef(int arg)
{
	typedef std::map<unsigned long, unsigned long> tListMap;

	for( fn_0052e144_Iterator it( ( (fn_0052e000_tree*)&m_0x1b4 )->m_head->left ); it.ptr != ( (fn_0052e000_tree*)&m_0x1b4 )->m_head; it.fn_0052e144() )
	{
		if( arg == it.ptr->value.m_04 )
		{
			m_0x1b4.m_14 = ( (c_00468677_source*)it.ptr->value.m_04 )->vfunction70();

			// MATCH-ONLY: the map's index operator written out, as the original expands it here; the
			// iterator is read as its node, since the library's operator* adds an address step.
			( (c_00468677_source*)( *(fn_0052e144_Node**)&( (tListMap*)&m_0x1b4 )->insert( tListMap::value_type( 0x10009, 0 ) ).first )->value.m_04 )->vfunction69( m_0x1b4.m_14 );
			( (c_00468677_source*)( *(fn_0052e144_Node**)&( (tListMap*)&m_0x1b4 )->insert( tListMap::value_type( 0x1000a, 0 ) ).first )->value.m_04 )->vfunction69( m_0x1b4.m_14 );
			( (c_00468677_source*)( *(fn_0052e144_Node**)&( (tListMap*)&m_0x1b4 )->insert( tListMap::value_type( 0x1000b, 0 ) ).first )->value.m_04 )->vfunction69( m_0x1b4.m_14 );
			( (tVisObject*)( *(fn_0052e144_Node**)&( (tListMap*)&m_0x1b4 )->insert( tListMap::value_type( 0x10009, 0 ) ).first )->value.m_04 )->fn_0045f4c2();
			( (tVisObject*)( *(fn_0052e144_Node**)&( (tListMap*)&m_0x1b4 )->insert( tListMap::value_type( 0x1000a, 0 ) ).first )->value.m_04 )->fn_0045f4c2();
			( (tVisObject*)( *(fn_0052e144_Node**)&( (tListMap*)&m_0x1b4 )->insert( tListMap::value_type( 0x1000b, 0 ) ).first )->value.m_04 )->fn_0045f4c2();

			tSFCFileDatabaseMgr* databaseMgr = fn_00576475();
			tCampaignInfo& campaign = databaseMgr->fn_00576daa( m_0x1b4.m_14 );
			{
				// MATCH-ONLY: in a block of its own, the string leaves the temporaries above one set of slots.
				tString name( campaign.m_d4.c_str() );
				m_0x174 = name;
			}
			break;
		}
	}
}

// Loads the panel of saved games and keeps its three list boxes by their ids.
// FUNCTION: STARFLEETOP 0x006093aa
void tPanelMgr::fn_006093aa()
{
	typedef std::map<unsigned long, int> tListMap;

	fn_004d3278( (long)g_0087b694, 0, 0, 0, (long)g_00c3a68c, 800, 600 );
	fn_004d31b2( (long)g_0087b698, (long)g_00c3a68c );
	( (fn_006094a3_tree*)&m_0x1b4 )->clear();

	c_00468677_source* list = fn_004d3446( 0x10009 );
	list->vfunction67( 1, 0 );
	( *(tListMap*)&m_0x1b4 )[0x10009] = (int)list;

	list = fn_004d3446( 0x1000a );
	list->vfunction67( 1, 0 );
	( *(tListMap*)&m_0x1b4 )[0x1000a] = (int)list;

	list = fn_004d3446( 0x1000b );
	list->vfunction67( 1, 0 );
	( *(tListMap*)&m_0x1b4 )[0x1000b] = (int)list;

	fn_004d3564( (const char*)g_0087b684, (const char*)g_0087b68c, 0 );
	m_0x218 = -1;
}

// FUNCTION: STARFLEETOP 0x006094a3
void tPanelMgr::fn_006094a3()
{
	( (fn_006094a3_tree*)&m_0x1b4 )->clear();
	fn_004d3306( (long)g_0087b694 );
	fn_004d3306( (long)g_0087b698 );
}
