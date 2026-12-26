//	fn_0054f4d9_owner.h

#if !defined( fn_0054f4d9_owner_h )
#define fn_0054f4d9_owner_h

// HYPOTHESIS: the class is not known; it is the object at +0x4c of another (0x0057e9db adds 0x4c
// and jumps here) and sends a message to the address while its byte at +0x3c is set.
class fn_0054f4d9_owner
{
public:
	void fn_0054f4d9();

	char field_00[0x3c];
	bool field_3c;
};

#endif
