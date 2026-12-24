// Unit:      unsorted/fn_005CE000.cpp
// Functions: 0x005ce04e to 0x005ce102, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the class of the object 0x005ccd56 destroys is not known; 0x005ce04e is its
// deleting destructor, written out.
class fn_005ccd56_class
{
public:
	~fn_005ccd56_class();
	fn_005ccd56_class* fn_005ce04e( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x005ce04e
fn_005ccd56_class* fn_005ccd56_class::fn_005ce04e( unsigned char flags )
{
	this->fn_005ccd56_class::~fn_005ccd56_class();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: a reduced declaration of the tree of unsorted/fn_005CD000.cpp, whose range erase
// is 0x005cd4b1.
struct fn_005cd4b1_node
{
	fn_005cd4b1_node* left;
};

class fn_005cd4b1_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005cd4b1_node* n) : m_node(n) {}
		fn_005cd4b1_node* m_node;
	};

	iterator fn_005cd4b1(iterator first, iterator last);
};

// HYPOTHESIS: the assignment of the map over that tree: the comparison byte is at +1, the head
// node at +4, and 0x005ce0a0 copies the other tree's nodes.
struct fn_005ce06a_map
{
	fn_005ce06a_map& fn_005ce06a( const fn_005ce06a_map& other );
	void fn_005ce0a0( const fn_005ce06a_map& other );

	char m_00;
	char m_comp;
	fn_005cd4b1_node* m_head;
};

// FUNCTION: STARFLEETOP 0x005ce06a
fn_005ce06a_map& fn_005ce06a_map::fn_005ce06a( const fn_005ce06a_map& other )
{
	if( this != &other )
	{
		((fn_005cd4b1_tree*)this)->fn_005cd4b1( fn_005cd4b1_tree::iterator( m_head->left ), fn_005cd4b1_tree::iterator( m_head ) );
		m_comp = other.m_comp;
		fn_005ce0a0( other );
	}
	return *this;
}
