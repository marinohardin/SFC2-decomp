CREATE TABLE IF NOT EXISTS meta(name TEXT PRIMARY KEY, value TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS catalog(
 address INTEGER PRIMARY KEY, size INTEGER, kind TEXT, library INTEGER, unit TEXT,
 name TEXT, signature TEXT, provenance TEXT, class TEXT, symbol TEXT, evidence TEXT,
 source TEXT, exact INTEGER, score REAL, boundary INTEGER, owner_rule TEXT);
CREATE INDEX IF NOT EXISTS by_unit ON catalog(unit);
CREATE TABLE IF NOT EXISTS units(unit TEXT PRIMARY KEY, lo INTEGER, hi INTEGER, evidence TEXT, held INTEGER);
CREATE TABLE IF NOT EXISTS symbols(address INTEGER,kind TEXT,name TEXT,class TEXT,symbol TEXT,evidence TEXT);
CREATE INDEX IF NOT EXISTS sym_addr ON symbols(address);
CREATE TABLE IF NOT EXISTS types(name TEXT PRIMARY KEY, leaf TEXT, file TEXT, bases TEXT);
CREATE INDEX IF NOT EXISTS type_leaf ON types(leaf);
CREATE TABLE IF NOT EXISTS members(class TEXT, name TEXT, line INTEGER, details TEXT);
CREATE INDEX IF NOT EXISTS member_owner ON members(class);
CREATE TABLE IF NOT EXISTS rtti(name TEXT, parents TEXT, size TEXT, origin TEXT);
CREATE TABLE IF NOT EXISTS slots(address INTEGER, class TEXT, slot TEXT, vtable TEXT);
CREATE TABLE IF NOT EXISTS includes(unit TEXT, file TEXT, PRIMARY KEY(unit,file));
CREATE TABLE IF NOT EXISTS sdk(address INTEGER, symbol TEXT, tier TEXT, score REAL);
CREATE INDEX IF NOT EXISTS sdk_addr ON sdk(address);
CREATE TABLE IF NOT EXISTS calls(caller INTEGER,site INTEGER,target INTEGER,PRIMARY KEY(caller,site));
CREATE INDEX IF NOT EXISTS by_target ON calls(target);
CREATE INDEX IF NOT EXISTS by_site ON calls(site);
CREATE TABLE IF NOT EXISTS issues(number INTEGER PRIMARY KEY,title TEXT,state TEXT,author TEXT,
 updated TEXT,merged TEXT,kind TEXT);
CREATE TABLE IF NOT EXISTS ranges(number INTEGER,lo INTEGER,hi INTEGER);
CREATE TABLE IF NOT EXISTS outcomes(claim INTEGER,address INTEGER,disposition TEXT,trials INTEGER,
 PRIMARY KEY(claim,address));
CREATE TABLE IF NOT EXISTS attempts(claim INTEGER,address INTEGER,seq INTEGER,score REAL,exact INTEGER,
 model TEXT,cost REAL,receipt TEXT,PRIMARY KEY(claim,address,seq));
CREATE TABLE IF NOT EXISTS facts(id TEXT,cycle INTEGER,base TEXT,symbol TEXT,status TEXT,
 finding TEXT,source TEXT,trigger TEXT,next_step TEXT,PRIMARY KEY(id,cycle));
CREATE TABLE IF NOT EXISTS links(id TEXT,cycle INTEGER,address INTEGER,PRIMARY KEY(id,cycle,address));
CREATE TABLE IF NOT EXISTS changes(previous TEXT,current TEXT,address INTEGER,old_score REAL,new_score REAL,
 old_exact INTEGER,new_exact INTEGER);
CREATE TABLE IF NOT EXISTS refreshes(stamp TEXT,base TEXT,updated TEXT);
CREATE TABLE IF NOT EXISTS performance(claim INTEGER PRIMARY KEY,metrics TEXT);
CREATE TABLE IF NOT EXISTS dependencies(id TEXT,cycle INTEGER,target INTEGER,
 PRIMARY KEY(id,cycle,target));
CREATE INDEX IF NOT EXISTS dep_target ON dependencies(target);
CREATE INDEX IF NOT EXISTS link_addr ON links(address);
CREATE INDEX IF NOT EXISTS outcome_addr ON outcomes(address);
CREATE TABLE IF NOT EXISTS inputs(path TEXT PRIMARY KEY,sha TEXT,policy TEXT,records INTEGER);
CREATE TABLE IF NOT EXISTS observations(path TEXT,line INTEGER,address INTEGER,subject TEXT,
 evidence TEXT,PRIMARY KEY(path,line));
CREATE INDEX IF NOT EXISTS obs_addr ON observations(address);
CREATE INDEX IF NOT EXISTS obs_subject ON observations(subject);
CREATE TABLE IF NOT EXISTS layout(file TEXT,line INTEGER,owner TEXT,kind TEXT,name TEXT,
 value INTEGER,basis TEXT,PRIMARY KEY(file,line,kind));
CREATE INDEX IF NOT EXISTS layout_owner ON layout(owner);
CREATE TABLE IF NOT EXISTS sdk_files(path TEXT PRIMARY KEY,sha TEXT);
CREATE TABLE IF NOT EXISTS sdk_names(path TEXT,line INTEGER,kind TEXT,name TEXT);
CREATE INDEX IF NOT EXISTS sdk_name ON sdk_names(name);
CREATE TABLE IF NOT EXISTS builds(path TEXT,sha TEXT,address INTEGER,score REAL,exact INTEGER,
 strict INTEGER,rebuilt_size INTEGER,diff_count INTEGER,mismatches INTEGER,failed INTEGER,
 PRIMARY KEY(path,sha));
CREATE INDEX IF NOT EXISTS build_addr ON builds(address);
CREATE TABLE IF NOT EXISTS references_v2(caller INTEGER,site INTEGER,kind TEXT,value INTEGER,
 PRIMARY KEY(caller,site,kind,value));
CREATE INDEX IF NOT EXISTS ref_value ON references_v2(value);
CREATE TABLE IF NOT EXISTS discussions(issue INTEGER,kind TEXT,id INTEGER,author TEXT,
 updated TEXT,url TEXT,sha TEXT,PRIMARY KEY(kind,id));
CREATE TABLE IF NOT EXISTS decisions(id TEXT,version INTEGER,issue INTEGER,url TEXT,
 scope TEXT,disposition TEXT,base TEXT,PRIMARY KEY(id,version));
CREATE TABLE IF NOT EXISTS source_files(path TEXT PRIMARY KEY,sha TEXT);
CREATE TABLE IF NOT EXISTS refresh_delta(base TEXT,path TEXT,prior_hash TEXT,current_hash TEXT);
CREATE VIEW IF NOT EXISTS latest AS
 SELECT f.*,CASE WHEN base != (SELECT value FROM meta WHERE name='base') THEN 'revalidate'
 ELSE status END AS decision FROM facts f JOIN (SELECT id,max(cycle) cycle FROM facts GROUP BY id) USING(id,cycle);
CREATE VIEW IF NOT EXISTS reservations AS
 SELECT DISTINCT u.unit, r.number FROM units u JOIN ranges r ON u.lo<=r.hi AND u.hi>=r.lo
 JOIN issues i USING(number) WHERE i.state='open';
CREATE VIEW IF NOT EXISTS pending AS
 SELECT * FROM catalog WHERE kind='function' AND library=0 AND exact=0 AND boundary=0;
CREATE VIEW IF NOT EXISTS exposure AS
 SELECT DISTINCT p.address,p.size,p.unit,c.target FROM pending p JOIN calls c ON p.address=c.caller
 WHERE c.target IS NOT NULL;
CREATE VIEW IF NOT EXISTS research_queue AS
 SELECT p.*,CASE WHEN EXISTS(SELECT 1 FROM meta WHERE name='issues') THEN
 EXISTS(SELECT 1 FROM reservations r WHERE p.unit=r.unit) END AS reserved,
 EXISTS(SELECT 1 FROM outcomes o WHERE o.address=p.address) AS prior_disposition,
 EXISTS(SELECT 1 FROM observations o WHERE o.address=p.address AND o.path='analysis/results/released.tsv') AS released,
 (p.source IS NOT NULL AND p.source!=p.unit) AS cross_unit,
 EXISTS(SELECT 1 FROM outcomes o WHERE o.address=p.address AND trials>0) AS attempted,
 EXISTS(SELECT 1 FROM latest f JOIN links l USING(id,cycle) WHERE l.address=p.address
 AND f.decision!='resolved') AS review_needed
 FROM pending p;
CREATE VIEW IF NOT EXISTS direct_risks AS
 SELECT DISTINCT e.address,e.target,'reviewed target' category,f.id reason
 FROM exposure e JOIN dependencies d ON d.target=e.target JOIN latest f USING(id,cycle)
 WHERE f.decision IN ('waiting','investigate')
 UNION ALL
 SELECT e.address,e.target,'foreign source',t.file
 FROM exposure e JOIN catalog c ON c.address=e.target JOIN types t ON c.class=t.name
 WHERE t.file!=e.unit AND (t.file LIKE '%.cpp' OR t.file LIKE '%.cc' OR t.file LIKE '%.c')
 AND NOT EXISTS (SELECT 1 FROM includes i WHERE i.unit=e.unit AND i.file=t.file);
CREATE VIEW IF NOT EXISTS risk_rollup AS
 SELECT address,count(distinct target) risk_targets FROM direct_risks GROUP BY address;
CREATE VIEW IF NOT EXISTS risk_edges AS
 SELECT DISTINCT r.address,r.target,EXISTS(
 SELECT 1 FROM latest f JOIN links l USING(id,cycle) JOIN dependencies d USING(id,cycle)
 WHERE l.address=r.address AND d.target=r.target AND f.decision IN ('waiting','investigate')
 ) AS linked FROM direct_risks r;
CREATE VIEW IF NOT EXISTS recommendations AS
 SELECT p.address,p.unit,p.size,p.class,p.score,p.owner_rule,p.reserved,p.attempted,
 p.review_needed,p.prior_disposition,p.released,p.cross_unit,coalesce(r.risk_targets,0) risk_targets,
 CASE WHEN reserved IS NULL THEN 'check reservations'
 WHEN reserved THEN 'reserved'
 WHEN owner_rule NOT IN ('class','assert-path') THEN 'outside unit policy'
 WHEN released THEN 'review release'
 WHEN cross_unit THEN 'check implementation ownership'
 WHEN review_needed THEN 'review evidence'
 WHEN attempted THEN 'check prior stop'
 WHEN prior_disposition THEN 'revalidate prior disposition'
 WHEN r.address IS NOT NULL THEN 'inspect callees'
 WHEN t.file IS NULL THEN 'identify receiver'
 WHEN t.file=p.unit THEN 'inspect local members'
 WHEN EXISTS(SELECT 1 FROM includes i WHERE i.unit=p.unit AND i.file=t.file)
 THEN 'check header ownership' ELSE 'check type access' END next_step
 FROM research_queue p LEFT JOIN risk_rollup r USING(address) LEFT JOIN types t ON p.class=t.name;

CREATE TABLE IF NOT EXISTS reviews23(
 claim INTEGER,head TEXT,base TEXT,graph TEXT,digest TEXT,reference TEXT,PRIMARY KEY(claim,head));
CREATE TABLE IF NOT EXISTS observations23(
 claim INTEGER,head TEXT,address INTEGER,size INTEGER,unit TEXT,catalogue_class TEXT,
 status TEXT,trials INTEGER,direct INTEGER,indirect INTEGER,receiver TEXT,category TEXT,
 evidence TEXT,gates TEXT,PRIMARY KEY(claim,head,address));
CREATE INDEX IF NOT EXISTS reviewed_address ON observations23(address);
CREATE TABLE IF NOT EXISTS events23(seq INTEGER PRIMARY KEY,claim INTEGER,head TEXT,
 event TEXT,reference TEXT,UNIQUE(claim,head,event,reference));
CREATE TABLE IF NOT EXISTS dependencies23(
 claim INTEGER,head TEXT,address INTEGER,site INTEGER,receiver TEXT,slot INTEGER,
 declaration TEXT,arguments TEXT,result TEXT,confidence TEXT,reference TEXT,
 PRIMARY KEY(claim,head,address,site));
