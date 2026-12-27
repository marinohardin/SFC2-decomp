//	fn_006e19b0_object.h: the reader a received message is taken apart with.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e19b0_object_h
#define fn_006e19b0_object_h 1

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
#ifdef FN_006E19B0_OBJECT_STRINGS	// MATCH-ONLY: only for the unit that reads strings and includes <string>
	// HYPOTHESIS: reads a string behind a length of that many bytes.
	void fn_006e1b40( std::string& text, int lengthSize );
#endif

	const void* m00;
	const void* m04;
	unsigned long m08;	// HYPOTHESIS: the length of the data
};

#endif
