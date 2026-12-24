// Unit:      unsorted/fn_00529C78.cpp
// Functions: 0x00529c78 to 0x00529f6c, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_00529e0f.h"
#include "unsorted/fn_00529e49_owner.h"
#include "unsorted/fn_00529d55_elem.h"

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

// FUNCTION: STARFLEETOP 0x00529e0f
tObject_00529e0f::~tObject_00529e0f()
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
