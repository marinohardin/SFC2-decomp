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































// HYPOTHESIS: a tree in the layout of the library's (head at +4, its own nil node at +8, size at
// +0x10); the class is not known.
struct fn_004cb90a_tree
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
		void fn_004253c2();
		iterator operator++( int ) { iterator tmp = *this; fn_004253c2(); return tmp; }
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		node* mPtr;
	};
	iterator fn_004cb90a( iterator first, iterator last );
	iterator fn_004cb68b( iterator it );
	iterator fn_004bf7d9( const tString& key );
	void fn_00556fd0( node* x );
	void fn_00558526( node* x );
	void fn_004cb9f2( node* n );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};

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
	return tree->fn_004bf7d9( key );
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
