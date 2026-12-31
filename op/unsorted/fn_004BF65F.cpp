#include <functional>
#include <map>
#include <memory>
#include "unsorted/tActionBase.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004bf6b9_owner.h"
#include "unsorted/tValueBase.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

#include "unsorted/g_009250a0_Owner.h"
#include "unsorted/g_00925078_Owner.h"
#include "unsorted/g_00925050_Owner.h"
#include "unsorted/g_00925028_Owner.h"
#include "unsorted/g_00925000_Owner.h"

void fn_004bd431();

#include "unsorted/fn_004bf7d9_tree.h"

// HYPOTHESIS: the registry keeps its map of names to value objects at +4.
struct fn_004bf6b9_layout
{
	char m00[4];
	std::map<tString, tValueBase*> m04;
};

// FUNCTION: STARFLEETOP 0x004bf65f
tValueBase* fn_004bf6b9_owner::dc_FindValueByName( const char* name )
{
	fn_004bf6b9_layout* self = (fn_004bf6b9_layout*)this;
	tValueBase* result = 0;
	std::map<tString, tValueBase*>::iterator it;
	{
		tString key( name );
		it = self->m04.find( key );
	}
	if( it != self->m04.end() )
		result = (*it).second;
	return result;
}

// FUNCTION: STARFLEETOP 0x004bf6b9
bool fn_004bf6b9_owner::dc_SetStringValue( long arg1, long arg2 )
{
	tValue<tString>* value = (tValue<tString>*)dc_FindValueByName( (const char*)arg1 );
	if( value == 0 )
		return false;
	*value = *(const tString*)arg2;
	return true;
}

// The same map as fn_004bf6b9_layout's, in the model the two lookups below need.
struct fn_004bf6ea_layout
{
	char m00[4];
	fn_004bf7d9_tree m04;
};

// FUNCTION: STARFLEETOP 0x004bf6ea
tValueBase* fn_004bf6b9_owner::fn_004bf6ea( long name )
{
	fn_004bf6ea_layout* self = (fn_004bf6ea_layout*)this;
	unsigned int count = self->m04.size();
	tValueBase* result = 0;
	if( count == 0 )
		return 0;
	fn_004bf7d9_tree::iterator it;
	{
		tString key( (const char*)name );
		self->m04.dc_FindKey( it, key );
	}
	if( !( it == self->m04.end() ) )
		result = it.fNode->value;
	return result;
}

// FUNCTION: STARFLEETOP 0x004bf74f
bool fn_004bf6b9_owner::dc_SetFloatValue( long arg1, float arg2 )
{
	tMinMaxFloat* value = dc_FindFloatValue( arg1 );
	if( value == 0 )
		return false;
	value->vfunction3( arg2 );
	return true;
}

// FUNCTION: STARFLEETOP 0x004bf774
tMinMaxFloat* fn_004bf6b9_owner::dc_FindFloatValue( long name )
{
	fn_004bf6ea_layout* self = (fn_004bf6ea_layout*)this;
	unsigned int count = self->m04.size();
	tMinMaxFloat* result = 0;
	if( count == 0 )
		return 0;
	fn_004bf7d9_tree::iterator it;
	{
		tString key( (const char*)name );
		self->m04.dc_FindKey( it, key );
	}
	if( !( it == self->m04.end() ) )
		result = (tMinMaxFloat*)it.fNode->value;
	return result;
}

// FUNCTION: STARFLEETOP 0x004bf7d9
fn_004bf7d9_tree::iterator& fn_004bf7d9_tree::dc_FindKey( iterator& result, const tString& key ) const
{
	iterator p = dc_FindLowerBound( key );
	result = ( p == end() || key.mStrCmp( p.fNode->key ) < 0 ) ? end() : p;
	return result;
}

// FUNCTION: STARFLEETOP 0x004bf81a
fn_004bf7d9_tree::node* fn_004bf7d9_tree::dc_FindLowerBound( const tString& key ) const
{
	node* x = fHead->parent;
	node* y = fHead;
	while( x != fNil )
	{
		if( x->key.mStrCmp( key ) < 0 )
			x = x->right;
		else
		{
			y = x;
			x = x->left;
		}
	}
	return y;
}

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object is not known.
// FUNCTION: STARFLEETOP 0x004bf864
void fn_004bf864()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix whose name is not known.
// FUNCTION: STARFLEETOP 0x004bf875
tMatrix g_009250c8;

// FUNCTION: STARFLEETOP 0x004bf887
void fn_004bf887()
{
	fn_004d35ac( &g_009250a0_Owner::g_009250a0, "DesireGameSpeed" );
	fn_004d35ac( &g_00925078_Owner::g_00925078, "DesireSoundVolume" );
	fn_004d35ac( &g_00925050_Owner::g_00925050, "DesireMusicVolume" );
	fn_004d35ac( &g_00925028_Owner::g_00925028, "DesireVoiceVolume" );
	fn_004d35ac( &g_00925000_Owner::g_00925000, "DesireScrollSpeed" );
}

// FUNCTION: STARFLEETOP 0x004bf8d6
void fn_004bf8d6()
{
	fn_004d35bf("DesireGameSpeed", false);
	fn_004d35bf("DesireSoundVolume", false);
	fn_004d35bf("DesireMusicVolume", false);
	fn_004d35bf("DesireVoiceVolume", false);
	fn_004d35bf("DesireScrollSpeed", false);
}
