// Unit:      unsorted/fn_004CB000.cpp
// Functions: 0x004cb0ab to 0x004cbba3, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00425066_tree.h"
#include "unsorted/fn_004bf6b9_owner.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/tApplication.h"	// g_p008cc580
#include "unsorted/tConnector.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/fn_004bf53c_owner.h"
#include "unsorted/fn_004d35bf_object.h"

// HYPOTHESIS: a tree in the layout of the library's (head at +4, its own nil node at +8, size at
// +0x10); the class is not known.
struct fn_004cb97e_tree
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
	};
	struct iterator
	{
		iterator() {}
		iterator( node* p ) : mPtr( p ) {}
		void fn_0052e144();
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		node* mPtr;
	};
	void fn_004cb653();
	iterator fn_004cb97e( iterator first, iterator last );
	iterator fn_0060ac82( iterator it );
	void fn_004cbb73( node* n );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};

#include "unsorted/fn_004cb62a_map.h"































#include "unsorted/fn_004bf7d9_tree.h"
#include "unsorted/fn_004cb90a_tree.h"































// HYPOTHESIS: a byte that gates the calls; its meaning is not known.
extern unsigned char g_0092553c;

// HYPOTHESIS: a node of the map at +0x2c: the control id and its visual object.
struct fn_004cb0ab_node
{
	char pad_00[0x10];
	tObjBase* object;
};

// HYPOTHESIS: takes every object below a group out of the map.
// FUNCTION: STARFLEETOP 0x004cb0ab
void fn_004bf6b9_owner::fn_004cb0ab( fn_004d3ef7_object* arg1 )
{
	if( g_0092553c >= 1 )
	{
		if( arg1 )
		{
			for( tObjBase* child = ( (tObjBase*) arg1 )->field_24; child; child = child->field_04 )
			{
				tVisGroup* group = dynamic_cast< tVisGroup* >( child );
				if( group )
					fn_004cb0ab( (fn_004d3ef7_object*) group );
				else
				{
					for( fn_0052e144_Iterator it( (fn_0052e144_Node*) ( (fn_004cb97e_tree*) field_2c )->mHead->left ); it.ptr != (fn_0052e144_Node*) ( (fn_004cb97e_tree*) field_2c )->mHead; it.fn_0052e144() )
					{
						if( ( (fn_004cb0ab_node*) it.ptr )->object == child )
						{
							( (fn_00424ea9_map*) field_2c )->fn_0060ac82( *(fn_00424ea9_map::iterator*) &it );
							break;
						}
					}
				}
			}
		}
	}
}

// HYPOTHESIS: empties the map.
// FUNCTION: STARFLEETOP 0x004cb12a
void fn_004bf6b9_owner::fn_004cb12a()
{
	if( g_0092553c >= 1 )
	{
		fn_004cb97e_tree* tree = (fn_004cb97e_tree*) field_2c;
		tree->fn_004cb97e( fn_004cb97e_tree::iterator( tree->mHead->left ), fn_004cb97e_tree::iterator( tree->mHead ) );
	}
}

// The control factories, one for each class the interface files name.
// HYPOTHESIS: 0x004c49e5, 0x004c07a3, 0x004c4886 and 0x004c9c86 are declared from the names they
// are registered under; the class of the first one is not known.
class tGauge *fn_004c3dc9();
class tVertGauge *fn_004c3dfe();
class tCaptureGauge *fn_004ca3a5();
class tVariableBtn *fn_004d4fcb();
class tWeaponButton *fn_004d5913();
class tA3WeaponButton *fn_004d5ffe();
class tRepairBtn *fn_004d6978();
class fn_004c987b_object *fn_004c987b();
class tA3WpPnlBtn *fn_004c9a43();
class fn_004d68ec_object *fn_004d68ec();
class tHitNRunBtn *fn_004d6a4f();
class tFlashShuttle *fn_004d6bb7();
class tTransporterButton *fn_004d6da8();
class tVisObject *fn_004c49e5();
class tVarButtonGroup *fn_004beaba();
class tTallyButton *fn_004ca305();
class tFlashButton *fn_004c9ec0();
class tFlashPToggle *fn_004c91d9();
class tFlashWeaponButton *fn_004c9d02();
class tFlashVarButton *fn_004ca03e();
class tTallyGroup *fn_004bf2c3();
class fn_004bf3d3_owner *fn_004bf3d3();
class tFleetEntry *fn_004c249a();
class tSFCRadio *fn_004bef4d();
class tMultiSelGroup *fn_004bedc4();
class fn_004c9b6b_object *fn_004c9b6b();
class fn_004c8ea3_object *fn_004c8ea3();
class tDragBar *fn_004c07a3();
class tShipSpeedBar *fn_004c0bae();
class tAmbientLightBar *fn_004c0a12();
class tPushToggle *fn_004c8f19();
class tDisableToggle *fn_004c9306();
class fn_004c9677_object *fn_004c9677();
class tMultiStateSel *fn_004c96f7();
class tGameSpeedBar *fn_004c0c2a();
class tTurnRateBar *fn_004c0dbc();
class tChargeRateBar *fn_004c0f6e();
class tSoundVolBar *fn_004c1120();
class tMusicVolBar *fn_004c122c();
class tVoiceVolBar *fn_004c1338();
class tScrollSpeedBar *fn_004c1444();
class tSpeedGauge *fn_004c444a();
class tPowerGauge *fn_004c4727();
class tSystemGauge *fn_004c4886();
class t2DMapControl *fn_004ce58e();
class tMetaMapControl *fn_005e2f60();
class tMouseOverBtn *fn_004c9c86();
class fn_004ca630_class *fn_004ca5fb();
class tDropList *fn_004c16ba();
class tVisObject *fn_004ca902();
class tSFCFireButton *fn_004caa57();
class tHKEntry *fn_004cce31();
class tHKButton *fn_004ccdc0();
class tSFCPushBtn *fn_004ccb2d();
class tSFCStatic *fn_004ccb62();

// HYPOTHESIS: files a control factory under the name the interface files use; the return types.
typedef tVisObject *(*fn_00683b30_factory)();
void fn_00683b30( const char *name, fn_00683b30_factory factory );

// HYPOTHESIS: registers the game's own controls.
// FUNCTION: STARFLEETOP 0x004cb14a
void fn_004cb14a()
{
	fn_00683b30( "Gauge", (fn_00683b30_factory) fn_004c3dc9 );
	fn_00683b30( "VGauge", (fn_00683b30_factory) fn_004c3dfe );
	fn_00683b30( "CaptureGauge", (fn_00683b30_factory) fn_004ca3a5 );
	fn_00683b30( "VarButton", (fn_00683b30_factory) fn_004d4fcb );
	fn_00683b30( "WeapButton", (fn_00683b30_factory) fn_004d5913 );
	fn_00683b30( "A3WeapStatus", (fn_00683b30_factory) fn_004d5ffe );
	fn_00683b30( "RepairButton", (fn_00683b30_factory) fn_004d6978 );
	fn_00683b30( "ArcButton", (fn_00683b30_factory) fn_004c987b );
	fn_00683b30( "A3WpPnlBtn", (fn_00683b30_factory) fn_004c9a43 );
	fn_00683b30( "ShieldButton", (fn_00683b30_factory) fn_004d68ec );
	fn_00683b30( "HitNRunButton", (fn_00683b30_factory) fn_004d6a4f );
	fn_00683b30( "ShuttleButton", (fn_00683b30_factory) fn_004d6bb7 );
	fn_00683b30( "TransButton", (fn_00683b30_factory) fn_004d6da8 );
	fn_00683b30( "TransGauge", (fn_00683b30_factory) fn_004c49e5 );
	fn_00683b30( "VBtnGrp", (fn_00683b30_factory) fn_004beaba );
	fn_00683b30( "TallyBtn", (fn_00683b30_factory) fn_004ca305 );
	fn_00683b30( "FlashBtn", (fn_00683b30_factory) fn_004c9ec0 );
	fn_00683b30( "FlashPToggle", (fn_00683b30_factory) fn_004c91d9 );
	fn_00683b30( "FlashWeaponBtn", (fn_00683b30_factory) fn_004c9d02 );
	fn_00683b30( "FlashVarBtn", (fn_00683b30_factory) fn_004ca03e );
	fn_00683b30( "TallyGroup", (fn_00683b30_factory) fn_004bf2c3 );
	fn_00683b30( "MarineGrp", (fn_00683b30_factory) fn_004bf3d3 );
	fn_00683b30( "FleetEntry", (fn_00683b30_factory) fn_004c249a );
	fn_00683b30( "SFCRadio", (fn_00683b30_factory) fn_004bef4d );
	fn_00683b30( "MultiSelGrp", (fn_00683b30_factory) fn_004bedc4 );
	fn_00683b30( "NonSelectBtn", (fn_00683b30_factory) fn_004c9b6b );
	fn_00683b30( "QuickChargeBtn", (fn_00683b30_factory) fn_004c8ea3 );
	fn_00683b30( "DragBar", (fn_00683b30_factory) fn_004c07a3 );
	fn_00683b30( "ShipSpeedBar", (fn_00683b30_factory) fn_004c0bae );
	fn_00683b30( "AmbientLightBar", (fn_00683b30_factory) fn_004c0a12 );
	fn_00683b30( "PushToggle", (fn_00683b30_factory) fn_004c8f19 );
	fn_00683b30( "DisToggle", (fn_00683b30_factory) fn_004c9306 );
	fn_00683b30( "MultiStateText", (fn_00683b30_factory) fn_004c9677 );
	fn_00683b30( "MultiStateSel", (fn_00683b30_factory) fn_004c96f7 );
	fn_00683b30( "GameSpeedBar", (fn_00683b30_factory) fn_004c0c2a );
	fn_00683b30( "TurnRateBar", (fn_00683b30_factory) fn_004c0dbc );
	fn_00683b30( "ChargeRateBar", (fn_00683b30_factory) fn_004c0f6e );
	fn_00683b30( "SoundVolBar", (fn_00683b30_factory) fn_004c1120 );
	fn_00683b30( "MusicVolBar", (fn_00683b30_factory) fn_004c122c );
	fn_00683b30( "VoiceVolBar", (fn_00683b30_factory) fn_004c1338 );
	fn_00683b30( "ScrollSpeedBar", (fn_00683b30_factory) fn_004c1444 );
	fn_00683b30( "SpeedGauge", (fn_00683b30_factory) fn_004c444a );
	fn_00683b30( "PowerGauge", (fn_00683b30_factory) fn_004c4727 );
	fn_00683b30( "SystemGauge", (fn_00683b30_factory) fn_004c4886 );
	fn_00683b30( "A3_2DMapCntl", (fn_00683b30_factory) fn_004ce58e );
	fn_00683b30( "MetaMapCntl", (fn_00683b30_factory) fn_005e2f60 );
	fn_00683b30( "MouseOverBtn", (fn_00683b30_factory) fn_004c9c86 );
	fn_00683b30( "CloakBtn", (fn_00683b30_factory) fn_004ca5fb );
	fn_00683b30( "DropList", (fn_00683b30_factory) fn_004c16ba );
	fn_00683b30( "QTRect", (fn_00683b30_factory) fn_004ca902 );
	fn_00683b30( "FireButton", (fn_00683b30_factory) fn_004caa57 );
	fn_00683b30( "HKEntry", (fn_00683b30_factory) fn_004cce31 );
	fn_00683b30( "HKButton", (fn_00683b30_factory) fn_004ccdc0 );
	fn_00683b30( "SFCPushBtn", (fn_00683b30_factory) fn_004ccb2d );
	fn_00683b30( "SFCStatic", (fn_00683b30_factory) fn_004ccb62 );
	fn_00683b30( "SFCText", (fn_00683b30_factory) fn_004ccb62 );
}

// HYPOTHESIS: files a value object under a name, reading the setting "UIDebug" first.
// FUNCTION: STARFLEETOP 0x004cb4a7
void fn_004bf6b9_owner::fn_004cb4a7( long arg1, long arg2 )
{
	if( g_0092553c >= 1 )
	{
		if( !field_40 )
		{
			field_41 = g_p008cc580->vfunction5( "Debug", "UIDebug", 0 );
			field_40 = 1;
		}
		if( arg2 && arg1 )
			( (tConnector*) this )->fn_00482c00( (tValueBase*) arg1, (const char*) arg2 );
	}
}

// MATCH-ONLY: for 0x004cb4f8, which clears its result between building the key and the find;
// written in the body, VC6 clears it before the key is built.
inline fn_004cb90a_tree::iterator fn_004cb4f8_find( fn_004cb90a_tree* tree, const tString& key, fn_004d35bf_object*& result )
{
	result = 0;
	fn_004cb90a_tree::iterator it;
	( (fn_004bf7d9_tree*) tree )->fn_004bf7d9( (fn_004bf7d9_tree::iterator&) it, key );
	return it;
}

// HYPOTHESIS: takes the object filed under a name out of the map at +4 and returns it.
// FUNCTION: STARFLEETOP 0x004cb4f8
fn_004d35bf_object* fn_004bf6b9_owner::fn_004cb4f8( long arg1 )
{
	if( g_0092553c < 1 )
		return 0;
	fn_004d35bf_object* result;
	fn_004cb90a_tree::iterator it = fn_004cb4f8_find( (fn_004cb90a_tree*) ( field_00 + 4 ), (const char*) arg1, result );
	if( it.mPtr != ( (fn_004cb90a_tree*) ( field_00 + 4 ) )->mHead )
	{
		result = *(fn_004d35bf_object**) ( (char*) it.mPtr + 0x34 );
		( (fn_004cb90a_tree*) ( field_00 + 4 ) )->fn_004cb68b( it );
	}
	return result;
}

// HYPOTHESIS: files an action under a name, reading the setting "UIDebug" first.
// FUNCTION: STARFLEETOP 0x004cb56f
void fn_004bf6b9_owner::fn_004cb56f( long arg1, long arg2, long arg3 )
{
	if( g_0092553c >= 1 )
	{
		if( !field_40 )
		{
			field_41 = g_p008cc580->vfunction5( "Debug", "UIDebug", 0 );
			field_40 = 1;
		}
		if( arg2 )
			( (fn_004bf53c_owner*) this )->fn_004bf53c( arg1, (const char*) arg2, arg3 );
	}
}

// HYPOTHESIS: deletes the object filed under a name, taking it out of the vector at +0x18 too.
// FUNCTION: STARFLEETOP 0x004cb5bd
void fn_004bf6b9_owner::fn_004cb5bd( long arg1 )
{
	if( g_0092553c >= 1 )
	{
		fn_004d35bf_object* obj = fn_004cb4f8( arg1 );
		if( obj )
		{
			for( void** p = ( (std::vector< void* >*) ( field_00 + 0x18 ) )->begin(); p != ( (std::vector< void* >*) ( field_00 + 0x18 ) )->end(); p++ )
			{
				if( *p == obj )
				{
					( (std::vector< void* >*) ( field_00 + 0x18 ) )->erase( p );
					break;
				}
			}
			delete obj;
		}
	}
}

// HYPOTHESIS: the value filed under this id in the map at +0x2c, 0 while the gate is shut.
// FUNCTION: STARFLEETOP 0x004cb602
long fn_004bf6b9_owner::fn_004cb602( long arg1 )
{
	if( g_0092553c < 1 )
		return 0;
	return ( (fn_004cb62a_map*) field_2c )->fn_004cb62a( arg1 );
}

// FUNCTION: STARFLEETOP 0x004cb62a
long& fn_004cb62a_map::fn_004cb62a( const unsigned long& key )
{
	fn_004cb62a_pair value;
	value.first = key;
	value.second = 0;
	fn_004cb62a_result r = fn_004cba2a( value );
	return r.first.mPtr->value.second;
}

// FUNCTION: STARFLEETOP 0x004cb653
void fn_004cb97e_tree::fn_004cb653()
{
	fn_004cb97e( iterator( mHead->left ), iterator( mHead ) );
	::operator delete( mHead );
	mHead = 0;
	mSize = 0;
	::operator delete( mNil );
	mNil = 0;
}

#include "unsorted/fn_0055dd78_erase.h"

// HYPOTHESIS: that tree's single-element erase, as 0x0055dd78.
// FUNCTION: STARFLEETOP 0x004cb68b
fn_004cb90a_tree::iterator fn_004cb90a_tree::fn_004cb68b( iterator it )
{
	FN_0055DD78_ERASE_BODY( node, it, mPtr, mHead, mNil, mSize, 0x38,
		( (fn_00425066_value*)( (char*)y + 0xc ) )->~fn_00425066_value() )
}

// FUNCTION: STARFLEETOP 0x004cb90a
fn_004cb90a_tree::iterator fn_004cb90a_tree::fn_004cb90a( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == mHead->left && last.mPtr == mHead )
	{
		fn_004cb9f2( mHead->parent );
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
			first.fn_004253c2();
			fn_004cb68b( it );
		}
	}
	return first;
}

// FUNCTION: STARFLEETOP 0x004cb97e
fn_004cb97e_tree::iterator fn_004cb97e_tree::fn_004cb97e( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == mHead->left && last.mPtr == mHead )
	{
		fn_004cbb73( mHead->parent );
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

// HYPOTHESIS: as 0x004d3951; the value at +0xc is destroyed by 0x004bd853, as fn_00425066_value is.
// FUNCTION: STARFLEETOP 0x004cb9f2
void fn_004cb90a_tree::fn_004cb9f2( node* n )
{
	node* next = n;
	if ( n != mNil )
	{
		do
		{
			fn_004cb9f2( next->right );
			next = next->left;
			( (fn_00425066_value*) ( n + 1 ) )->~fn_00425066_value();
			::operator delete( n );
			n = next;
		} while ( next != mNil );
	}
}

#include "unsorted/fn_004793d2_owner.h"

// HYPOTHESIS: the library's unique-key tree insert, as 0x0052dcde. The key is compared as less_ss
// compares strings, each side made into a tString from its low 16 bits.
// FUNCTION: STARFLEETOP 0x004cba2a
fn_004cb62a_result fn_004cb62a_map::fn_004cba2a( const fn_004cb62a_pair& value )
{
	fn_004cb62a_node* x = mHead->parent;
	fn_004cb62a_node* y = mHead;
	bool less = true;
	while( x != mNil )
	{
		y = x;
		less = less_ss()( (iBasicStringElement) value.first, (iBasicStringElement) x->value.first );
		x = less ? x->left : x->right;
	}
	if( mMulti )
		return fn_004cb62a_result( fn_004cbba3( x, y, value ), true );
	fn_004cb62a_iterator p = fn_004cb62a_iterator( y );
	if( !less )
		;
	else if( p.mPtr == mHead->left )
		return fn_004cb62a_result( fn_004cbba3( x, y, value ), true );
	else
		( (fn_004793d2_owner*) &p )->fn_004793d2();
	if( less_ss()( (iBasicStringElement) p.mPtr->value.first, (iBasicStringElement) value.first ) )
		return fn_004cb62a_result( fn_004cbba3( x, y, value ), true );
	return fn_004cb62a_result( p, false );
}

// FUNCTION: STARFLEETOP 0x004cbb73
void fn_004cb97e_tree::fn_004cbb73( node* n )
{
	for ( node* y = n; n != mNil; n = y )
	{
		fn_004cbb73( y->right );
		y = y->left;
		::operator delete( n );
	}
}

void fn_005bd317( void* dest, const void* src );

// HYPOTHESIS: that tree's insert step (link and rebalance), as 0x0052e000.
// FUNCTION: STARFLEETOP 0x004cbba3
fn_004cb62a_iterator fn_004cb62a_map::fn_004cbba3( fn_004cb62a_node* x, fn_004cb62a_node* y, const fn_004cb62a_pair& v )
{
	fn_004cb62a_node* z = (fn_004cb62a_node*)::operator new( sizeof( fn_004cb62a_node ) );
	z->parent = y;
	z->color = 0;
	z->isnil = 0;
	z->left = mNil;
	z->right = mNil;
	fn_005bd317( &z->value, &v );
	++mSize;
	if( y == mHead || x != mNil || less_ss()( (iBasicStringElement) v.first, (iBasicStringElement) y->value.first ) )
	{
		y->left = z;
		if( y == mHead )
		{
			mHead->parent = z;
			mHead->right = z;
		}
		else if( y == mHead->left )
			mHead->left = z;
	}
	else
	{
		y->right = z;
		if( y == mHead->right )
			mHead->right = z;
	}
	for( x = z; x != mHead->parent && x->parent->color == 0; )
		if( x->parent == x->parent->parent->left )
		{
			y = x->parent->parent->right;
			if( y->color == 0 )
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if( x == x->parent->right )
				{
					x = x->parent;
					fn_00556fd0( x );
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00558526( x->parent->parent );
			}
		}
		else
		{
			y = x->parent->parent->left;
			if( y->color == 0 )
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if( x == x->parent->left )
				{
					x = x->parent;
					fn_00558526( x );
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00556fd0( x->parent->parent );
			}
		}
	mHead->parent->color = 1;
	return fn_004cb62a_iterator( z );
}
