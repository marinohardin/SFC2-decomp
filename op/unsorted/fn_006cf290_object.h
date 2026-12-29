//	fn_006cf290_object.h: a 20-byte value.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006cf290_object_h
#define fn_006cf290_object_h 1

#include <string>

// HYPOTHESIS: a 20-byte value (16 bytes and a flag); the type of data is not known.
// fn_006cf2d0_object, whose constructor is 0x006cf2d0, derives from it.
class fn_006cf290_object
{
public:
	fn_006cf290_object();
	fn_006cf290_object(const void *data);
	fn_006cf290_object(const std::string &text);
#ifdef FN_006CF2D0_UNFILLED_BASE
	// MATCH-ONLY: 0x006cf2d0 goes straight to 0x006cf410 without zeroing the value first. The
	// original very likely had that constructor on this class; the derived class that other units
	// name takes this way past the default constructor.
	enum eUnfilled { eUnfilled_0 };
	explicit fn_006cf290_object(eUnfilled) {}
#endif

	bool fn_006cf490(const std::string &text);
	void fn_006cf5d0(const void *data);
#ifdef FN_006CF290_TEXT_MEMBERS	// MATCH-ONLY: the declarations swap two register loads in 0x005d6617
	// MATCH-ONLY: throw(), as 0x006cf490 sets no unwind state for its second string before the call.
	bool fn_006cf410(const std::string &text, unsigned short port) throw();
	bool fn_006cf600(const std::string &text, unsigned short port);
	void fn_006cf5a0(const void *data);
#endif

	unsigned long	m_00[4];
	unsigned char	m_10;
};

#endif
