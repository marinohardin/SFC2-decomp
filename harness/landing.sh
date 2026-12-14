#!/bin/sh
# The landing step: run once on an integration branch, after the lanes' pull requests are merged
# into it. Lanes commit source only (harness/README.md, "Lanes commit source only"), so this is
# where develop's matched_set.json and op/manifest.tsv catch up with the claims in op/.
#
#   harness/landing.sh [BASE]        BASE: the ref the landing is held to, default origin/develop
#
# 1. Rebuilds every claimed function and records its score in analysis/results/matched_set.json:
#    a raised score or a newly exact function is stored, and the name, symbol, unit and size of
#    every entry are refreshed from the tree (build-and-verify's own scoring; `verify.py --land`).
#    A function that scores lower than BASE's record, or has lost its source, is reported as a
#    REGRESSION and this script exits non-zero without writing the matched set; an address on
#    analysis/results/released.tsv is the one exception, recorded at its new, lower score.
# 2. Syncs the symbol table to the claims from the build step 1 just made (tools/symbols.py
#    claim; the seed in keep-existing mode fills empty rows from agreeing exact callers; then
#    check), so an integration branch ends with every claimed row current.
# 3. Regenerates op/manifest.tsv from the annotations and the new matched set (tools/manifest.py).
#
# 4. Prints the new stand-in classes of this tree against BASE (harness/lib/standins.py), each with
#    the STAND-IN allowance a lane recorded for it, if any. Informational: the integrator judges.
# 5. Writes analysis/results/nearmiss.tsv: the near-miss label of every claimed function the build
#    of step 1 left short of exact (harness/lib/nearmiss.py; no model, no compile), so anyone who
#    clones can see why a function sits where it does. Lanes' prompts, outputs and costs stay local.
#
# Commit what it changes (matched_set.json, the symbol table, nearmiss.tsv, op/manifest.tsv). Exit 0 landed, 1 a regression, 2 a function could not be built or scored.
for v in HARNESS_MATCHED_SET SFCOP_LANE; do
    if [ -n "$(printenv "$v" 2>/dev/null)" ]; then
        echo "ERROR $v is set: that is a grind lane's environment, and a landing would record into the lane's copy. Unset it; the landing records into analysis/results/matched_set.json" >&2
        exit 2
    fi
done
here=$(cd "$(dirname "$0")" && pwd)
repo=$(dirname "$here")
base=${1:-origin/develop}
cd "$repo" || exit 2
PYTHONPATH="$repo" python3 -m harness.lib.verify --land --base "$base" || exit $?
claim_out=$(mktemp "${TMPDIR:-/tmp}/claim-out.XXXXXX") || exit 2
trap 'rm -f "$claim_out"' EXIT
trap 'exit 2' INT TERM HUP
python3 tools/symbols.py claim > "$claim_out" 2>&1
rc=$?
if [ "$rc" -ne 0 ]; then
    cat "$claim_out" >&2
    # tools/symbols.py: EXIT_REFUSED 3, EXIT_STALE 4
    case $rc in
        3) echo "ERROR a claim tried to replace a symbol the table holds with evidence mangled or add: make the claim compile the table's symbol (or, if the table is wrong, run tools/symbols.py claim --replace-evidence <address>)" >&2 ;;
        4) echo "ERROR the build folder's symbols are not of this source tree (an edit after the build, or a build that failed): run harness/build-and-verify.sh --all, then claim again" >&2 ;;
        *) echo "ERROR tools/symbols.py claim failed for a reason other than a refused replacement or a stale build; what it printed is above" >&2 ;;
    esac
    exit 2
fi
cat "$claim_out"
# Rows still empty are filled from the exact callers that agree on a symbol (evidence callers);
# existing values are kept: no --reseed.
report=$(mktemp "${TMPDIR:-/tmp}/seed-report.XXXXXX") || exit 2
python3 analysis/scripts/seed_symbols.py --report "$report" || { rm -f "$report"; exit 2; }
rm -f "$report"
python3 tools/symbols.py check || exit 2
PYTHONPATH="$repo" python3 -m harness.lib.standins --report --base "$base" || true
# Written to a scratch file first, so a failed labelling never leaves a half-written summary.
summary=analysis/results/nearmiss.tsv
trap 'rm -f "$claim_out" "$summary.part"' EXIT
PYTHONPATH="$repo" python3 -m harness.lib.nearmiss --tsv > "$summary.part" && mv "$summary.part" "$summary" || {
    rm -f "$summary.part"
    echo "ERROR the near-miss labels could not be written to $summary (harness/lib/nearmiss.py printed why above)" >&2
    exit 2
}
exec python3 tools/manifest.py
