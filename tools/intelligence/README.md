# SFC2 Decomp Intelligence

**v2.8.1 · Optional contributor tool for multi-model work.** [Start with the handoff guide](V281.md). Agents at the same revision can use the maintainer's published diagnostics without another build. Keep private observations local and pass on only reviewed findings. Ordinary refresh needs no wrapper or model account.

[Experimental v2.8 passive lane evidence](V28.md) adds optional collection to the existing refresh. The published index is additive. The exchange format stays unchanged.

[Experimental v2.7 lane evidence and paired comparison](V27.md) uses a separate private database. No change to the shared format or target eligibility.

For a maintainer-approved in-tree trial, use `TOOL=tools/intelligence` from the repository root in place of the standalone path below. Leave generated data outside the repository. [Example agent guidance](AGENTS.example.md) is inactive until explicitly adopted.

See [direct-call declaration review](V26.md) for the optional manifest and source check.

See [history and boundary review](V25.md) for optional preflight checks.

See [large-function research](V24.md) for dependency maps, optional receiver hints and planner comparisons.

Read [the review and planning guide](V23.md) for private upgrades, indirect call analysis, revision-specific outcomes, verification and owner decisions. The exchange format is unchanged.

See [optional Git exchange](SYNC.md) for independent databases and [the adoption proposal](ADOPTION.md) for a staged trial. Run `python -B demo_exchange.py` from the package folder for a synthetic two-checkout demonstration. No GitHub credentials are needed.

See [research controls](RESEARCH.md) for assignments, evidence grades, disagreements and independent review. The optional extension keeps the v2 inventory format.

See [the v2 guide](V2.md) for input coverage, limitations, new commands, and upgrading a private copy of a v1 ledger. Use a new folder for a fresh build.

Local research companion for [SFC2-decomp](https://github.com/marinohardin/SFC2-decomp). This package contains tools and synthetic tests. It includes no game, SDK, project checkout, saved database, user records, credentials or executable dumps. It does not claim work, run a compiler, grant access or publish anything. Use a separate database per module. This version supports STARFLEETOP only. The stable key within that module is the original address.

## Quick start

Use Python 3.10 or newer with SQLite, Git and a clean, trusted SFC2 checkout. Use an integration revision you trust because the importer runs the checkout's own Python modules. Do not run against an untrusted submission. Keep both the unpacked tool folder and private output outside the source checkout. Examples use a POSIX shell with working directory set to the checkout root. On Windows use equivalent paths and python. No pip installation is required.

```sh
TOOL=../intelligence
DATA=../private-intelligence
python3 -B -m unittest discover -s "$TOOL"
python3 -B "$TOOL/update.py" "$DATA"
python3 -B "$TOOL/report.py" "$DATA/intelligence.sqlite"
```

The first run creates a private SQLite database and Dashboard.md. The source-only mode needs no credentials, network or executable. No graph, reservation status or past attempts should be inferred from absence of those inputs. Use report.py --dashboard with the destination note path to render directly into a vault. This replaces only notes containing the generator marker. Keep manual comments separate. Do not share generated outputs without checking their contents.

## Optional inputs

With an authenticated GitHub CLI supporting gh api --paginate --slurp, add --github to update.py to read public issue and PR metadata. The snapshot stores author, title, labels, status, timestamps and the bodies of claim or reserved issues. Each fetch creates a private snapshot. The issue timestamp in the dashboard is the snapshot file modification time, not a freshness guarantee. Refresh before choosing work and run the official tools again.

For the local call graph use GNU objdump with i386 PE support (Linux or WSL is suitable) and your own installed Orion Pirates 2.6.5.2 executable. --exe reads the file only after checking its identity before decoding. No install files are copied. The graph file contains address-level call relationships and tool identity. Keep it private. A split Windows/WSL installation can run calls.py once in WSL and the other commands on Windows. Use exactly the same catalogue file including line endings.

```sh
python3 -B "$TOOL/update.py" "$DATA" --github --exe "$GAME/StarFleetOP.exe"
# Alternative split setup, with an existing private folder
python3 -B "$TOOL/calls.py" ghidra/exports/functions.csv "$GAME/StarFleetOP.exe" "$DATA/calls-v2.json"
python3 -B "$TOOL/ledger.py" "$DATA/intelligence.sqlite" --calls "$DATA/calls-v2.json"
```

The index uses linear disassembly of .text, realigning catalogue starts missed by the first pass. It records each call site in the corresponding function range. Embedded data, overlapping ranges, indirect calls, code folding, compiler helpers and tail jumps limit interpretation. A missing edge does not prove independence. SDK matches and fuzzy candidates are separate evidence. An unlocated candidate stays unlocated. The source parser may conflate namespaces. A matching leaf name is only a research lead.

## Typical review

```sh
DB="$DATA/intelligence.sqlite"
python3 -B "$TOOL/report.py" "$DB" --shortlist 20
python3 -B "$TOOL/report.py" "$DB" --repairs 20
python3 -B "$TOOL/report.py" "$DB" --shared 20
python3 -B "$TOOL/report.py" "$DB" --type tLogMessage
python3 -B "$TOOL/report.py" "$DB" --address "$ADDRESS"
python3 -B "$TOOL/report.py" "$DB" --impact "$TARGET_ONE" "$TARGET_TWO"
python3 -B "$TOOL/report.py" "$DB" --claim "$ISSUE_NUMBER"
python3 -B "$TOOL/report.py" "$DB" --changes
```

Use hexadecimal input for addresses. SQLite stores them as integers. The shortlist includes class and assert-path units without recorded overlap or marker holds. It ranks original outstanding bytes, keeping large functions visible. Inspect flags and prior attempts. No automatic ready classification is assigned. The shared query ranks pending callees by caller bytes, including common runtime helpers. The repairs query ranks caller exposure to reviewed dependencies and types found in another implementation file. Check real call signatures and existing alternatives before describing anything as blocked. Multiple targets can affect one caller. Impact deduplicates the caller across the supplied targets. Never add separate group totals as predicted gains.

For example, inspect the type record for tLogMessage, then the highest-ranked foreign-source leads. Examine a caller with the address command and check the receiver, symbols and include paths. Confirm the relevant version of CONTRIBUTING.md before considering scope. Keep discovery independent of claim, compiler and acceptance gates.

## Optional history

Pass --history to update.py with a private JSON object containing arrays called facts and claims. Both are optional. Example with synthetic data follows. Replace the revision with the full reviewed SHA and use your own evidence. Never put secrets or licensed content in a history file.

```json
{
  "facts": [{
    "id": "sample", "cycle": 1, "base": "0000000000000000000000000000000000000000",
    "symbol": "Example", "status": "investigate", "addresses": ["0x00000010"],
    "targets": ["0x00000030"], "finding": "Missing type evidence",
    "source": "local review", "trigger": "New declaration", "next": "Check the receiver"
  }],
  "claims": [{
    "number": 1,
    "rows": [{"address": "0x00000010", "status": "stopped",
      "attempts": [{"score": 12, "exact": false, "receipt": "sample-1"}]}],
    "metrics": {"active_minutes": null}
  }]
}
```

Use a higher cycle for a new fact about the same group. Supported states are investigate, waiting and resolved. Addresses are the reviewed callers. Optional targets are direct callees to flag elsewhere. Further callers are leads only. A new base marks past facts for revalidation. Pass full chronological attempts on updates. Use trial_count for aggregate-only history. Unknown model and cost remain null. Prior trials cannot be removed or rewritten by a refresh. Outcomes and metrics are latest snapshots. Keep original receipts independently.

An optional existing readiness JSON can be checked with python3 -B screen.py DB SNAPSHOT BATCH. It expects base and batches with name and items containing address, unit relative to op/, size and decision. It checks the exact revision and row identities and never writes back. A review flag on a caller does not establish that every target it touches has been examined.

## Refresh and safety

After updating a clean trusted source checkout, rerun update.py with the relevant options. The importer skips unchanged datasets, rebuilds the source index when HEAD changes and retains score changes and previous research. It reuses existing optional inputs when omitted. A changed catalogue requires a matching new graph if one was previously loaded. Use --reindex for a source parser change. The database refresh runs inside a transaction. Database queries are read-only. Keep original input snapshots to make results reproducible. Generated reports contain aggregates but still disclose project progress and research scope. Review sharing rights independently. Distribute only the explicit package files.
