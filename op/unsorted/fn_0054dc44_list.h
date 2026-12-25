//	fn_0054dc44_list.h
//
//	The list of fn_0054DB6F.cpp, also the member at +0x140 of the hex terrain response.
//
#if !defined( fn_0054dc44_list_h )
#define fn_0054dc44_list_h

#include <list>
#include "unsorted/tNewsStory.h"

// The destructor is out of line in the original (0x0057a5be, in unsorted/fn_0057A000.cpp).
template<> std::list< tNewsStory >::~list();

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
	// HYPOTHESIS: built and destroyed as std::list is: an allocator byte, a head node from
	// 0x0054dc7e and a size. The destructor the linker kept is named after list<tNewsStory>.
	fn_0054dc44_list( const std::allocator< char >& allocator = std::allocator< char >() )
		: field_0( allocator ), head( fn_0054dc7e( 0, 0 ) ), size( 0 ) {}
	// The copy constructor, claimed in unsorted/fn_005BB000.cpp.
	fn_0054dc44_list( const fn_0054dc44_list& other );
	~fn_0054dc44_list() { reinterpret_cast< std::list< tNewsStory >* >( this )->~list(); }

	fn_0054dc44_iterator fn_0054dc44( fn_0054dc44_iterator where, const fn_0054dc44_element& value );
	fn_0054dc44_node* fn_0054dc7e( fn_0054dc44_node* next, fn_0054dc44_node* prev );

	std::allocator< char > field_0;
	fn_0054dc44_node* head;
	int size;
};

#endif
