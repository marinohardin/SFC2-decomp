//	fn_006cf290_object.h: a 20-byte value.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006cf290_object_h
#define fn_006cf290_object_h 1

// HYPOTHESIS: a 20-byte value (16 bytes and a flag); the argument types are not known.
// fn_006cf2d0_object, whose constructor is 0x006cf2d0, derives from it.
class fn_006cf290_object
{
public:
	fn_006cf290_object();
	fn_006cf290_object(const void *data);
	fn_006cf290_object(const char *text);

	void fn_006cf490(const char *text);
#ifdef fn_006cf290_object_WITH_APPEND	// MATCH-ONLY: for the unit that calls it
	void fn_006cf5a0(const void *data);
#endif
	void fn_006cf5d0(const void *data);
#ifdef fn_006cf290_object_WITH_HOST	// MATCH-ONLY: for the unit that calls it, which includes <string>
	void fn_006cf600(const std::string& host, unsigned short port);
#endif

	unsigned long	m_00[4];
	unsigned char	m_10;
};

#endif
