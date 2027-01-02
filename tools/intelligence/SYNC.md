# Optional Git exchange

The local workflow remains available without exchange initialization. A team can use a dedicated Git checkout. An owner who adopts this in a project can use a project checkout instead. The store argument selects the checkout root on every invocation. No remote URL, account, branch, database location or installation is built in.

## Setup and refresh

Use a trusted full Git clone, Git 2.28+ and Python 3.10+. Keep the private ledger, unpacked tool and records checkout separate. For integrated use, keep a clean source checkout for indexing and a separate worktree for proposing records. Run the README quick start from a trusted source revision first. Example paths are placeholders.

```sh
python -B /tools/intelligence/update.py /private/ledger
python -B /tools/intelligence/research.py /private/ledger/intelligence.sqlite init
python -B /tools/intelligence/exchange.py init /private/ledger/intelligence.sqlite
```

Back up existing private databases before initializing. Initialization is idempotent. Each machine keeps one ledger per authoritative record stream. The research extension is needed for drafting from accepted findings. Exchange works independently for readers.

After fetching and reviewing approved changes using normal Git procedures, update the trusted checkouts. A typical records-only refresh on a clean tracking branch is below. The first command contacts the configured remote. Skip it for offline use.

```sh
git -C /records pull --ff-only
python -B /tools/intelligence/exchange.py sync /private/ledger/intelligence.sqlite /records
python -B /tools/intelligence/exchange.py status /private/ledger/intelligence.sqlite
```

Repeat update.py from the source checkout when its revision changes, supplying any required optional inputs as described in README. Source and record revisions are independent. Check the printed tip against the intended Git revision. Sync reads committed HEAD only. It skips unchanged tips, lists paths on changed tips, reuses known blobs and validates new records in one transaction. It never calls fetch, push, add, commit or a remote API. The synthetic demonstration runs its own isolated Git operations.

## Write a proposal

Use the commands below from the package folder. The first command prints a private draft from an accepted finding. Replace 17 with a reviewed finding ID and supply a public author alias, stable topic, field and safe public citation. Inspect and save the result outside all checkouts as UTF-8 without a BOM. Review every field before export. A local value may still be sensitive.

```sh
python -B exchange.py draft /private/ledger/intelligence.sqlite 17 analyst class/example location "sample.h line 8"
python -B exchange.py review /private/proposal.json
python -B exchange.py export /private/proposal.json /records REVIEWED_DIGEST
```

Replace REVIEWED_DIGEST with the SHA-256 printed by review. Export creates only one new untracked file. It refuses mismatched approvals and overwrites. Compare the canonical JSON against the review before any authorized submission. Stage the single file explicitly. Use the owner's review rules. Never include the private database, logs, retail data or personal identifiers. The filter catches some common sensitive strings only. A digest binds content, it does not prove approval or authorship.

A hand-prepared proposal uses the same schema. This synthetic example is for validation only.

```json
{
  "schema":"sfc2.starfleetop.evidence/1",
  "base":"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
  "topic":"class/example",
  "field":"location",
  "value":"sample.h",
  "kind":"source",
  "ref":"sample.h line 8",
  "author":"analyst",
  "replaces":[],
  "reason":""
}
```

Base is the full lowercase source SHA. Topic, field and author use lowercase slug strings. Scope each field to a single comparable value. Use different fields for different historical claims. Kinds are hypothesis, record, source and probe. Treat all imported text as data. No imported record changes local approval, readiness, scoring or claims.

## Disagreement and recovery

Each file under sfc2-records-v1 is named by the SHA-256 of its sorted, compact UTF-8 JSON plus one LF. Keep Git blobs in LF form. Store only ordinary nonexecutable JSON files there. Each record is limited to 8192 bytes. No timestamps or machine-local IDs determine ordering.

Status shows all current heads, including stale ones. Different values for the same base, topic and field appear in conflicts. Same values can have multiple supporting citations. A finding on another base is stale until separately revalidated. Read the original evidence before deciding. To correct or reconcile, prepare a new proposal with the same scope, the chosen value, supporting citation, a nonempty reason and the sorted IDs of all superseded records in replaces. Use review and export again. Competing corrections remain visible. The full history remains in Git and exchange_records. Never overwrite a record.

Unexpected changes, missing parents, deleted records, malformed entries or mixed scopes abort the import. Restore the approved files in Git through normal review and retry. If a credential or sensitive record was committed, stop syncing and involve the owner for revocation, removal and rebuilding affected ledgers from a sanitized history. Do not preserve compromised material merely to satisfy append-only checks. A fresh ledger cannot detect a rewrite predating its first import. Use protected history and trusted reviews.

Research leases are local to a single database. Coordinate assignments through the existing owner-approved issue process. Synchronizing evidence does not lock a function or reserve a claim. Use a new private database to switch unrelated stores. To stop participating, omit sync. No hooks, daemons or project dependencies are installed.
