//	fn_0050b34a_Line.h: one line of a scrolling text (tScrollText_SFC). Its constructor, 0x0050b34a,
//	is in unsorted/fn_0050B000.cpp; tScrollText_SFC::fn_0050b792 makes the lines.

#ifndef fn_0050b34a_Line_h
#define fn_0050b34a_Line_h 1

// HYPOTHESIS: one line of a scrolling text (tScrollText_SFC::field_04's list: the next at +0x0,
// the text at +0x8, the height at +0xc, times at +0x18 and +0x20). No vtable, no name in the exe.
struct fn_0050b34a_Line
{
	// MATCH-ONLY: throw(); the original's new-expression (0x0050b792) has no unwind frame.
	fn_0050b34a_Line( long length, unsigned short* text, const unsigned char* colour, long height ) throw();

	fn_0050b34a_Line*	field_00;
	long			field_04;
	unsigned short*		field_08;
	long			field_0c;
	// HYPOTHESIS: four colour bytes.
	unsigned char		field_10[4];
	long			field_14;
	double			field_18;
	double			field_20;
	float			field_28;
};

#endif // fn_0050b34a_Line_h
