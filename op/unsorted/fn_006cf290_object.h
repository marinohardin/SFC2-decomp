//	fn_006cf290_object.h: the 20-byte value 0x006cf290 constructs.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006cf290_object_h
#define fn_006cf290_object_h 1

// HYPOTHESIS: a 20-byte value (16 bytes and a flag); the argument types are not known.
// HYPOTHESIS: this is the class fn_00460000.cpp declares as fn_006cf2d0_object, whose
// constructor is 0x006cf2d0; the two declarations should be merged into one header.
class fn_006cf290_object
{
public:
	fn_006cf290_object();
	fn_006cf290_object(const void *data);
	fn_006cf290_object(const char *text);

	void fn_006cf490(const char *text);
	void fn_006cf5d0(const void *data);

	unsigned long	m_00[4];
	unsigned char	m_10;
};

#endif
