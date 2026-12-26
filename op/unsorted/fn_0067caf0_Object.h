//	fn_0067caf0_Object.h: the class whose assignment is STARFLEETOP 0x0067caf0.

#ifndef fn_0067caf0_Object_h
#define fn_0067caf0_Object_h 1

// HYPOTHESIS: a class with a vftable and four dwords, not identified; this is its assignment
// operator (the vftable pointer is not copied).
struct fn_0067caf0_Object
{
	long	m_04;
	long	m_08;
	long	m_0c;
	long	m_10;

	virtual void vfunction1();
	fn_0067caf0_Object& fn_0067caf0( const fn_0067caf0_Object& x );
};

#endif	// fn_0067caf0_Object_h
