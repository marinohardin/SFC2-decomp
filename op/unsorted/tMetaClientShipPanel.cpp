// HYPOTHESIS: 0x00556ab0 is a destructor (it erases the object's nodes, frees them and zeroes the
// members) and 0x005f1f3c is the compiler-generated destructor of a class built on it. Neither
// class is named, so both are written as functions of the object pointer.
void __fastcall fn_00556ab0(void *object);

// FUNCTION: STARFLEETOP 0x005f1f3c
void __fastcall fn_005f1f3c(void *object)
{
	fn_00556ab0(object);
}
