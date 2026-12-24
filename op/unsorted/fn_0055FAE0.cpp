// Unit:      unsorted/fn_0055FAE0.cpp
// Functions of the 0x0055f000 and 0x0055fxxx pages with no unit or class evidence.
#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include "unsorted/nStoredProcedureArguments__tVerifyClientRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0055fe12_value.h"
#include <map>

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055f9e2
// FUNCTION: STARFLEETOP 0x0055fb9a
tVerifyClientRequest::~tVerifyClientRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055fc09
void tVerifyClientRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << m18 << m43c << m44c << m544;
}

// FUNCTION: STARFLEETOP 0x0055fc53
void tVerifyClientRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> m18 >> m43c >> m44c >> m544;
}

}

// HYPOTHESIS: one object owns the three accessors (adjacent bodies). Its class is not known: no
// symbol, RTTI or caller names it. The member sizes are only the gaps between the offsets.
class fn_0055fc9d_Object
{
public:
	void* fn_0055fc9d();
	void* fn_0055fca4();
	void* fn_0055fcab();

private:
	char m000[0x43c];
	char m43c[0x10];
	char m44c[0xf8];
	char m544[1];
};

// FUNCTION: STARFLEETOP 0x0055fc9d
void* fn_0055fc9d_Object::fn_0055fc9d()
{
	return m43c;
}

// FUNCTION: STARFLEETOP 0x0055fca4
void* fn_0055fc9d_Object::fn_0055fca4()
{
	return m44c;
}

// FUNCTION: STARFLEETOP 0x0055fcab
void* fn_0055fc9d_Object::fn_0055fcab()
{
	return m544;
}

// HYPOTHESIS: the tree and the value's members of the subtree copy below are not known, only the
// node's size and the offsets of the value, the colour and the nil flag.
struct fn_0055fd64_Node
{
	fn_0055fd64_Node* m00_left;
	fn_0055fd64_Node* m04_parent;
	fn_0055fd64_Node* m08_right;
	char m0c_value[0x14];
	char m20_color;
	char m21_isnil;
};

class fn_0055fd64_Tree
{
public:
	fn_0055fd64_Node* fn_0055fd64(fn_0055fd64_Node* x, fn_0055fd64_Node* parent);

	char m00_pad[0x8];
	fn_0055fd64_Node* m08_head;
};

void fn_0055fde5( fn_0055fe12_value* _P, const fn_0055fe12_value& _V );

#include "unsorted/fn_0053aab4_copy.h"
// HYPOTHESIS: the library's copy of another tree for std::map<int, int>.
// MATCH-ONLY: written as a specialization; the nil node, the nil flag (+0x21) and the size are
// where the original's library kept them.
// FUNCTION: STARFLEETOP 0x0055fcb2
template<> void std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >::_Copy( const _Myt& _X )
{
#define FN_COPY( x, p ) ((fn_0055fd64_Tree*)this)->fn_0055fd64((fn_0055fd64_Node*)(x), (fn_0055fd64_Node*)(p))
	FN_0053AAB4_COPY_BODY( 0x21, _X, FN_COPY )
#undef FN_COPY
}

// MATCH-ONLY: never called; makes VC6 emit the copy above, which it would otherwise hold inline.
struct fn_0055fcb2_use : std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >
{
	void fn_use( const fn_0055fcb2_use& other ) { _Copy( other ); }
};
#pragma inline_depth( 0 )
void fn_0055fcb2_emit( fn_0055fcb2_use* a, const fn_0055fcb2_use* b )
{
	a->fn_use( *b );
}
#pragma inline_depth()

// HYPOTHESIS: the library's tree _Copy of a subtree for that value.
// FUNCTION: STARFLEETOP 0x0055fd64
fn_0055fd64_Node* fn_0055fd64_Tree::fn_0055fd64(fn_0055fd64_Node* x, fn_0055fd64_Node* parent)
{
	fn_0055fd64_Node* root = m08_head;
	if (!x->m21_isnil)
	{
		char color = x->m20_color;
		fn_0055fd64_Node* y = (fn_0055fd64_Node*)operator new(sizeof(fn_0055fd64_Node));
		y->m04_parent = parent;
		y->m21_isnil = 0;
		y->m20_color = color;
		fn_0055fde5((fn_0055fe12_value*)&y->m0c_value, *(const fn_0055fe12_value*)&x->m0c_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_0055fd64(x->m00_left, y);
		y->m08_right = fn_0055fd64(x->m08_right, y);
	}
	return root;
}

// HYPOTHESIS: an out-of-line copy of the library's _Construct for the queued value.
// FUNCTION: STARFLEETOP 0x0055fde5
void fn_0055fde5( fn_0055fe12_value* _P, const fn_0055fe12_value& _V )
{
	new ((void*)_P) fn_0055fe12_value( _V );
}

// FUNCTION: STARFLEETOP 0x0055fe12
fn_0055fe12_value::fn_0055fe12_value( const fn_0055fe12_value& other )
	: field_00( other.field_00 )
	, field_10( other.field_10 )
{
}
