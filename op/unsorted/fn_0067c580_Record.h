#ifndef fn_0067c580_Record_h
#define fn_0067c580_Record_h 1

#include "Tiger/tstring.h"

// HYPOTHESIS: a record of a string and two dwords with no name in the exe; this is its
// assignment operator.
struct fn_0067c580_Record
{
	tString	m_name;
	long	m_28;
	long	m_2c;

	fn_0067c580_Record& fn_0067c580( const fn_0067c580_Record& x );
};

#endif	// fn_0067c580_Record_h
