// HYPOTHESIS: reads a 24-bit little-endian value; the argument arrives in ecx and no class is known.
// FUNCTION: STARFLEETOP 0x006078f5
unsigned int __fastcall fn_006078f5(const unsigned char* p)
{
	return (((p[2] << 8) | p[1]) << 8) | p[0];
}
