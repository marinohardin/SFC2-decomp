// Unit:      unsorted/fn_0050AE13.cpp
// Functions: 0x0050ae13 to 0x0050af7c, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// FUNCTION: STARFLEETOP 0x0050af7c
void fn_0050af7c(char* path)
{
	if (path != 0 && *path != '\0') {
		char* src = path;
		char c;
		for (;;) {
			c = *src++;
			if (c == '\\')
				c = '/';
			*path = c;
			if (c == '\0')
				break;
			path++;
		}
		path--;
		if (*path == '/')
			*path = '\0';
	}
}
