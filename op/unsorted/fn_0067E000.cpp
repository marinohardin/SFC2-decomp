// Unit:      unsorted/fn_0067E000.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#define TRADIOGROUP_UNCALLED_MEMBERS	// MATCH-ONLY: see unsorted/tFleetEntry.h
#include "unsorted/tVisGroup.h"
#include "unsorted/tValueBtn.h"
#include "unsorted/tVisGroupAsset.h"
#define TMAINSTAGE_FN_00674A00 1	// MATCH-ONLY: 0x0067ea20 calls slot 49 of the stage
#include "unsorted/tUIStage.h"
#include "unsorted/tSeqScene.h"
#include "unsorted/tFleetEntry.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tCastMgr.h"
#include "unsorted/tBufferStream.h"
#include "unsorted/fn_00679a30_tree.h"
#include "unsorted/fn_006791a0_vector.h"

#include "unsorted/fn_006785c0_StringVector.h"
#include "unsorted/fn_0067d9b0_Object.h"

// MATCH-ONLY: the original inlines this into 0x0067e8c0; the copy at 0x004a0384 is not claimed.
inline void tNotifiee::fn_004a0384()
{
	if ( field_0x4 )
		field_0x4->fn_00671410( this );
	field_0x4 = 0;
}

// HYPOTHESIS: 0x0067e940 looks for the button with an id among the children that start at the
// one given.
tVisGroup *fn_0067e940( tVisObject *pFirst, int *pId );

extern tMainStage* g_00c690d0;

// FUNCTION: STARFLEETOP 0x0067e340
void tVisGroup::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	tVisGroupAsset *groupAsset = dynamic_cast< tVisGroupAsset * >( asset );
	if ( asset )
	{
		field_64 = groupAsset->field_BC;
		field_68.fn_0067ed50( groupAsset->field_6C );
		for ( std::vector< c_0067b2b0 >::iterator it = groupAsset->field_5C.begin(); it != groupAsset->field_5C.end(); ++it )
		{
			// HYPOTHESIS: the element's three words after its vftable: an id and a position.
			int id = fn_0067cc50( *(int*) &it->field_04[0] );
			if ( g_00c690d0 )
				g_00c690d0->fn_00674840( id, this, *(int*) &it->field_04[4], *(int*) &it->field_04[8], -1 );
		}
		fn_0067d6a0( 0 );
		// HYPOTHESIS: the children answer slot 39, which only tVisGroup declares so far.
		for ( tVisObject *child = field_24; child; child = child->field_04 )
			( (tVisGroup*) child )->vfunction40();
	}
}

// FUNCTION: STARFLEETOP 0x0067e3f0
void tSeqScene::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	tCastItem *item = dynamic_cast< tCastItem * >( asset );
	if ( item )
		fn_0067e430( item->field_04, 0 );
}

tStream& fn_0067d9b0( tStream& stream, fn_0067d9b0_Object& object );
void *fn_00695150( int zero, int size );

// HYPOTHESIS: the original expands a 2-byte swap, a 4-byte swap and the read of a 4-byte value here;
// their names are not known.
// MATCH-ONLY: __forceinline, as the budget used up in 0x0067e430 below would leave them calls.
__forceinline unsigned short fn_0067e430_swap2( unsigned short v )
{
	return (unsigned short)( ( v >> 8 ) | ( v << 8 ) );
}

__forceinline void fn_0067e430_swap4( unsigned short* p )
{
	unsigned short hi = p[1];
	unsigned short lo = p[0];
	hi = fn_0067e430_swap2( hi );
	lo = fn_0067e430_swap2( lo );
	p[0] = hi;
	p[1] = lo;
}

inline tStream& fn_0067e430_read( tStream& stream, int& value )
{
	stream.fn_slot2( &value, 4 );
	if ( stream.fSwap )
		fn_0067e430_swap4( (unsigned short*)&value );
	return stream;
}

#include "unsorted/fn_0067eaa0_map.h"	// the constructor of the map in c_00678500, out of line here







// MATCH-ONLY: c_00678500 with the library's containers written out, as this function expands and
// calls their members; tAsset.h declares the class as bytes.
struct fn_0067e430_Desc
{
	struct vector
	{
		typedef fn_006791a0_vector::entry entry;

		vector( const std::allocator< entry >& al = std::allocator< entry >() )
			: m_allocator( al ), m_first( 0 ), m_last( 0 ), m_end( 0 ) {}
		~vector() { ( (fn_006785c0_StringVector *)this )->fn_006785c0(); }

		std::allocator< entry >	m_allocator;
		entry	*m_first;
		entry	*m_last;
		entry	*m_end;
	};
	struct map
	{
		map( const std::less< tString >& less = std::less< tString >(),
			const std::allocator< int >& al = std::allocator< int >() )
		{
			( (fn_0067eaa0_map *)this )->fn_0067eaa0( less, al );
		}
		~map() { ( (fn_00679a30_tree *)this )->fn_00679a30(); }

		char	m_pad[ 0x14 ];
	};

	fn_0067e430_Desc() { field_24 = 0; }

	vector	field_00;
	map	field_10;
	int	field_24;
	tString	field_28;
};
typedef char fn_0067e430_Desc_size_check[ sizeof( fn_0067e430_Desc ) == sizeof( c_00678500 ) ? 1 : -1 ];

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// vector's destructor (0x006785c0) stays a call at the return without memory and is expanded at the
// last one, with the element's (0x006848e0) a call, as in the original; what used that budget is
// not recovered.
inline int fn_0067e430_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// Reads the sequence of a cast item: the head, a run of frames of 9-byte entries that stays in the
// item's data, two names and the machine's description.
// FUNCTION: STARFLEETOP 0x0067e430
bool tSeqScene::fn_0067e430( int param_1, bool param_2 )
{
	void *data = ( (tCastMgr *)&g_00c69100 )->fn_00677460( param_1 );
	if ( !data )
		return false;
	tBufferStream stream( data );
	vfunction42();
	fn_0067e430_Desc desc;
	fn_0067d9b0_Object head;
	fn_0067d9b0( stream, head );
	field_E0 = head.field_00;
	field_E4 = head.field_02;
	field_F4 = (short)head.field_04;
	field_F8 = (short)head.field_06;
	field_FC = head.field_08;
	field_DC = (int)fn_00695150( 1, field_E0 * field_E4 * 12 );
	if ( !field_DC )
	{
		vfunction42();
		( (tCastMgr *)&g_00c69100 )->fn_006777f0( param_1 );
		return false;
	}
	field_D8 = field_D4 = (int)stream.fn_position();
	for ( unsigned int i = 0; i < (unsigned int)field_E0; i++ )
	{
		unsigned char count;
		( (tStream&)stream ).fn_slot2( &count, 1 );
		stream.fn_skip( count );
	}
	fn_0067e430_read( stream, field_100 );
	fn_0067e430_read( stream >> field_130 >> field_104, field_12C );
	fn_0067e430_read( stream, field_64 );
	( (c_00678500 *)&desc )->fn_0067f6e0( stream );
	field_68.fn_0067ed50( *(c_00678500 *)&desc );
	field_48 = param_1;
	vfunction43();
	if ( param_2 )
		vfunction40();
	fn_0067e430_budget( (const int*)this );
	fn_0067e430_budget( (const int*)this );
	fn_0067e430_budget( (const int*)this );
	fn_0067e430_budget( (const int*)this );
	fn_0067e430_budget( (const int*)this );
	fn_0067e430_budget( (const int*)this );
	fn_0067e430_budget( (const int*)this );
	fn_0067e430_budget( (const int*)this );
	return true;
}

// HYPOTHESIS: the slots of tRadioGroup's vftable past tVisObject's: slot 41 (0x0067e870) takes one
// word, which 0x0067e7d0 builds as a tPoint; tVisGroup.h declares that slot without an argument,
// because tSeqScene's takes none.
class fn_0067e7d0_slots : public tVisObject
{
public:
	virtual void vfunction37();
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41( int id );
	virtual void vfunction42( tPoint pt );
};

// HYPOTHESIS: tells the button it was pressed, with the event type 9.
// FUNCTION: STARFLEETOP 0x0067e790
void tRadioGroup::fn_0067e790( tVisGroup *pButton )
{
	if ( pButton )
	{
		c_tListBox_Base_Event event;
		event.field_00 = 9;
		event.field_04 = 0;
		event.field_08 = 0;
		event.field_0C = pButton->field_48;
		event.field_10 = pButton;
		event.field_14 = 1;
		pButton->vfunction31( &event );
	}
}

// FUNCTION: STARFLEETOP 0x0067e7d0
bool tRadioGroup::vfunction31_for_tVisGroup(int *param_1)
{
	if ( param_1[0] == 9 )
	{
		tVisObject *button = (tVisObject*) param_1[4];
		if ( (int) button == field_104 )
			return true;
		// A button's id is its place among the children, the last child's being 1.
		int before = 0;
		int count = 0;
		bool found = false;
		for ( tVisObject *child = field_24; child; child = child->field_04 )
		{
			if ( child == button )
				found = true;
			else if ( !found )
				before++;
			count++;
		}
		int id = count - before;
		if ( found )
		{
			if ( field_104 )
				fn_0067e790( (tVisGroup*) field_104 );
			field_108 = field_10c;
			field_10c = id;
			field_104 = (int) button;
			( (fn_0067e7d0_slots*) (tVisObject*) this )->vfunction42( tPoint( 0, 0 ) );
		}
	}
	return tVisGroup::vfunction31( (c_tListBox_Base_Event*) param_1 );
}

// FUNCTION: STARFLEETOP 0x0067e870
void tRadioGroup::fn_0067e870( int param_1 )
{
	field_68.fn_0067f090( this, 2, 0 );
	if ( field_0x4 )
	{
		tValue< long > *value = dynamic_cast< tValue< long > * >( field_0x4 );
		if ( value )
		{
			long selected = vfunction20();
			value->vfunction2( selected );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0067e8c0
void tRadioGroup::vfunction37( tAsset *asset )
{
	tVisGroup::vfunction37( asset );
	tRadioGroupAsset *groupAsset = dynamic_cast< tRadioGroupAsset * >( asset );
	if ( groupAsset && groupAsset->field_C0.mStrLen() )
	{
		m08 = groupAsset->field_C0;
		fn_Rejoin();
	}
}

// FUNCTION: STARFLEETOP 0x0067e940
tVisGroup *fn_0067e940( tVisObject *pFirst, int *pId )
{
	while ( pFirst->field_04 )
		pFirst = pFirst->field_04;
	for ( ; pFirst; pFirst = pFirst->field_08 )
	{
		tValueBtn *button = dynamic_cast< tValueBtn * >( (tObjBase*) pFirst );
		if ( button )
		{
			if ( *pId == 1 )
				return (tVisGroup*) (tObjBase*) button;
			--*pId;
		}
		if ( pFirst->field_24 )
		{
			tVisGroup *found = fn_0067e940( pFirst->field_24, pId );
			if ( found )
				return found;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0067e9b0
void tRadioGroup::fn_0067e9b0( int id )
{
	if ( id != field_10c && id >= 1 )
	{
		int wanted = id;
		tVisGroup *button = fn_0067e940( field_24, &wanted );
		if ( button )
		{
			fn_0067e790( (tVisGroup*) field_104 );
			fn_0067e790( button );
			field_104 = (int) button;
			field_108 = field_10c;
			field_10c = id;
		}
	}
}

tVisObject *fn_00685320( int kind, int id );	// HYPOTHESIS: makes the object of an asset's kind

// The group of an id: the one the stage makes, or else a new one of the kind its asset names.
// FUNCTION: STARFLEETOP 0x0067ea20
tVisObject* fn_0067ea20( int id )
{
	tVisObject *object = 0;
	if ( id )
	{
		if ( g_00c690d0 )
			object = g_00c690d0->vfunction50( id );
		if ( !object )
		{
			tAsset *asset = (tAsset *)g_00c69100.fn_00677060( id );
			if ( asset )
			{
				tVisObject *made = fn_00685320( (unsigned short)asset->field_30, id );
				if ( made )
				{
					made->field_48 = id;
					tVisGroup *group = dynamic_cast< tVisGroup * >( made );
					if ( !group )
						delete made;
					return group;
				}
			}
		}
	}
	return object;
}

// HYPOTHESIS: the map in fn_0067e430_Desc, with a per-instance nil node.
// MATCH-ONLY: fn_0067eaa0_map holds the 0x14-byte tree as bytes.
// Initialize its fields directly, without placement new and its cleanup path; it returns the map,
// as the constructor it stands for does.
// FUNCTION: STARFLEETOP 0x0067eaa0
fn_0067eaa0_map* fn_0067eaa0_map::fn_0067eaa0( const std::less< tString >& less, const std::allocator< int >& al )
{
	fn_00678ea0_tree *tree = (fn_00678ea0_tree *)m_pad;
	tree->m_allocator = al;
	tree->m_less = less;
	tree->m_multi = false;
	tree->_Init();
	return this;
}
