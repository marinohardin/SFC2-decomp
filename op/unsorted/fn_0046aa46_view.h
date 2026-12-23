//	fn_0046aa46_view.h: the accessor of the current view (tGameState.cpp, 0x0046aa46).
// Evidence:  calls (original name and file unknown)

#ifndef fn_0046aa46_view_h
#define fn_0046aa46_view_h 1

// HYPOTHESIS: the result is the tView3D the application handed to the current game state
// (0x0046a55e), or 0; tGameState.cpp keeps it as an integer.
unsigned int fn_0046aa46();

#endif	// fn_0046aa46_view_h
