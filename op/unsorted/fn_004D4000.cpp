// Unit:      unsorted/fn_004D4000.cpp
// Functions: 0x004d406d to 0x004d4d7c, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tUIStage.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/tFleetEntry.h"	// tRadioGroup

extern c_00c690d0_Object *g_p00c690d0;
long fn_004d406d( const char* name );

// HYPOTHESIS: the object 0x00674750 returns for a group; 0x00685ac0 finds one of its children.
class fn_00685ac0_owner
{
public:
	tVisObject* fn_00685ac0( long id );
};

// fn_004d4d08_tree is in unsorted/fn_004d4d08_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_004d4d08_tree.h"




























// FUNCTION: STARFLEETOP 0x004d459c
void tUIStage::fn_004d459c( long arg1 )
{
	fn_004d45b4( fn_004d4687( arg1 ) );
}

// FUNCTION: STARFLEETOP 0x004d45e6
void tUIStage::fn_004d45e6( long arg1 )
{
	fn_004d45fe( fn_004d4687( arg1 ) );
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
