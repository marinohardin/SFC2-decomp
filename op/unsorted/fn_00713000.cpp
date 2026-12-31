// Unit:      unsorted/fn_00713000.cpp
// Functions: 0x00713370 to 0x007134c0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string>
#include <utility>
#include "unsorted/tStats.h"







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
    void dc_EraseSubtree(fn_00713370_Node* node);
};

// FUNCTION: STARFLEETOP 0x00713370
void fn_00713370_Tree::dc_EraseSubtree(fn_00713370_Node* node)
{
    for (fn_00713370_Node* y = node; y != field_8; node = y) {
        dc_EraseSubtree(y->right);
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

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00713440
void fn_00713440()
{
	atexit( fn_004bd431 );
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

#include "Common/AutoPtr.h"
#include "unsorted/tSwitchThreadState.h"

class fn_007134c0_Object;

// HYPOTHESIS: a static auto_ptr at 0x00c7fd70 holds the one tSwitchThreadState, as
// tWinClockGlobal's does; 0x00713460 clears its two members.
extern std::auto_ptr<tSwitchThreadState> g_p00c7fd70;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00713480 is not defined in a unit yet.
void fn_00713480();

// FUNCTION: STARFLEETOP 0x00713470
void fn_00713470()
{
	atexit(fn_00713480);
}

// FUNCTION: STARFLEETOP 0x007134c0
fn_007134c0_Object* dc_GetSwitchThreadState()
{
	if( g_p00c7fd70.get() == 0 )
		g_p00c7fd70 = std::auto_ptr<tSwitchThreadState>( new tSwitchThreadState );
	// MATCH-ONLY: the caller's view of the object is declared as fn_007134c0_Object.
	return (fn_007134c0_Object*)g_p00c7fd70.get();
}
