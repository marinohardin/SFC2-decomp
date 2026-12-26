// Unit:      unsorted/fn_0067E000.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#define TRADIOGROUP_UNCALLED_MEMBERS	// MATCH-ONLY: see unsorted/tFleetEntry.h
#include "unsorted/tVisGroup.h"
#include "unsorted/tValueBtn.h"
#include "unsorted/tVisGroupAsset.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tSeqScene.h"
#include "unsorted/tFleetEntry.h"
#include "unsorted/tValueBase.h"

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
