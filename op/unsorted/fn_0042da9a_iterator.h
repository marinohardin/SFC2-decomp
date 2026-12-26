//	fn_0042da9a_iterator.h: the tree iterator stepped back by 0x0042dcfb.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0042da9a_iterator_h
#define fn_0042da9a_iterator_h 1

struct fn_0042da9a_node;

struct fn_0042da9a_iterator
{
	fn_0042da9a_iterator() {}
	fn_0042da9a_iterator(fn_0042da9a_node* p) : m_0x00(p) {}
	void fn_0042dcfb();
	fn_0042da9a_node* m_0x00;
};

#endif // fn_0042da9a_iterator_h
