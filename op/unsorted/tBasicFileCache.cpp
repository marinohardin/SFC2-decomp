// Unit:      unsorted/tBasicFileCache.cpp
// Functions: 0x0050ba41 to 0x0050bc96, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: frees a singly linked list of the file cache's entries; each entry owns the
// block at +0x08 and links to the next at +0x10. The entry's type has no known name, so the
// two fields are read by offset.
// FUNCTION: STARFLEETOP 0x0050baa5
void fn_0050baa5(void *entry)
{
    while (entry)
    {
        void *next = *(void **)((char *)entry + 0x10);
        delete *(void **)((char *)entry + 0x08);
        delete entry;
        entry = next;
    }
}
