// Unit:      unsorted/fn_0056867C.cpp
// Functions: 0x0056867c to 0x00568699, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00568670 _$E3
fn_004bd431_Object g_00568670_object;

// HYPOTHESIS: a constructor of an unnamed class, with one more word than the one below.
class fn_0056867c_owner
{
public:
	fn_0056867c_owner( int param_1, int param_2, bool param_3 );

	int m_00;
	int m_04;
	bool m_08;
	int m_0c;
};

// FUNCTION: STARFLEETOP 0x0056867c
fn_0056867c_owner::fn_0056867c_owner( int param_1, int param_2, bool param_3 )
{
	m_00 = 0;
	m_04 = param_2;
	m_08 = param_3;
	m_0c = param_1;
}

// HYPOTHESIS: the class of 0x00568699 is not known; it returns its object, so it reads as a
// constructor. Member types follow the stores it makes.
class fn_00568699_owner
{
public:
	fn_00568699_owner( bool param_1, int param_2, bool param_3 );

	int m_00;
	int m_04;
	bool m_08;
};

// FUNCTION: STARFLEETOP 0x00568699
fn_00568699_owner::fn_00568699_owner( bool param_1, int param_2, bool param_3 )
{
	m_04 = param_2;
	m_08 = param_3;
	m_00 = ( param_1 == false ) + 1;
}
