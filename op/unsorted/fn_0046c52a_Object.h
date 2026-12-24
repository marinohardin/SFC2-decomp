//	fn_0046c52a_Object.h: the classes of the member functions 0x0046c52a to 0x0046c678.
// Evidence:  calls (original names and file unknown)

#ifndef fn_0046c52a_Object_h
#define fn_0046c52a_Object_h 1

// HYPOTHESIS: an unidentified class; its member function 0x0046c5c5 keeps a name at +0x4 and
// binds a new string value to it.
class fn_0046c5c5_Object
{
public:
	void fn_0046c5c5( const char *name );
	void fn_0046c678();
	void fn_0046c9e0();
	// HYPOTHESIS: inlined where 0x0046c697 stores the number; its name is not known.
	void fn_inlineSet( int n ) { m00 = n; fn_0046c9e0(); }

	int				m00;	// HYPOTHESIS: a number tState_Medals steps by 100 and never lets go below zero.
	const char			*m04;
};

// HYPOTHESIS: an unidentified class holding the object above at +0xc.
class fn_0046c52a_Object
{
public:
	void fn_0046c52a();
	void fn_0046c62a();

	char				pad00[0x0c];
	fn_0046c5c5_Object	m0c;
};

#endif	// fn_0046c52a_Object_h
