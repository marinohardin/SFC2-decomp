// Unit:      unsorted/fn_00529C78.cpp
// Functions: 0x00529c78 to 0x00529f6c, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_00529e0f.h"
#include "unsorted/fn_00529e49_owner.h"
#include "unsorted/fn_00529d55_elem.h"
#include "unsorted/fn_0052a11f_object.h"
#include "unsorted/fn_0052a550_owner.h"

// FUNCTION: STARFLEETOP 0x00529c78
fn_00529e49_owner::fn_00529e49_owner() :
	m_44( 0 ),
	m_48( 0 ),
	m_4c( 0, 1, 0x3f ),
	m_d4( 0 ),
	m_128( 0 ),
	m_12c( 0 )
{
	for( int i = 0; i < 20; i++ )
		m_d8[i] = 0;
	m_88 = 0;
}

// FUNCTION: STARFLEETOP 0x00529d55
fn_00529d55_elem::fn_00529d55_elem( const fn_00529d55_elem& other )
{
	( (fn_00529e49_owner *) this )->fn_00529f6c( (void *) &other );
}

// MATCH-ONLY: inline, since the record's destructor (0x00529e92) expands it.
// FUNCTION: STARFLEETOP 0x00529e0f
inline tObject_00529e0f::~tObject_00529e0f()
{
}

// HYPOTHESIS: the record's assignment: it deletes its items and takes the other's (0x00529f6c).
// FUNCTION: STARFLEETOP 0x00529e49
fn_00529e49_owner &fn_00529e49_owner::fn_00529e49(void *p)
{
	if (p != this) {
		for (int i = 0; i < m_128; i++) {
			if (m_d8[i]) {
				delete m_d8[i];
				m_d8[i] = 0;
			}
		}
		fn_00529f6c(p);
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x00529e92
fn_00529e49_owner::~fn_00529e49_owner()
{
	for( int i = 0; i < m_128; i++ )
		delete m_d8[i];
}

// HYPOTHESIS: the copy that the assignment and the copy constructor (0x00529d55) share.
// FUNCTION: STARFLEETOP 0x00529f6c
void fn_00529e49_owner::fn_00529f6c(void *p)
{
	const fn_00529e49_owner& other = *(const fn_00529e49_owner *)p;

	m_00 = other.m_00;
	m_04 = other.m_04;
	m_14 = other.m_14;
	m_44 = other.m_44;
	m_24 = other.m_24;
	m_34 = other.m_34;
	m_48 = other.m_48;
	m_64 = other.m_64;
	m_68 = other.m_68;
	m_4c = other.m_4c;
	m_6c = other.m_6c;
	m_70 = other.m_70;
	m_74 = other.m_74;
	m_78 = other.m_78;
	m_7c = other.m_7c;
	m_80 = other.m_80;
	m_84 = other.m_84;
	m_88 = other.m_88;
	m_128 = other.m_128;
	m_12c = other.m_12c;
	m_8c = other.m_8c;
	m_9c.fn_005320b3( *(const fn_0052a11f_object *)&other.m_9c );
	m_d4 = other.m_d4;

	// MATCH-ONLY: the vector's clear() and assign(), called as their claims declare them.
	fn_0052a550_owner& list = *(fn_0052a550_owner *)&m_c4;
	const fn_0052a550_owner& from = *(const fn_0052a550_owner *)&other.m_c4;
	list.fn_0052a93d( list.begin(), list.end() );
	list.fn_0052a550( from.begin(), from.end() );

	for( int i = 0; i < 20; i++ )
	{
		if( i < m_128 && other.m_d8[i] )
			m_d8[i] = new tTeamSpec( *other.m_d8[i] );
		else
			m_d8[i] = 0;
	}
}
