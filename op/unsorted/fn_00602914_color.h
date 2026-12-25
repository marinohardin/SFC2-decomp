//	fn_00602914_color.h: one entry of the colour tables 0x00602914 and 0x0060556c read.

#ifndef fn_00602914_color_h
#define fn_00602914_color_h 1

// HYPOTHESIS: a colour of a list box's text, three bytes: red, green and blue. The two panels
// hold tables of 18.
struct fn_00602914_color
{
	unsigned char	red;
	unsigned char	green;
	unsigned char	blue;
};

#endif	// fn_00602914_color_h
