# Proposal for an optional SFC2 research ledger

We recommend starting with an optional contributor tool for people who switch between models or workstations. Each person can reproduce the published evidence locally by refreshing at the same Git revision. Use [the handoff guide](V281.md) before considering a hosted exchange. The expected benefit is less repeated investigation. It still needs measurement on live work.

A later decision is whether to trial a small set of contributor-reviewed evidence records. Existing contributor rules, compiler checks and claim authority remain unchanged. No hosted repository or permission change is needed for the demonstration.

## Trial

1. Run python -B demo_exchange.py from the unpacked package. It uses two temporary local repositories, synthetic identifiers and in-memory databases. It simulates a disagreement, a reviewed correction, a repeat import and an attempted rewrite.
2. If useful, select a small representative scope including difficult unresolved cases. Choose a trial branch in an approved repository or a separate store. A maintainer designates reviewers and the authoritative branch. Keep the exchange optional. No CI changes are required.
3. Compare two independent checkout refreshes at the same revision. Require identical active record IDs, conflicts and stale flags. Reimport must add zero records. Confirm an invalid change leaves the previous database intact.
4. Compare similar batches with and without the ledger. Record total functions and bytes, attempted and deferred functions by reason, repeated investigations, elapsed research and review time, later overturned findings, and exact outcomes verified by the existing project tools. Include unresolved and difficult cases in the denominator. Record revision changes and differing assignments.
5. Continue only if the evidence saves enough repeated work to justify review and storage costs without more incorrect exclusions or reduced coverage. Decide the criteria before the trial. No throughput improvement has been established by the synthetic tests.

## Ownership choices

- Standalone users keep all data local and can ignore the exchange.
- A collaborative trial can use a separate Git repository approved by its participants.
- Integrated use needs explicit owner approval of the records folder, review rules, allowed evidence, credentials and retention. Submit infrastructure separately from game-source contributions. Avoid a dependency on any contributor account.

The owner can decline or end the trial by leaving the upstream workflow unchanged. Records are small metadata files. Every client stores its own generated indexes. The exchange does not replicate private notes, raw inputs, assignment locks, acceptance votes or complete SQLite databases. Participants still need their own permitted inputs and a trusted local source checkout. Git branch review is the trust boundary. Local validation checks structure and consistency and does not establish factual truth.
