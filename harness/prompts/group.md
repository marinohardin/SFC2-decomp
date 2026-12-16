You are rebuilding {{COUNT}} small functions of Star Trek Starfleet Command II: Orion Pirates
2.5.5.2 as C++ source that Visual C++ 6.0 SP4 compiles to the same machine code as the original.
They all lie in one translation unit, so one session takes them together ({{MODEL}}). {{ROLE}}

## The functions

In address order, which is their order in the source:

{{TARGETS}}

The original instructions of each are in the context pack after the rules.

## What to do

1. Find or create the translation unit for them under `{{SRC_ROOT}}/` (see
   `harness/SRC_LAYOUT.md`): `{{UNIT}}` in `op/UNITS.tsv`. Keep the functions in address order.
2. Put each function's own annotation on the line directly before its definition, such as:

       // FUNCTION: STARFLEETOP {{FIRST}}

3. Build and score them. This is the only judge of your work:

       harness/build-and-verify.sh {{ADDRESSES}}

   It compiles the unit with the original compiler and flags, compares each function with the
   original bytes, and prints `OK`/`ERROR` lines, the differing instructions, and the path of a
   side-by-side listing per function. Run it after every change.
4. Iterate until each function is at 100% or you cannot improve it further, then stop. Each
   function is judged and kept on its own: one you cannot finish does not cost the others. When
   you stop, the harness builds and scores them again; it lets you finish only if at least one
   went up and none went below its starting score. A function you give up on must still build:
   leave it unclaimed rather than broken. Stopping again after a refusal gives up the attempt.
5. If you stop with any function short of 100%, end your last message with a section that
   starts with the line `HANDOFF:` and holds at most eight short lines per such function, each
   group of lines starting with its address: what you tried, which differences remain, and what
   you suspect causes them. The harness gives it to the next attempt on each function.
6. For each function you take to 100% from a lower starting score, end your last message with
   one line `RULE: <what the diff showed> -> <the source change that fixed it> (for
   <address>)`, on one line, in source terms and without assembly. The harness collects these
   lines.

