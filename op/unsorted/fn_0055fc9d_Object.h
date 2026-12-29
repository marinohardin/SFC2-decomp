//	fn_0055fc9d_Object.h: shared by unsorted/fn_0055FAE0.cpp and unsorted/nAsyncSecurityProcedures__tVerifyClient_005CFA62.cpp.

#if !defined( fn_0055fc9d_Object_h )
#define fn_0055fc9d_Object_h 1

// HYPOTHESIS: one object owns the three accessors (adjacent bodies). 0x005cfa62 calls them on a
// tVerifyClientRequest, so they are probably that class's. The member sizes are only the gaps
// between the offsets.
class fn_0055fc9d_Object
{
public:
	void* fn_0055fc9d();
	void* fn_0055fca4();
	void* fn_0055fcab();

private:
	char m000[0x43c];
	char m43c[0x10];
	char m44c[0xf8];
	char m544[1];
};

#endif
