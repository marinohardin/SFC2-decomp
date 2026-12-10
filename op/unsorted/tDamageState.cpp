// Unit:      unsorted/tDamageState.cpp

// HYPOTHESIS: free __stdcall functions (both pop their argument); the argument's type is not
// known, and neither function has a name or class in the symbol table.
bool __stdcall fn_00450e9c( int param_1 );

// FUNCTION: STARFLEETOP 0x00450eed
int __stdcall fn_00450eed( int param_1 )
{
	return !fn_00450e9c( param_1 );
}
