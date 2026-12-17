#include <vector>
#include <new>

#include "Common/Database/DatabaseID.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"

// HYPOTHESIS: an 8-byte head of unidentified type, then a vector of database IDs
// (~vector<tID> is 0x0053d691); the owning class is not identified.
class fn_005af139_object
{
public:
	~fn_005af139_object();

	int field_00[2];
	std::vector< nDatabase::tID > field_08;
};

// FUNCTION: STARFLEETOP 0x005af139
fn_005af139_object::~fn_005af139_object()
{
}

// HYPOTHESIS: the library's vector::push_back for two element types that are not identified
// (their insert( iterator, size_type, const T& ) is 0x005af5ae and 0x005af7d1).
struct fn_005af201_element
{
	int field_00;
};

struct fn_005af306_element
{
	int field_00;
};

// MATCH-ONLY: a derived class stands for each instance, so that the library's push_back has
// source lines here without a use that only makes it emit.
class fn_005af201_vector : public std::vector< fn_005af201_element >
{
public:
	void push_back( const fn_005af201_element& _X );
};

class fn_005af306_vector : public std::vector< fn_005af306_element >
{
public:
	void push_back( const fn_005af306_element& _X );
};

// FUNCTION: STARFLEETOP 0x005af201
void fn_005af201_vector::push_back( const fn_005af201_element& _X )
{
	insert( end(), 1, _X );
}

// FUNCTION: STARFLEETOP 0x005af306
void fn_005af306_vector::push_back( const fn_005af306_element& _X )
{
	insert( end(), 1, _X );
}

// HYPOTHESIS: the element type whose copy constructor is 0x005aeb4d; not identified.
struct fn_005aeb4d_element
{
	fn_005aeb4d_element( const fn_005aeb4d_element& other );
};

// The game's out-of-line copy of the library's inline _Construct (<xmemory>).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x005afa4e
template<> void _Construct( fn_005aeb4d_element* _P, const fn_005aeb4d_element& _V )
{
	new ((void*)_P) fn_005aeb4d_element(_V);
}
};

// FUNCTION: STARFLEETOP 0x005afa7b
fn_005bb6fc_element &fn_005bb6fc_element::operator=( const fn_005bb6fc_element &other )
{
	field_00 = other.field_00;
	field_04 = other.field_04;
	field_18[0] = other.field_18[0];
	field_18[1] = other.field_18[1];
	return *this;
}

// HYPOTHESIS: a member of unidentified type, assigned through 0x0053e0e7.
class fn_0053e0e7_object
{
public:
	void fn_0053e0e7( const fn_0053e0e7_object &other );
};

// HYPOTHESIS: a word and that member; the class is not identified.
class fn_005afaa6_object
{
public:
	fn_005afaa6_object &operator=( const fn_005afaa6_object &other );

	int field_00;
	fn_0053e0e7_object field_04;
};

// FUNCTION: STARFLEETOP 0x005afaa6
fn_005afaa6_object &fn_005afaa6_object::operator=( const fn_005afaa6_object &other )
{
	field_00 = other.field_00;
	field_04.fn_0053e0e7( other.field_04 );
	return *this;
}
