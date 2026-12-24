// Unit:      unsorted/fn_00713000.cpp
// Functions: 0x00713370 to 0x007134c0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string>
#include <utility>

// HYPOTHESIS: only the name of the class, from the pair's symbol.
class tStats
{
public:
    class tSharedMemoryInfo;
};

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_00713370_Node
{
    fn_00713370_Node* left;
    fn_00713370_Node* parent;
    fn_00713370_Node* right;
    std::pair<const std::string, tStats::tSharedMemoryInfo*> value;
};

class fn_00713370_Tree
{
public:
    int field_0;
    int field_4;
    fn_00713370_Node* field_8;
    void fn_00713370(fn_00713370_Node* node);
};

// FUNCTION: STARFLEETOP 0x00713370
void fn_00713370_Tree::fn_00713370(fn_00713370_Node* node)
{
    for (fn_00713370_Node* y = node; y != field_8; node = y) {
        fn_00713370(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}

// HYPOTHESIS: a class with a virtual destructor, itself folded with the pair's above; only its
// deleting destructor is known.
class fn_00713400_class
{
public:
	void* fn_00713400(unsigned char flags);
};

// FUNCTION: STARFLEETOP 0x00713400
void* fn_00713400_class::fn_00713400(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	((std::pair<const std::string, tStats::tSharedMemoryInfo*>*)this)->~pair();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c7fd70;
extern int g_00c7fd74;

class fn_00713460_owner
{
public:
	void fn_00713460();
};

// FUNCTION: STARFLEETOP 0x00713460
void fn_00713460_owner::fn_00713460()
{
	g_00c7fd70 = 0;
	g_00c7fd74 = 0;
}
