# Research controls

Start with a private backup of an initialized v2 database. Run these commands from the tool folder. Use one shared local database for collaborating processes. Separate copies cannot coordinate leases.

```
python research.py ledger.sqlite init
python research.py ledger.sqlite status
python research.py ledger.sqlite queue request.json
```

Use this synthetic request shape. Replace the base with the ledger's full meta.base and use a stable, agreed topic per dependency. Topic strings are case-sensitive. Only queue takes question.

```json
{"base":"example","topic":"class/Example","actor":"analyst","question":"Where is Example declared?"}
```

Repeat the last command with the action in place of queue and the same base, topic and actor plus these fields.

| Action | Fields and effect |
|---|---|
| take | Optional seconds from 1 to 86400, default 3600. Exclusive until expiry. An expired assignment can be taken again. |
| release | reason. Return to queue with all findings preserved. |
| observe | field, value, kind, ref as nonempty strings. Use a single-valued field at a consistent scope and normalize values before entry. Include path, line or reproducible receipt. |
| submit | result, next. Requires at least one record or stronger. Ends the lease. |
| resolve | Independent reviewer supplies numeric a, b and chosen finding IDs from conflicts and a reason. |
| accept | Independent reviewer supplies reason and next. Requires no open conflicts and one undefeated source or probe value per field. |
| hold | Independent reviewer supplies reason and next. Preserves unresolved questions without accepting a conclusion. |
| return | Independent reviewer supplies reason to queue further work. |
| reopen | reason for revisiting an accepted or held topic. Prior observations remain. |

Strength is ordinal. 0 is hypothesis, 1 record, 2 source, 3 probe. Repetition cannot increase strength. Confidence displays the strongest evidence for each value, including losing and disputed values. Always consult conflicts and journal together. Different values of one field open pairwise disputes. Different dates, claims or scopes need distinct fields. A circular decision with no winner prevents acceptance. Correct mistaken resolutions by opening a separately linked investigation with a new topic and citing the old decision.

Actor labels are trusted local identifiers. Use a distinct person or agent for independent review. Verify citations, scope, dates, assumptions, negative findings and reproducibility manually. A grade is a claim about evidence type. The tool cannot authenticate identities or prove the contents of a citation. The journal records workflow actions. Direct SQL writes bypass controls. Use status to check expiry in Unix seconds and stale flags. When the base changes, queue a fresh topic on the new base. Recheck same-base changes to inputs and reservations manually.

The optional archive_evidence table records historical dispositions, artifact names and digests separately from attempts. Archive rows are private and never affect readiness. inspect_links.inspect(db, root, pairs) accepts integer caller/target tuples and returns indexed direct sites and lexical hints. Use a standard SQLite connection and the matching clean checkout. Missing indexed text is unknown. A type name or missing direct include cannot establish compiler visibility, runtime dispatch or an actual blocker.

These controls do not modify matching, authorize repository edits or submit claims. Keep large and unresolved functions visible. Share the source distribution only. Never distribute database copies, status exports or research evidence.
