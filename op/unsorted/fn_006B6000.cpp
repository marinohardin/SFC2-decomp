// Unit:      unsorted/fn_006B6000.cpp
// Functions: 0x006b6080 to 0x006b6d80, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// Writes the header of a transparent run, tagged in its two top bits, and returns its size in
// bytes. A null destination only measures.
// FUNCTION: STARFLEETOP 0x006b6960
unsigned long EmitTransparentRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, unsigned int kRunLen )
{
	switch( kDstBitDepth )
	{
		case 8:
		case 24:
			if( pDestination )
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) (kRunLen | 0xc0);
			return 1;

		case 16:
			if( pDestination )
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset) = (unsigned short) (kRunLen | 0xc000);
			return 2;

		case 32:
			if( pDestination )
				*(unsigned long *) ((unsigned char *) pDestination + kDstOffset) = kRunLen | 0xc0000000;
			return 4;
	}

	return 0;
}
