//	fn_00407db2_Object.h
//
//	The functions of this class are in unsorted/fn_00407D98.cpp.

#if !defined( fn_00407db2_Object_h )
#define fn_00407db2_Object_h

// HYPOTHESIS: no evidence names the class of the getters from 0x00407e00 on, nor ties it to
// the classes above; sized only as far as the bytes need. The member's type is a 32-bit value.
// The setters 0x00407db2-0x00407df3, which write the same fields, are declared on
// fn_004026ec_Dest in unsorted/fn_00402000.cpp, so this may be that class.
class fn_00407db2_Object
{
public:
	long fn_00407e00();
	long fn_00407e07();
	long fn_00407e0e();
	long fn_00407e15();
	long fn_00407e1c();
	long fn_00407e23();

	char m_00[0x654];
	long m_654;
	long m_658;
	long m_65c;
	long m_660;
	long m_664;
	long m_668;
};

#endif
