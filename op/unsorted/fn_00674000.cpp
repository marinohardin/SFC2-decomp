// Unit:      unsorted/fn_00674000.cpp
// Functions: 0x00674070 to 0x00674d90, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#define C_00C690D0_OBJECT_FN_00674800 1
#define TMAINSTAGE_FN_00674A00 1
#include "unsorted/c_00692f60_Error.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/fn_00685ac0_owner.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tAsset.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/fn_00674980_Owner.h"
#include "unsorted/tUIStage.h"

// HYPOTHESIS: a string with a word beside it; its copy constructor is all that is known.
struct fn_00674070_Entry
{
	fn_00674070_Entry( const fn_00674070_Entry &other );

	tString field_00;
	short field_28;
};

// FUNCTION: STARFLEETOP 0x00674070
fn_00674070_Entry::fn_00674070_Entry( const fn_00674070_Entry &other )
	: field_00( other.field_00 ), field_28( other.field_28 )
{
}

// FUNCTION: STARFLEETOP 0x00674090
void c_00c690d0_Strings::fn_00674090()
{
	tString name( "uq3.txt" );
	fn_00673b20( name, 0 );
}

// FUNCTION: STARFLEETOP 0x006740f0
const tString &c_00c690d0_Strings::fn_006740f0( int id )
{
	static tString sEmpty( g_0083b344 );
	if ( (unsigned int)id > 0 && (unsigned int)id <= m4b4.size() )
		return *m4b4[ id - 1 ];
	return sEmpty;
}

// HYPOTHESIS: the map at +0x4a0 of the object at 0x00c690d0, ids by name; written int as in the
// symbol of the _Lbound (0x00684790) the original shares between its maps.
typedef std::map<tString, int, less_ss> fn_00674170_map;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> fn_00674170_map::_Imp::_Nodeptr fn_00674170_map::_Imp::_Lbound( const tString& _Kv ) const;

// FUNCTION: STARFLEETOP 0x00674170
int fn_00674170( const tString &name )
{
	if ( g_00c690d0 )
	{
		fn_00674170_map::iterator it = ( (fn_00674170_map *)( g_00c690d0->pad_000 + 0x4a0 ) )->find( name );
		if ( it != ( (fn_00674170_map *)( g_00c690d0->pad_000 + 0x4a0 ) )->end() )
			return (*it).second;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006741e0
int fn_006741e0( const char *name )
{
	tString text( name );
	return fn_00674170( text );
}

// FUNCTION: STARFLEETOP 0x00674250
void c_00c690d0_Object::fn_00674250( int id )
{
	tVisGroup *group = fn_00674780( id );
	if ( group )
		group->vfunction40();
}

// FUNCTION: STARFLEETOP 0x006746d0
void c_00c690d0_Object::fn_006746d0( int a, int b )
{
	field_47C = 0;
	if ( field_480 )
	{
		tObjBase *object = field_480;
		field_480 = 0;
		( (tObjBase *)this )->vfunction6( object, true );
		delete object;
	}
	if ( field_484 )
	{
		delete field_484;
		field_484 = 0;
	}
	if ( field_52C )
	{
		void (*callback)( int, int ) = field_52C;
		int value = field_530;
		field_52C = 0;
		field_530 = 0;
		callback( b, value );
	}
}

// FUNCTION: STARFLEETOP 0x00674750
tObjBase *c_00c690d0_Object::fn_00674750( int id )
{
	tObjBase *found = 0;
	if ( id == 0 )
		return 0;
	for ( tVisObject *child = ( (tObjBase *)this )->field_24; child && !found; child = child->field_04 )
		found = ( (fn_00685ac0_owner *)child )->fn_00685ac0( id );
	return found;
}

// FUNCTION: STARFLEETOP 0x00674780
tVisGroup *c_00c690d0_Object::fn_00674780( int id )
{
	if ( id )
	{
		tObjBase *found = fn_00674750( id );
		if ( found )
			return dynamic_cast< tVisGroup * >( (tVisObject *)found );
		c_00677060_Result *asset = g_00c69100.fn_00677060( id );
		if ( asset && ( (tAsset *)asset )->fn_00675bf0() )
		{
			tVisObject *made = fn_00674840( id, this, 0, 0, -1 );
			return dynamic_cast< tVisGroup * >( made );
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00674800
tVisObject *c_00c690d0_Object::fn_00674800( int id, c_00c690d0_Object *parent )
{
	if ( id == 0 )
		return 0;
	tVisObject *found = (tVisObject *)fn_00674750( id );
	if ( !found )
		found = fn_00674840( id, parent, 0, 0, -1 );
	return found;
}

// FUNCTION: STARFLEETOP 0x00674980
void fn_00674980_Owner::fn_00674980( tObjBase *object )
{
	( (tMainStage *)this )->m488 = true;
	( (tMainStage *)this )->m4c4.vfunction5( object );
}

// FUNCTION: STARFLEETOP 0x006749a0
void tMainStage::fn_006749a0( long arg1 )
{
	tVisObject *keep = (tVisObject *)arg1;
	while ( keep && keep->field_0C != (tVisObject *)this )
		keep = keep->field_0C;
	tVisObject *next;
	for ( tVisObject *child = field_24; child; child = next )
	{
		next = child->field_04;
		if ( child != keep && (int)child != field_480 )
			child->fn_0067cee0();
	}
}

// FUNCTION: STARFLEETOP 0x00674a00
void tMainStage::fn_00674a00( tVisObject *object )
{
	if ( object == (tVisObject *)this )
	{
		fn_006749a0( 0 );
		return;
	}
	tVisObject *next;
	for ( tVisObject *child = object->field_24; child; child = next )
	{
		next = child->field_04;
		child->fn_0067cee0();
	}
}
