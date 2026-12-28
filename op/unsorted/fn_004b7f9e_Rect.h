//	fn_004b7f9e_Rect.h: fn_004b7f9e_Rect, a rectangle of four ints. Its own header so that
//	unsorted/tGLSurface.cpp can call 0x004b99a4 without the tactical state's classes.
#ifndef fn_004b7f9e_Rect_h
#define fn_004b7f9e_Rect_h 1

// HYPOTHESIS: an int rectangle (left, top, right, bottom) with methods and no RTTI; the exe
// names neither it nor its methods. tState_Tactical::field_1f0 has the same shape.
struct fn_004b7f9e_Rect {
	int left;
	int top;
	int right;
	int bottom;
	void fn_004b7f9e(const fn_004b7f9e_Rect *other);
	void fn_004b99a4(fn_004b7f9e_Rect *out, const fn_004b7f9e_Rect *other) const;
	// HYPOTHESIS: inlined in 0x004b3809; the name is this project's own.
	bool Contains(int x, int y) const { return left <= x && top <= y && right > x && bottom > y; }
};

#endif // fn_004b7f9e_Rect_h
