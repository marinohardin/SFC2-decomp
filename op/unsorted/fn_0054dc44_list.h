//	unsorted/fn_0054dc44_list.h
//
//	A list whose functions are in unsorted/fn_0054DB6F.cpp;
//	nAsyncMissionProcedures::tMatchCharacter holds one at +0x228.
//
#if !defined( fn_0054dc44_list_h )
#define fn_0054dc44_list_h

#include <list>
#include <memory>

#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"

// HYPOTHESIS: a list laid out like the library's; its element type is not recovered.
struct fn_0054dc44_element;

struct fn_0054dc44_node
{
	fn_0054dc44_node* next;
	fn_0054dc44_node* prev;
	char value[1];
};

struct fn_0054dc44_iterator
{
	fn_0054dc44_iterator( fn_0054dc44_node* p ) : ptr( p ) {}
	fn_0054dc44_node* ptr;
};

class fn_0054dc44_list
{
public:
	// HYPOTHESIS: the library's inline list constructor, and its destructor. The destructor's one
	// copy (0x0057a5be) is claimed as that of the news stories' list, whose nodes are larger.
	fn_0054dc44_list( const std::allocator<int>& al = std::allocator<int>() ) :
		field_0( al ),
		head( fn_0054dc7e( 0, 0 ) ),
		size( 0 )
	{}
	~fn_0054dc44_list() { reinterpret_cast< std::list< tNewsStory >* >( this )->~list(); }

	fn_0054dc44_iterator fn_0054dc44( fn_0054dc44_iterator where, const fn_0054dc44_element& value );
	fn_0054dc44_node* fn_0054dc7e( fn_0054dc44_node* next, fn_0054dc44_node* prev );

	std::allocator<int> field_0;
	fn_0054dc44_node* head;
	int size;
};

#endif
