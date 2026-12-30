#!/bin/bash
# Step 5: CSV exports, counts, and a reusable snapshot (.gzf of the program + project tarball).
set -euo pipefail
source "$(dirname "$0")/env.sh"

run_headless 05_export "$PROJECTS" "$MAIN_PROJECT" -process StarFleetOP.exe -noanalysis -readOnly \
	-postScript SfcExport.java "$EXPORTS" \
	-postScript SfcSaveGzf.java "$WORK/StarFleetOP_2552.gzf"
# Join the functions Ghidra splits after their exception-frame prolog (see join_eh_prologs.py).
python3 -I "$SCRIPTS/join_eh_prologs.py" "$EXPORTS" "$EXE" | tee "$RESULTS/join_eh_prologs.txt"
# Drop the functions Ghidra starts inside switch tables (see drop_jump_tables.py).
python3 -I "$SCRIPTS/drop_jump_tables.py" "$EXPORTS" "$EXE" | tee "$RESULTS/drop_jump_tables.txt"
# Join the functions Ghidra splits after a call or a prolog (see join_split_functions.py).
python3 -I "$SCRIPTS/join_split_functions.py" "$EXPORTS" "$EXE" | tee "$RESULTS/join_split_functions.txt"
# Name the game's own copies of library functions from their evidence (see name_game_copies.py).
python3 -I "$SCRIPTS/name_game_copies.py" "$EXPORTS" "$REPO/analysis/results/game_copy_names.tsv" \
	| tee "$RESULTS/name_game_copies.txt"
# Apply the corrections that are listed by address with their proof (see correct_functions.py).
python3 -I "$SCRIPTS/correct_functions.py" "$EXPORTS" "$REPO/analysis/results/function_corrections.tsv" \
	| tee "$RESULTS/correct_functions.txt"
# Give the ten-byte exception handlers the kind of the funclets they stand beside (see mark_eh_handlers.py).
python3 -I "$SCRIPTS/mark_eh_handlers.py" "$EXPORTS" "$EXE" | tee "$RESULTS/mark_eh_handlers.txt"
grep -h -E "^INFO  Sfc[A-Za-z]+\.java> " "$LOGS/05_export.out" | sed -E 's/ \(GhidraScript\) *$//' \
	> "$RESULTS/export_summary.txt" || true

# Project snapshot: the whole project (exe + imported SDK lib members) for other sessions.
SNAP="$WORK/SFCOP_ghidra_project.tar.gz"
tar -C "$PROJECTS" -czf "$SNAP" "$MAIN_PROJECT.gpr" "$MAIN_PROJECT.rep"
ls -l "$SNAP" "$WORK/StarFleetOP_2552.gzf" "$FIDB" | tee "$RESULTS/snapshot_files.txt"
python3 -I "$SCRIPTS/counts.py" "$REPO" > "$RESULTS/counts.md"
