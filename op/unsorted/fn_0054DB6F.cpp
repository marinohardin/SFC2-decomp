// Unit:      unsorted/fn_0054DB6F.cpp
// Functions: 0x0054db6f to 0x0054dca2, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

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
	fn_0054dc44_iterator fn_0054dc44( fn_0054dc44_iterator where, const fn_0054dc44_element& value );
	fn_0054dc44_node* fn_0054dc7e( fn_0054dc44_node* next, fn_0054dc44_node* prev );

	int field_0;
	fn_0054dc44_node* head;
	int size;
};

void fn_0054dca2( void* where, const fn_0054dc44_element& value );

// FUNCTION: STARFLEETOP 0x0054dc44
fn_0054dc44_iterator fn_0054dc44_list::fn_0054dc44( fn_0054dc44_iterator where, const fn_0054dc44_element& value )
{
	fn_0054dc44_node* node = where.ptr;
	node->prev = fn_0054dc7e( node, node->prev );
	node = node->prev;
	node->prev->next = node;
	fn_0054dca2( &node->value, value );
	++size;
	return fn_0054dc44_iterator( node );
}

// FUNCTION: STARFLEETOP 0x0054dc7e
fn_0054dc44_node* fn_0054dc44_list::fn_0054dc7e( fn_0054dc44_node* next, fn_0054dc44_node* prev )
{
	fn_0054dc44_node* node = (fn_0054dc44_node*)operator new( 0x34 );
	node->next = next != 0 ? next : node;
	node->prev = prev != 0 ? prev : node;
	return node;
}
