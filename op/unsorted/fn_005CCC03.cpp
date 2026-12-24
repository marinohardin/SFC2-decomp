// Unit:      unsorted/fn_005CCC03.cpp
// Functions: 0x005ccc03 to 0x005ccf59, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <vector>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005ccdef_owner
{
public:
	int fn_005ccdef(int a1);
	int fn_005cd590(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005ccdef
int fn_005ccdef_owner::fn_005ccdef(int a1)
{
	return fn_005cd590(m_8, 1, a1);
}

// HYPOTHESIS: a std::map from an id to a vector of pointers, and this is its operator[],
// as 0x005719df is for the database's index.
class fn_005ccea0_object;
struct fn_005ccea0_map : public std::map<long, std::vector<fn_005ccea0_object*> > {
	std::vector<fn_005ccea0_object*>& fn_005ccea0(const long& key);
};

// FUNCTION: STARFLEETOP 0x005ccea0
std::vector<fn_005ccea0_object*>& fn_005ccea0_map::fn_005ccea0(const long& key)
{
	iterator it = insert(value_type(key, std::vector<fn_005ccea0_object*>())).first;
	return (*it).second;
}

// HYPOTHESIS: the tree whose range erase is 0x005cd4b1 (unsorted/fn_005CD000.cpp), reduced to
// the members this body uses; 0x005ccf19 frees its head and nil nodes.
class fn_005cd4b1_tree
{
public:
	class iterator
	{
	public:
		iterator(void* n) : m_node(n) {}
		void* m_node;
	};

	iterator fn_005cd4b1(iterator first, iterator last);
	void fn_005ccf19();
	iterator begin() { return iterator(*(void**)m_head); }
	iterator end() { return iterator(m_head); }

	char m_00[4];
	void* m_head;
	void* m_nil;
	char m_0c[4];
	long m_size;
};

// FUNCTION: STARFLEETOP 0x005ccf19
void fn_005cd4b1_tree::fn_005ccf19()
{
	fn_005cd4b1(begin(), end());
	operator delete(m_head);
	m_head = 0, m_size = 0;
	operator delete(m_nil);
	m_nil = 0;
}
