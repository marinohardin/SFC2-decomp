//	fn_004ce28c_Text.h: the text 0x004ce28c parses out of a string.
// Evidence:  its own functions (original class unknown)

#ifndef fn_004ce28c_Text_h
#define fn_004ce28c_Text_h 1

class tString;

// HYPOTHESIS: what 0x004ce28c makes of a string: its text in 16-bit characters, the length, and the
// name of the font to draw it with (empty for the default one). 0x8c bytes, from vfunction24's frame.
// A string may start with commands, "~f:font:", "~x:number:" and "~y:number:", closed by a "~".
struct fn_004ce28c_Text
{
	unsigned short *field_00;
	int field_04;
	char field_08[ 0x80 - 0x08 ];
	int field_80;	// the number of the x command
	int field_84;	// the number of the y command
	int field_88;	// the position reached in the text
	bool fn_004ce1d0( char *dest, int size );
	// HYPOTHESIS: the class's constructor (it returns this); a member function here because its
	// caller, tSFCStatic::vfunction24, is written that way.
	fn_004ce28c_Text *fn_004ce28c( const tString &s );
};

#endif	// fn_004ce28c_Text_h
