"""Build the reviewed presentation manifest from generated C, without dumping data."""
import json,re,sys
from pathlib import Path
from collections import defaultdict
from humanize import SOURCES,PLACEHOLDER,HERE
from csplit import tokens,split
texts={f:(HERE/f).read_text('latin1') for f in SOURCES}
alltext='\n'.join(texts.values())
names={}; taken=set()
def put(old,name,evidence,comment=None):
 if old in names:return
 name=re.sub('[^a-z0-9_]+','_',name.lower()).strip('_')
 if name in taken:name += '_'+old.split('_')[-1]
 taken.add(name);names[old]={'name':name,'evidence':evidence}
 if comment:names[old]['comment']=comment

def slug(body):
 # Alphabetic words only. Never include digit sequences in names.
 body=re.sub(r'\\[0-7]{1,3}|\\.|%[-+0-9.]*[a-zA-Z]',' ',body)
 return '_'.join(re.findall('[a-zA-Z]{2,}',body.lower())[:7])[:48].strip('_')

defs={}
for f in ['D03.C','D04.C']:
 for it in split(texts[f]):
  if it[0]=='decl' and '=' in it[1]:
   head,body=it[1].split('=',1); m=re.search(r'\b(d\d\d_[0-9a-f]{4})\b(?:\[[^]]*\])?\s*$',head)
   if m: defs[m[1]]=(head,body)
for old,(h,b) in defs.items():
 if b.lstrip().startswith('"'):
  s=slug(b)
  put(old,'wilderlands_text_'+(s or 'empty')+'_'+old[4:],'string initializer; alphabetic text only')
explicit={'0000':'module_descriptor','003d':'indefinite_item_name_buffer','005b':'indefinite_text_buffer','0083':'possessive_item_name_buffer','00a1':'empty_command_text','00a2':'command_scratch_buffer','00c9':'command_dispatch_table','0df3':'command_dispatch_count','0df5':'monster_catalog_header','0e09':'monster_catalog','1451':'monster_catalog_end','1453':'monster_catalog_tail','14dd':'item_catalog','17ad':'item_catalog_extension','1a5f':'item_catalog_tail','1a7d':'player_iteration_cursor','1ac5':'world_tick_counter','1ac7':'message_catalog','1acb':'player_database','1acf':'world_event_counter','1ad1':'world_event_phase','1ad3':'world_tick_phase','1ad5':'world_tick_count','1ad7':'module_number','1ad9':'target_player','1add':'current_player','1ae1':'online_players','219b':'experience_scale'}
for off,name in explicit.items():
 old='d03_'+off
 if old not in names:put(old,'wilderlands_'+name,'catalog layout and runtime use')
for old,(h,b) in defs.items():
 if old in names:continue
 if old.startswith('d04_') and 'struct ' in h:
  first=re.search(r'\bd\d\d_[0-9a-f]{4}\b',b)
  label=names.get(first[0],{}).get('name','wilderlands_locations') if first else 'wilderlands_locations'
  put(old,'location_catalog_'+label.removeprefix('wilderlands_text_'),'location record layout; first location label')
 else:
  put(old,'wilderlands_location_storage_'+old[4:],'location record fragment or zero storage')
# Dispatch table links command text to its handlers.
handlers=defaultdict(list)
for text,fn in re.findall(r'\{(d03_\w+), (wld_02_\w+), \d+\}',defs['d03_00c9'][1]):
 label=names[text]['name'].removeprefix('wilderlands_text_').rsplit('_',1)[0]
 if label not in handlers[fn]:handlers[fn].append(label)
for fn,labels in handlers.items():
 label=next((x for x in labels if len(x)>2),labels[0])
 if len(labels)>25:label='direction'
 put(fn,'command_'+label,'command dispatch table','Handle the '+label.replace('_',' ')+' command.')
# Item and location callback names come from the corresponding catalog entry.
for old,(head,body) in defs.items():
 if 'struct ' not in head or old=='d03_00c9':continue
 for m in re.finditer(r'\{?\s*(d\d\d_\w+),\s*\d+,\s*(wld_02_\w+)',body):
  text,fn=m.groups()
  if fn=='wld_02_9040':continue
  label=names[text]['name'].removeprefix('wilderlands_text_').rsplit('_',1)[0]
  put(fn,'visit_'+label,'catalog callback','Run the '+label.replace('_',' ')+' encounter.')
# Match generated struct tags to the object whose layout was inferred.
for old in sorted(set(PLACEHOLDER.findall(alltext))):
 if old in names:continue
 m=re.fullmatch(r'd(\d\d)_([0-9a-f]{4})(.*)',old)
 if m and 'd'+m[1]+'_'+m[2] in names:
  base=names['d'+m[1]+'_'+m[2]]['name'];put(old,base+('_record' if m[3] in ('_row','_t') else m[3]),'same-address type or storage alias')
 elif old.endswith('_module'):put(old,'wilderlands_module_record','SDK module layout')
 elif old.endswith('_Command'):put(old,'wilderlands_command_record','command dispatcher record layout')
 else:raise ValueError(old)
functions=json.loads((HERE/'FUNCTIONS.JSON').read_text())
# Reviewed runtime helpers supplement the catalog-derived names.
for off,name in json.loads((HERE/'function_names.json').read_text()).items():
 old='wld_02_'+off
 if old in names:
  taken.discard(names[old]['name']);del names[old]
 put(old,name,'runtime operations and catalog consumers',name.replace('_',' ').capitalize()+'.')
# Preserve the historical constant-false loop and repeated state comparison explicitly.
names['wld_02_19ea']['comment'] += ' The constant-false loop preserves the compiler cleanup boundary (sic).'
names['wld_02_00bf']['comment'] += ' The repeated state test follows the original (sic).'
# Recover type-view names from the canonical address names too.
for old in sorted(set(re.findall(r'\b(?:wld_0[234]_[0-9a-f]{4}|abs_03_[0-9a-f]{4})(?:_[b-z])?__p\w+\b',alltext))):
 match=re.match(r'(?:wld|abs)_0([234])_([0-9a-f]{4})(.*)',old)
 base=('wld_02_' if match[1]=='2' else 'd0'+match[1]+'_')+match[2]
 if base in names:put(old,names[base]['name']+match[3], 'typed address view of '+base)
# Record baseline counts without storing any initializer data.
(HERE/'baseline-counts.json').write_text(json.dumps({f:{'occurrences':len(PLACEHOLDER.findall(t)),'unique':len(set(PLACEHOLDER.findall(t)))} for f,t in texts.items()},indent=2)+'\n')
assert all(k in names for k in functions)
(HERE/'names.json').write_text(json.dumps(names,indent=2)+'\n')
print('final mapped symbols',len(names),'functions',len(functions))
# BCC 3.1 distinguishes only the first 32 identifier characters. Keep every
# name, including shard-local typedef views, within 30 and check uniqueness.
used=set()
for old,row in names.items():
 name=row['name'].replace('wilderlands_text_','text_').replace('wilderlands_','wld_').replace('location_catalog_','rooms_')
 if len(name)>30:
  suffix=re.sub(r'^(?:wld_|abs_|d)', '',old)
  suffix=suffix.replace('__','_')
  name=name[:30-len(suffix)-1].rstrip('_')+'_'+suffix
 base=name;n=2
 while name in used:
  name=base[:26]+'_'+str(n);n+=1
 used.add(name);row['name']=name
assert len({v['name'][:31] for v in names.values()})==len(names)
(HERE/'names.json').write_text(json.dumps(names,indent=2)+'\n')
print('mapped symbols', len(names), 'functions', len(functions))
