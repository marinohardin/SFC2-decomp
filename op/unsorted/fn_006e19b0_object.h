//	fn_006e19b0_object.h: the reader a received message is taken apart with.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e19b0_object_h
#define fn_006e19b0_object_h 1

#ifdef fn_006e19b0_object_ALL_MEMBERS
#include <string>
class tRef_006e15b0;
#endif

// HYPOTHESIS: the class is not known; 0x005d870f reads two bytes and a dword from it.
// HYPOTHESIS: 0x006e16c0, declared as WONAPI::fn_006e16c0_object's, is its constructor.
class fn_006e19b0_object
{
public:
	// HYPOTHESIS: hands out that many bytes at the position and moves it past them.
	const void* fn_006e1700( unsigned long size );
	unsigned char fn_006e19b0();
	short fn_006e19c0();
	unsigned long fn_006e19d0();
#ifdef fn_006e19b0_object_ALL_MEMBERS	// MATCH-ONLY: more declarations swap two register loads in 0x005d6617
	void fn_006e16e0(const void* data, long size);
	void fn_006e1d10();	// HYPOTHESIS: sets the position to 0
	int fn_006e19a0();
	// HYPOTHESIS: the parameter and return types of these six; a number of 1, 2 or 4 bytes is read
	// as a length before the two kinds of text and before a block of bytes.
	long fn_006e19e0(unsigned char width);
	void fn_006e1a20(std::string& text, long length);
	void fn_006e1b40(std::string& text, unsigned char width);
	void fn_006e1b60(std::wstring& text, long length);
	void fn_006e1c40(std::wstring& text, unsigned char width);
	tRef_006e15b0 fn_006e1c60(unsigned char width);
#endif

	unsigned long m00;	// how far it has read
	const char* m04;
	unsigned long m08;	// the size of the data
};

#endif
