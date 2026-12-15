// Unit:      unsorted/fn_005A2000.cpp
// Functions: 0x005a211e to 0x005a2162, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <new>

// HYPOTHESIS: the iterator of a library map/set whose node has left, parent and right links, a colour
// at +0x444 and an is-nil flag at +0x445; which tree it belongs to is not known.
struct fn_005a211e_Node
{
	fn_005a211e_Node	*m00_left;
	fn_005a211e_Node	*m04_parent;
	fn_005a211e_Node	*m08_right;
	char	m0c_value[0x438];
	char	m444_color;
	char	m445_isnil;
};

class fn_005a211e_Iterator
{
public:
	void fn_005a211e();

	fn_005a211e_Node	*m00_node;
};

// HYPOTHESIS: the iterator's decrement (_Dec).
// FUNCTION: STARFLEETOP 0x005a211e
void fn_005a211e_Iterator::fn_005a211e()
{
	if( m00_node->m444_color == 0 && m00_node->m04_parent->m04_parent == m00_node )
		m00_node = m00_node->m08_right;
	else if( !m00_node->m00_left->m445_isnil )
	{
		fn_005a211e_Node *p = m00_node->m00_left;
		while( !p->m08_right->m445_isnil )
			p = p->m08_right;
		m00_node = p;
	}
	else
	{
		fn_005a211e_Node *p;
		while( m00_node == ( p = m00_node->m04_parent )->m00_left )
			m00_node = p;
		m00_node = p;
	}
}

// HYPOTHESIS: an element whose copy constructor (0x00427c6b) is out of line; its type is not
// identified.
class fn_005a2162_elem
{
public:
	fn_005a2162_elem( const fn_005a2162_elem &other );
	~fn_005a2162_elem();
};

// HYPOTHESIS: a map value, a word and an element.
struct fn_005a2162_value
{
	int	first;
	fn_005a2162_elem	second;
};

// HYPOTHESIS: the library's construct helper held out of line for this value; the placement
// new and its null test are the library's.
// FUNCTION: STARFLEETOP 0x005a2162
void fn_005a2162( fn_005a2162_value *p, const fn_005a2162_value &v )
{
	new ( (void *)p ) fn_005a2162_value( v );
}
