//	fn_0053f25c_owner.h: the class of the accessors at 0x0053f25c to 0x0053f30f.

#ifndef fn_0053f25c_owner_h
#define fn_0053f25c_owner_h 1

#include "unsorted/fn_0042b0fd_owner.h"

#include <vector>

// Declared in unsorted/fn_0053F000.cpp and unsorted/fn_0054340c_owner.h.
class fn_0053f491_elem;
class fn_0054340c_owner;
struct fn_0053f2a2_arg;

// HYPOTHESIS: the owner of this getter is not known; the body returns the address of
// a member at 0x58. The class, the member names and the member type are placeholders.
class fn_0053f25c_owner
{
public:
	std::vector< fn_0053f491_elem > *fn_0053f25c();
	char fn_0053f260();
	std::vector< fn_0054340c_owner > *fn_0053f264();
	fn_0042b0fd_owner *fn_0053f268();
	long fn_0053f26c();
	long fn_0053f273();
	long fn_0053f27a();
	void fn_0053f2a2( const fn_0053f2a2_arg &arg );
	void fn_0053f2b7( char value );
	void fn_0053f2c1( const fn_0053f2a2_arg &arg );
	void fn_0053f2d6( long value );
	void fn_0053f2e3( long value );
	void fn_0053f2f0( long value );
	void fn_0053f2fd();
	void fn_0053f30f();

	char m_00[0x58];
	std::vector< fn_0053f491_elem > m_58;
	char m_68;
	char m_69[3];
	std::vector< fn_0054340c_owner > m_6c;
	fn_0042b0fd_owner m_7c;
	long m_8c;
	long m_90;
	long m_94;
};

#endif // fn_0053f25c_owner_h
