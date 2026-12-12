"""Join one local Phase 2 batch to the ledger. Never modifies a readiness decision."""
import argparse
import json
import sqlite3
from pathlib import Path


def screen(db, snapshot, batch):
    meta = dict(db.execute('SELECT name,value FROM meta'))
    if not meta.get('decoder') or not meta.get('issues') or meta['base'] != snapshot['base']:
        raise ValueError('matching source, reservations and call graph required')
    selected = [b for b in snapshot['batches'] if b['name']==batch]
    if len(selected)!=1:
        raise ValueError('select one batch')
    rows = selected[0]['items']
    items = {int(i['address'],16):i for i in rows}
    if not items or len(items)!=len(rows):
        raise ValueError('empty or duplicate scope')
    db.row_factory = sqlite3.Row
    links = {}
    for e in db.execute("SELECT * FROM risk_edges"):
        if e['address'] in items:
            links.setdefault(e['address'],[]).append(
                dict(target='0x%08x'%e['target'],linked=bool(e['linked'])))
    output = []
    for r in db.execute('SELECT * FROM recommendations'):
        if r['address'] not in items:
            continue
        original = items[r['address']]
        if r['unit'] != original['unit'] or r['size']!=original['size']:
            raise ValueError('unit or boundary mismatch')
        output.append(dict(r, address=original['address'], planning=original['decision'],
                           evidence_links=links.get(r['address'],[])))
    if len(output)!=len(rows):
        raise ValueError('scope includes rows outside pending catalogue')
    output.sort(key=lambda i:(-i['size'],i['address']))
    risks = [i for i in output if i['risk_targets']]
    return dict(batch=batch, snapshot_saved=meta['issues_saved_utc'], base=meta['base'],
                scope=len(rows), reserved=sum(i['reserved'] for i in output),
                risk_functions=len(risks), risk_bytes=sum(i['size'] for i in risks),
                risk_pairs=sum(len(v) for v in links.values()),
                unreviewed_links=sum(not e['linked'] for v in links.values() for e in v),
                callers_with_unreviewed_links=sum(any(not e['linked'] for e in v) for v in links.values()),
                advisory_only=True, items=output)


if __name__=='__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('db',type=Path)
    p.add_argument('snapshot',type=Path)
    p.add_argument('batch')
    args = p.parse_args()
    conn = sqlite3.connect(args.db.resolve().as_uri()+'?mode=ro',uri=True)
    conn.execute('BEGIN')
    print(json.dumps(screen(conn,json.loads(args.snapshot.read_bytes()),args.batch),indent=2))
