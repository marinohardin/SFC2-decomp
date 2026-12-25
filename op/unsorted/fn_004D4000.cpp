// Unit:      unsorted/fn_004D4000.cpp
// Functions: 0x004d406d to 0x004d4d7c, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tUIStage.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/tFleetEntry.h"	// tRadioGroup
#include "unsorted/tSFCRadio.h"
#include "unsorted/fn_004bf26c_owner.h"

extern c_00c690d0_Object *g_p00c690d0;
long fn_004d406d( const char* name );
int fn_00675ec0( const tString& name );

// HYPOTHESIS: the object 0x00674750 returns for a group; 0x00685ac0 finds one of its children.
class fn_00685ac0_owner
{
public:
	tVisObject* fn_00685ac0( long id );
};

#include "unsorted/fn_00685a90_owner.h"
#include "unsorted/fn_004d4d08_tree.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tVisGroupAsset.h"

void fn_0046abd1( int *param_1, int *param_2 );

// FUNCTION: STARFLEETOP 0x004d406d
long fn_004d406d( const char* name )
{
	tString text( name );
	return fn_00675ec0( text );
}

// FUNCTION: STARFLEETOP 0x004d40b1
fn_004d3ef7_object* tUIStage::fn_004d40b1( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6 )
{
	tString name( "t%" );
	if ( !arg2 )
		name += (const char*)arg1;
	else
		name += (const char*)arg2;
	// HYPOTHESIS: 0x004d4687 returns the asset's id; tUIStage.h declares a pointer.
	unsigned long id = (unsigned long)fn_004d4687( arg1 );
	if ( id > 0 )
	{
		tAsset* asset = (tAsset*)g_00c69100.fn_00677060( id );
		if ( asset && asset->fn_00675bf0() )
		{
			tVisGroupAsset* scene;
			if ( arg4 )
			{
				unsigned long sceneId = (unsigned long)fn_004d4687( arg4 );
				scene = (tVisGroupAsset*)g_00c69100.fn_00677060( sceneId );
				if ( !scene )
					return 0;
				if ( !arg3 )
					arg3 = (long)( g_p00c690d0 ? g_p00c690d0->fn_00674750( sceneId ) : 0 );
			}
			else
				scene = fn_004d3fd6();
			if ( !arg3 )
				arg3 = (long)g_p00c690d0;
			tVisObject* object = fn_00674840( id, (tVisGroup*)arg3, 0, 0, -1 );
			tVisGroup* group = dynamic_cast< tVisGroup* >( object );
			if ( group )
			{
				bool found = false;
				int x = 0;
				int y = 0;
				for ( std::vector< c_0067b2b0 >::iterator it = scene->field_5C.begin(); it != scene->field_5C.end(); ++it )
				{
					// HYPOTHESIS: the element's words after its vftable: the asset's id, left and top.
					tAsset* child = (tAsset*)g_00c69100.fn_00677060( *(int*) &it->field_04[0] );
					if ( child->field_08 == name )
					{
						found = true;
						x = *(int*) &it->field_04[4];
						y = *(int*) &it->field_04[8];
						group->vfunction7( x, y );
						break;
					}
				}
				int width, height;
				fn_0046abd1( &width, &height );
				int dx = ( width - arg5 ) / 2;
				int dy = ( height - arg6 ) / 2;
				if ( dx || dy )
					group->fn_0067cd70( dx, dy );
				if ( arg3 != (long)g_p00c690d0 )
				{
					( (tVisGroup*)arg3 )->field_34.mSet( 0, 0, 0, 0 );
					( (tVisGroup*)arg3 )->fn_0067d6a0( 0 );
				}
				group->vfunction40();
				if ( found )
				{
					group->vfunction7( x, y );
					fn_0046abd1( &width, &height );
					dx = ( width - arg5 ) / 2;
					dy = ( height - arg6 ) / 2;
					if ( dx || dy )
						group->fn_0067cd70( dx, dy );
				}
				return (fn_004d3ef7_object*)object;
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004d42e6
fn_004d3ef7_object* tUIStage::fn_004d42e6( long arg1, long arg2, long arg3, long arg4 )
{
	tString name( "t%" );
	if ( !arg2 )
		name += (const char*)arg1;
	else
		name += (const char*)arg2;
	unsigned long id = (unsigned long)fn_004d4687( arg1 );
	if ( id > 0 )
	{
		tAsset* asset = (tAsset*)g_00c69100.fn_00677060( id );
		if ( asset && asset->fn_00675bf0() )
		{
			tVisGroupAsset* scene;
			if ( arg4 )
			{
				unsigned long sceneId = (unsigned long)fn_004d4687( arg4 );
				scene = (tVisGroupAsset*)g_00c69100.fn_00677060( sceneId );
				if ( !scene )
					return 0;
				if ( !arg3 )
					arg3 = (long)( g_p00c690d0 ? g_p00c690d0->fn_00674750( sceneId ) : 0 );
			}
			else
				scene = fn_004d3fd6();
			if ( !arg3 )
				arg3 = (long)g_p00c690d0;
			tVisObject* object = fn_00674840( id, (tVisGroup*)arg3, 0, 0, -1 );
			tVisGroup* group = dynamic_cast< tVisGroup* >( object );
			if ( group )
			{
				bool found = false;
				int x = 0;
				int y = 0;
				for ( std::vector< c_0067b2b0 >::iterator it = scene->field_5C.begin(); it != scene->field_5C.end(); ++it )
				{
					tAsset* child = (tAsset*)g_00c69100.fn_00677060( *(int*) &it->field_04[0] );
					if ( child->field_08 == name )
					{
						found = true;
						x = *(int*) &it->field_04[4];
						y = *(int*) &it->field_04[8];
						group->vfunction7( x, y );
						break;
					}
				}
				if ( arg3 != (long)g_p00c690d0 )
				{
					( (tVisGroup*)arg3 )->field_34.mSet( 0, 0, 0, 0 );
					( (tVisGroup*)arg3 )->fn_0067d6a0( 0 );
				}
				group->vfunction40();
				if ( found )
					group->vfunction7( x, y );
				return (fn_004d3ef7_object*)object;
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004d449a
void tUIStage::fn_004d449a( long arg1, long arg2 )
{
	int id = (int)fn_004d4687( arg1 );
	if ( id > 0 )
	{
		tVisObject* object = (tVisObject*)( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		tVisGroup* group = dynamic_cast< tVisGroup* >( object );
		if ( group )
		{
			tString name( "t%" );
			if ( arg2 )
				name += (const char*)arg2;
			else
				name += (const char*)arg1;
			std::vector< c_0067b2b0 >& items = fn_004d3fd6()->field_5C;
			for ( std::vector< c_0067b2b0 >::iterator it = items.begin(); it != items.end(); ++it )
			{
				tAsset* child = (tAsset*)g_00c69100.fn_00677060( *(int*) &it->field_04[0] );
				if ( child->field_08 == name )
				{
					group->vfunction7( *(int*) &it->field_04[4], *(int*) &it->field_04[8] );
					tVisGroup* parent = (tVisGroup*)group->field_0C;
					if ( parent != (tVisGroup*)g_p00c690d0 )
					{
						parent->field_34.mSet( 0, 0, 0, 0 );
						parent->fn_0067d6a0( 0 );
					}
					break;
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004d459c
void tUIStage::fn_004d459c( long arg1 )
{
	fn_004d45b4( fn_004d4687( arg1 ) );
}

// FUNCTION: STARFLEETOP 0x004d45b4
bool tUIStage::fn_004d45b4( tVisObject* arg1 )
{
	if ( (unsigned long)arg1 > 0 )
	{
		tObjBase* object = g_p00c690d0 ? g_p00c690d0->fn_00674750( (int)arg1 ) : 0;
		if ( object )
			object->fn_0067cee0();
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004d45e6
void tUIStage::fn_004d45e6( long arg1 )
{
	fn_004d45fe( fn_004d4687( arg1 ) );
}

// FUNCTION: STARFLEETOP 0x004d45fe
bool tUIStage::fn_004d45fe( tVisObject* arg1 )
{
	if ( (unsigned long)arg1 > 0 )
	{
		tObjBase* object = g_p00c690d0 ? g_p00c690d0->fn_00674750( (int)arg1 ) : 0;
		if ( object )
		{
			( (tVisObject*)object )->fn_0067ce90();
			return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004d4630
void tUIStage::fn_004d4630( long arg1 )
{
	fn_004d4648( fn_004d4687( arg1 ) );
}

// FUNCTION: STARFLEETOP 0x004d4648
bool tUIStage::fn_004d4648( tVisObject* arg1 )
{
	if ( (unsigned long)arg1 > 0 )
	{
		tObjBase* object = g_p00c690d0 ? g_p00c690d0->fn_00674750( (int)arg1 ) : 0;
		if ( object )
			object->vfunction18();
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004d4687
tVisObject* tUIStage::fn_004d4687( long arg1 )
{
	char name[ 200 ];
	fn_004d4bbe( arg1, name );
	unsigned long id = fn_004d406d( name );
	if ( id <= 0 )
	{
		fn_004d4aac( (const char*)arg1, name );
		id = fn_004d406d( name );
		if ( id <= 0 )
			id = fn_004d406d( (const char*)arg1 );
	}
	return (tVisObject*)id;
}

// FUNCTION: STARFLEETOP 0x004d46e3
void tUIStage::fn_004d46e3( long arg1 )
{
	tVisObject* id = fn_004d4687( arg1 );
	tObjBase* object = g_p00c690d0 ? g_p00c690d0->fn_00674750( (int)id ) : 0;
	if ( object )
		object->field_0C->fn_0067d870( (tVisObject*)object, 0 );
}

// FUNCTION: STARFLEETOP 0x004d4728
fn_004d3ef7_object* tUIStage::fn_004d4728( long arg1, long arg2 )
{
	tVisObject* object = 0;
	tVisObject* id = fn_004d4687( arg1 );
	tObjBase* group = g_p00c690d0 ? g_p00c690d0->fn_00674750( (int)id ) : 0;
	if ( group )
	{
		if ( !arg2 )
			return (fn_004d3ef7_object*)group;
		object = ( (fn_00685a90_owner*)group )->fn_00685a90( tString( (const char*)arg2 ) );
		if ( !object )
		{
			char name[ 200 ];
			fn_004d4bbe( arg2, name );
			object = ( (fn_00685a90_owner*)group )->fn_00685a90( tString( name ) );
			if ( !object )
			{
				fn_004d4aac( (const char*)arg2, name );
				object = ( (fn_00685a90_owner*)group )->fn_00685a90( tString( name ) );
			}
		}
	}
	return (fn_004d3ef7_object*)object;
}

// FUNCTION: STARFLEETOP 0x004d482a
bool tUIStage::fn_004d482a( long arg1, long arg2, long arg3, long arg4 )
{
	tObjBase* object;
	if ( arg2 == 0 )
	{
		tVisObject* id = fn_004d4687( arg1 );
		object = g_p00c690d0 ? g_p00c690d0->fn_00674750( (int)id ) : 0;
	}
	else
		object = (tObjBase*)fn_004d4728( arg1, arg2 );
	if ( !object )
		return false;
	object->fn_0067cd70( arg3, arg4 );
	return true;
}

// FUNCTION: STARFLEETOP 0x004d4877
long tUIStage::fn_004d4877( long arg1, long arg2 )
{
	long result = -1;
	tVisObject* id = fn_004d4687( arg1 );
	tObjBase* group = g_p00c690d0 ? g_p00c690d0->fn_00674750( (int)id ) : 0;
	if ( group )
	{
		tVisObject* childId = fn_004d4687( arg2 );
		tRadioGroup* radio = dynamic_cast< tRadioGroup* >( ( (fn_00685ac0_owner*)group )->fn_00685ac0( (long)childId ) );
		if ( radio )
			result = radio->vfunction20();
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004d4996
int tUIStage::fn_004d4996( long arg1, long arg2, long arg3 )
{
	int result = 0;
	tVisObject* id = fn_004d4687( arg1 );
	tObjBase* group = g_p00c690d0 ? g_p00c690d0->fn_00674750( (int)id ) : 0;
	if ( group )
	{
		tVisObject* childId = fn_004d4687( arg2 );
		tSFCRadio* radio = dynamic_cast< tSFCRadio* >( ( (fn_00685ac0_owner*)group )->fn_00685ac0( (long)childId ) );
		if ( radio )
		{
			( (fn_004bf26c_owner*)radio )->fn_004bf26c( arg3 );
			result = 1;
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004d4cd0
void fn_004d4d08_tree::fn_004d4cd0()
{
	fn_004d4d08( iterator( mHead->left ), iterator( mHead ) );
	::operator delete( mHead );
	mHead = 0;
	mSize = 0;
	::operator delete( mNil );
	mNil = 0;
}

// FUNCTION: STARFLEETOP 0x004d4d08
fn_004d4d08_tree::iterator fn_004d4d08_tree::fn_004d4d08( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == mHead->left && last.mPtr == mHead )
	{
		fn_004d4d7c( mHead->parent );
		mHead->parent = mNil;
		mSize = 0;
		mHead->left = mHead;
		mHead->right = mHead;
		first = iterator( mHead->left );
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first.fn_0052e144();
			fn_0060ac82( it );
		}
	}
	return first;
}

// FUNCTION: STARFLEETOP 0x004d4d7c
void fn_004d4d08_tree::fn_004d4d7c( node* n )
{
	for ( node* p = n; p != mNil; n = p )
	{
		fn_004d4d7c( p->right );
		p = p->left;
		operator delete( n );
	}
}
