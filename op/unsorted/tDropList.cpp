//	tDropList.cpp: tDropList, the drop-down list control.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tDropList.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tDropListData.h"
#include "unsorted/tDropItem.h"
#include <map>
namespace std { template<> void _Construct( pair<const tString, int>* _P, const pair<const tString, int>& _V ); }	// MATCH-ONLY: called (0x00627f00), never emitted here
class tObject;
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );
class fn_00534461_entry;
template<> void std::vector< fn_00534461_entry* >::insert( iterator _P, size_type _M, fn_00534461_entry* const& _X );
// FUNCTION: STARFLEETOP 0x004c19ab ??_GtDropList@@UAEPAXI@Z

// MATCH-ONLY: never called; it makes this unit emit the class's vtable, and with it the deleting
// destructor (0x004c19ab), which the original's unit got from the constructor (0x004c16ef).
tDropList *tDropList_emit_vtable( const tDropList& list )
{
	return new tDropList( list );
}

// The original declares no destructor: the one at 0x004c19c7 stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x004c19c7 ??1tDropList@@UAE@XZ

// MATCH-ONLY: never called; it makes this unit emit the compiler's destructor (0x004c19c7), which
// the original's unit got from the vtable.
void tDropList_emit_destructor( tDropList *list )
{
	list->tDropList::~tDropList();
}

// FUNCTION: STARFLEETOP 0x004c1a25
void tDropList::vfunction8( const tRect *area )
{
	tObjBase::vfunction8( area );
	field_18e = field_34;
	if ( field_1b0 && field_1b0->size() )
		( (fn_004c2095_twin &)field_1cc ).fn_004c230c( field_14, area, &field_34, &(*field_1b0)[ field_1a0 ] );
}

// FUNCTION: STARFLEETOP 0x004c1aa4
bool tDropList::vfunction31( c_tListBox_Base_Event *event )
{
	return tButton::vfunction31( event );
}

// FUNCTION: STARFLEETOP 0x004c1ab0
void tDropList::vfunction43( tPoint pt )
{
	if ( field_18c )
	{
		c_0046aa10_message msg;
		msg.m_04 = 0;
		msg.id = field_1ac;
		fn_0046aa2b( &msg );
		fn_004c1d76();
	}
	else
	{
		c_0046aa10_message msg;
		msg.m_04 = 0;
		msg.id = field_1ac;
		fn_0046aa2b( &msg );
		field_18c = 1;
		fn_004c1b21();
	}
}

// FUNCTION: STARFLEETOP 0x004c1b21
void tDropList::fn_004c1b21()
{
	if ( field_18c )
	{
		for ( std::vector< tDropItem * >::iterator it = field_17c.begin(); it != field_17c.end(); ++it )
			delete *it;
		// MATCH-ONLY: the erase and the push_back below are the copies the linker shares among the
		// vectors of pointers, which the symbol table names for these element types.
		( (std::vector< tObject * > &)field_17c ).clear();

		int height = field_18e.bottom - field_18e.top;
		tPoint pt;
		pt.x = field_3C.x;
		pt.y = field_3C.y;
		int count = field_1a4;
		int above = pt.y / height - 1;
		if ( above > count / 2 )
			above = count / 2;
		if ( above > field_1a0 )
			above = field_1a0;
		field_198 = field_1a0 - above;
		field_19c = field_198 + count - 1;

		std::vector< tString > *list = field_1b0;
		if ( list )
		{
			if ( field_19c >= list->size() )
			{
				// The original subtracts both ends, so the first entry shown always becomes 0 here.
				int last = list->size() - 1;
				field_198 = field_198 - field_19c - last;
				if ( field_198 < 0 )
					field_198 = 0;
				field_19c = last;
			}

			int width = 0;
			for ( int n = field_198; n <= field_19c; ++n )
			{
				const tString &text = (*list)[n];
				int w = field_1cc.fn_004c22e8( text );
				if ( w > width )
					width = w;
			}

			for ( int i = field_198; i <= field_19c; ++i )
			{
				const tString *text = &(*list)[i];
				tDropItem *item = 0;
				pt.y = field_3C.y + ( i + 1 ) * height;
				item = new tDropItem( pt, &field_1cc, text, i, field_144.field_08.m_first[0],
					field_144.field_08.m_first[6], field_144.field_08.m_first[5],
					field_144.field_08.m_first[4], this, width );
				( (std::vector< fn_00534461_entry * > &)field_17c ).push_back( (fn_00534461_entry * const &)item );
			}

			if ( field_17c.size() == 1 )
				fn_004c1d76();
		}
	}
}

// FUNCTION: STARFLEETOP 0x004c1d76
void tDropList::fn_004c1d76()
{
	field_18c = 0;
	for ( tDropList_Items::iterator it = field_17c.begin(); it != field_17c.end(); ++it )
		(*it)->vfunction18();
	field_34 = field_18e;
}

// FUNCTION: STARFLEETOP 0x004c1dcb
void tDropList::fn_004c1dcb( int value )
{
	c_0046aa10_message msg;
	msg.m_04 = value;
	msg.id = field_1a8;
	fn_0046aa2b( &msg );
	fn_004c1d76();
}

// FUNCTION: STARFLEETOP 0x004c1e05
void tDropList::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 2:
		vfunction15( 1 );
		break;
	case 1:
		vfunction15( 0 );
		// falls through
	case 6:
		{
			vfunction42();
			tDropListData *data = dynamic_cast<tDropListData *>( field_0x4 );
			if ( data )
				field_1b0 = data->m18.field_10;
			if ( field_18c )
				fn_004c1d76();
		}
		// falls through
	case 3:
		{
			vfunction42();
			tDropListData *data = dynamic_cast<tDropListData *>( field_0x4 );
			if ( data )
			{
				if ( field_1a0 != data->m18.field_0 )
				{
					field_1a0 = data->m18.field_0;
					fn_0045f4c2();
				}
				field_1a4 = data->m18.field_4;
				field_1a8 = data->m18.field_8;
				field_1ac = data->m18.field_c;
			}
		}
		break;
	}
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c2478 ??_EtDropList@@WBBA@AEPAXI@Z
