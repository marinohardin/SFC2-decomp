// Unit:      unsorted/tVarButtonGroup.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tVisGroup.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisGroupAsset.h"
#include "unsorted/tFleetEntry.h"
#include "unsorted/tPushToggle.h"

// HYPOTHESIS: the object at 0x00c690d0; its class is not known here. 0x00674840 takes a made
// object, the group it goes into, two values from the asset's element and -1.
class fn_00674840_Owner
{
public:
	void fn_00674840( int object, tVisGroup *group, int a, int b, int c );
};

extern fn_00674840_Owner *g_00c690d0;

// FUNCTION: STARFLEETOP 0x004bebc9
void tVarButtonGroup::fn_004bebc9( tAsset *asset )
{
	// HYPOTHESIS: the reduced declaration does not derive from tVisGroup yet, hence the cast.
	tVisGroup *group = (tVisGroup*) this;
	group->field_48 = asset->field_04;
	tVisGroupAsset *groupAsset = dynamic_cast< tVisGroupAsset * >( asset );
	if ( groupAsset )
	{
		group->field_64 = groupAsset->field_BC;
		group->field_68.fn_0067ed50( groupAsset->field_6C );
		for ( std::vector< c_0067b2b0 >::iterator it = groupAsset->field_5C.begin(); it != groupAsset->field_5C.end(); ++it )
		{
			// HYPOTHESIS: the element's three words after its vftable: an id and two values.
			int object = group->fn_0067cc50( *(int*) &it->field_04[0] );
			if ( g_00c690d0 )
				g_00c690d0->fn_00674840( object, group, *(int*) &it->field_04[4], *(int*) &it->field_04[8], -1 );
		}
		group->fn_0067d6a0( 0 );
		// HYPOTHESIS: the children answer slot 39, which only tVisGroup declares so far.
		for ( tVisObject *child = group->field_24; child; child = child->field_04 )
			( (tVisGroup*) child )->vfunction40();
	}
}

// FUNCTION: STARFLEETOP 0x004bec5f
bool tVarButtonGroup::fn_004bec5f( c_tListBox_Base_Event *event )
{
	// HYPOTHESIS: the reduced declaration does not derive from tVisGroup yet, hence the cast.
	return ( (tVisGroup*) this )->tVisGroup::vfunction31( event );
}

// FUNCTION: STARFLEETOP 0x004bec6b
tVarImageBtn *tVarButtonGroup::fn_004bec6b( const char *name )
{
	tString wanted( name );
	// HYPOTHESIS: the reduced declaration does not derive from tVisGroup yet, hence the cast.
	for ( tVisObject *child = ( (tVisGroup*) this )->field_24; child; child = child->field_04 )
	{
		tVarImageBtn *button = dynamic_cast< tVarImageBtn * >( (tObjBase*) child );
		if ( button && wanted == button->m08 )
			return button;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004becea
void tVarButtonGroup::fn_004becea( const char *prefix )
{
	// HYPOTHESIS: like tRadioGroup, the group carries a tVisNotifiee at +0xd4, after tVisGroup.
	tVisNotifiee *self = (tVisNotifiee*) ( (char*) this + 0xd4 );
	tString name( prefix );
	name = name + ".";
	self->m08 = name + self->m08;
	for ( tVisObject *child = ( (tVisGroup*) this )->field_24; child; child = child->field_04 )
	{
		tVisNotifiee *notifiee = dynamic_cast< tVisNotifiee * >( (tObjBase*) child );
		if ( notifiee && !dynamic_cast< tPushBtn * >( (tObjBase*) child ) )
		{
			notifiee->m08 = name + notifiee->m08;
			notifiee->fn_004a0384();
			notifiee->fn_00684920( notifiee->m08 );
		}
	}
}
