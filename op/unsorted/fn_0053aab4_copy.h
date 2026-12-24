//	fn_0053aab4_copy.h: the copy of another tree's nodes, as fn_0053a73a_map's 0x0053aab4.

#ifndef fn_0053aab4_copy_h
#define fn_0053aab4_copy_h 1

// HYPOTHESIS: a view of a tree laid out like fn_0053a73a_map's; only the node's links and the
// offset of its nil flag (the template argument) are known.
template<int N>
struct fn_0053aab4_view
{
	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		char	value[N - 0xc];
		char	isnil;
	};

	static node* _Min( node* p ) { while( !p->left->isnil ) p = p->left; return p; }
	static node* _Max( node* p ) { while( !p->right->isnil ) p = p->right; return p; }
	node*& _Root() const { return m_head->parent; }
	node*& _Lmost() const { return m_head->left; }
	node*& _Rmost() const { return m_head->right; }

	char	m_00[4];
	node*	m_head;
	node*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

// MATCH-ONLY: the body as a macro, because each copy calls its own subtree copy; COPY is that
// call's name with the casts it needs.
#define FN_0053AAB4_COPY_BODY( N, OTHER, COPY ) \
	typedef fn_0053aab4_view<N> view; \
	view* t = (view*)this; \
	const view& o = *(const view*)&OTHER; \
	t->_Root() = (view::node*) COPY( o._Root(), t->m_head ); \
	t->m_size = o.m_size; \
	if( t->_Root() != t->m_nil ) \
	{ \
		t->_Lmost() = view::_Min( t->_Root() ); \
		t->_Rmost() = view::_Max( t->_Root() ); \
	} \
	else \
	{ \
		t->_Lmost() = t->m_head, t->_Rmost() = t->m_head; \
	}

#endif
