//	fn_0047dd24_owner.h: the view of the campaign screen that shows its messages and hides them.
// Evidence:  calls (class and original file unknown)

#ifndef fn_0047dd24_owner_h
#define fn_0047dd24_owner_h 1

#include <string>
#include "unsorted/fn_004d27fa_owner.h"

// HYPOTHESIS: 0x0047dcb3 and 0x0047dd24 are members of one class: both use the byte at +0xe14.
// 0x0047dac2 calls the first on its own object, and 0x0047dbbe uses the same member at +0xdb0.
class fn_0047dd24_owner
{
public:
	void fn_0047dac2( int code );
	void fn_0047dbbe( const char *text, int seconds );
	void fn_0047dcb3( const char *text, const std::string &name );
	void fn_0047dd24();

	char	pad00[0xdb0];
	fn_004d27fa_owner	m_db0;
	char	m_e14;
};

#endif // fn_0047dd24_owner_h
