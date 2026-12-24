#include <functional>
#include <map>
#include <memory>
#include "unsorted/tActionBase.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004bf6b9_owner.h"
#include "unsorted/tValueBase.h"

extern tMinMaxFloat g_009250a0;
extern tMinMaxFloat g_00925078;
extern tMinMaxFloat g_00925050;
extern tMinMaxFloat g_00925028;
extern tMinMaxFloat g_00925000;

// HYPOTHESIS: the registry's map as 0x004bf7d9 and 0x004bf81a read it: the library tree with its
// nil node held in the object (the layout of fn_00424ea9_map), keyed by tString.
struct fn_004bf7d9_tree
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
		tString key;
		tValueBase* value;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node* n) : fNode(n) {}
		bool operator==(const iterator& other) const { return fNode == other.fNode; }
		node* fNode;
	};
	iterator end() const { return iterator(fHead); }
	unsigned int size() const { return fSize; }
	// HYPOTHESIS: the iterator comes back through the first argument, which is also returned.
	iterator& fn_004bf7d9(iterator& result, const tString& key) const;
	node* fn_004bf81a(const tString& key) const;

	std::allocator<tValueBase*> fAllocator;
	std::less<tString> fCompare;
	node* fHead;
	node* fNil;
	bool fMulti;
	unsigned int fSize;
};

// HYPOTHESIS: the registry keeps its map of names to value objects at +4.
struct fn_004bf6b9_layout
{
	char m00[4];
	std::map<tString, tValueBase*> m04;
};

// FUNCTION: STARFLEETOP 0x004bf65f
tValueBase* fn_004bf6b9_owner::fn_004bf65f( const char* name )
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
bool fn_004bf6b9_owner::fn_004bf6b9( long arg1, long arg2 )
{
	tValue<tString>* value = (tValue<tString>*)fn_004bf65f( (const char*)arg1 );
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
		self->m04.fn_004bf7d9( it, key );
	}
	if( !( it == self->m04.end() ) )
		result = it.fNode->value;
	return result;
}

// FUNCTION: STARFLEETOP 0x004bf74f
bool fn_004bf6b9_owner::fn_004bf74f( long arg1, float arg2 )
{
	tMinMaxFloat* value = fn_004bf774( arg1 );
	if( value == 0 )
		return false;
	value->vfunction3( arg2 );
	return true;
}

// FUNCTION: STARFLEETOP 0x004bf774
tMinMaxFloat* fn_004bf6b9_owner::fn_004bf774( long name )
{
	fn_004bf6ea_layout* self = (fn_004bf6ea_layout*)this;
	unsigned int count = self->m04.size();
	tMinMaxFloat* result = 0;
	if( count == 0 )
		return 0;
	fn_004bf7d9_tree::iterator it;
	{
		tString key( (const char*)name );
		self->m04.fn_004bf7d9( it, key );
	}
	if( !( it == self->m04.end() ) )
		result = (tMinMaxFloat*)it.fNode->value;
	return result;
}

// FUNCTION: STARFLEETOP 0x004bf7d9
fn_004bf7d9_tree::iterator& fn_004bf7d9_tree::fn_004bf7d9( iterator& result, const tString& key ) const
{
	iterator p = fn_004bf81a( key );
	result = ( p == end() || key.mStrCmp( p.fNode->key ) < 0 ) ? end() : p;
	return result;
}

// FUNCTION: STARFLEETOP 0x004bf81a
fn_004bf7d9_tree::node* fn_004bf7d9_tree::fn_004bf81a( const tString& key ) const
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

// FUNCTION: STARFLEETOP 0x004bf887
void fn_004bf887()
{
	fn_004d35ac( &g_009250a0, "DesireGameSpeed" );
	fn_004d35ac( &g_00925078, "DesireSoundVolume" );
	fn_004d35ac( &g_00925050, "DesireMusicVolume" );
	fn_004d35ac( &g_00925028, "DesireVoiceVolume" );
	fn_004d35ac( &g_00925000, "DesireScrollSpeed" );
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
