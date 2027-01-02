//	fn_0060f640_str.h: the short string class 0x0060f640 builds, shared by the units that build one.

#if !defined( fn_0060f640_str_h )
#define fn_0060f640_str_h

// HYPOTHESIS: a 0x0c-byte class with a virtual table (0x007b64a4), built from a C string by
// 0x0060f640 and destroyed by 0x0060f6a0; its name is not known. tNetControl.h's
// c_004329af_entry has the same size and is a candidate. 0x0060f600 builds an empty one, and
// 0x0060f810 assigns a C string and returns the object.
class fn_0060f640_str
{
public:
	fn_0060f640_str();
	fn_0060f640_str( const char * s );
	// HYPOTHESIS: 0x0060f670, between this class's functions, is its copy constructor.
	fn_0060f640_str( const fn_0060f640_str & other );
	virtual ~fn_0060f640_str();
#ifdef fn_0060f640_str_DELETING_DESTRUCTOR
	fn_0060f640_str* fn_0060f620( unsigned char flags );	// MATCH-ONLY: for 0x0060f620
#endif
	fn_0060f640_str &fn_0060f810( const char * s );
	const char *fn_0060f6d0();
	int fn_0060f6e0();	// HYPOTHESIS: zero when the string is empty
	bool fn_0060f6f0( const fn_0060f640_str & other ) const;
	bool fn_0060f770( const fn_0060f640_str & other ) const;	// HYPOTHESIS: the opposite of 0x0060f6f0

	char*	m04;
	int	m08;
};

#endif // fn_0060f640_str_h
