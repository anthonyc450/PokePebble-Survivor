"""Stage a test-only Emery build in a fresh folder. No game source edits."""
import json,shutil,sys,subprocess,os
from pathlib import Path
root=Path(__file__).resolve().parents[1]
out=Path(sys.argv[1]).resolve()
tmp=out/'bench'
tmp.mkdir(parents=True)
for d in ['src','resources']:shutil.copytree(root/d,tmp/d)
shutil.copyfile(root/'wscript',tmp/'wscript')
app=json.loads((root/'package.json').read_text())
app['pebble'].update(uuid='6209ad95-2262-46bd-8617-5d430b3dd88e',displayName='Emery Bench',targetPlatforms=['emery'])
(tmp/'package.json').write_text(json.dumps(app))
c=tmp/'src/c/reefguard.c'
src=c.read_text()
def replace(a,b):
 global src
 assert src.count(a)==1,a
 src=src.replace(a,b)
replace('#include "feedback.h"',r'''static int qa_snd,qa_v1,qa_v2;
static void before_step(void);
static void after_step(void);
static void qa_vibe(VibePattern p){
 if(p.num_segments==1)qa_v1++;else if(p.num_segments==3)qa_v2++;
 vibes_enqueue_custom_pattern(p);
}
#define vibes_enqueue_custom_pattern qa_vibe
#define speaker_play_notes(a,b,c) (++qa_snd,speaker_play_notes(a,b,c))
#include "feedback.h"''')
replace('static void step(void *ctx){','static void step(void *ctx){\n before_step();')
replace('if(g.mode==RUN)timer=app_timer_register(100,step,NULL);\n}\nstatic void press','if(g.mode==RUN)timer=app_timer_register(100,step,NULL);\n after_step();\n}\nstatic void press')
replace('int main(void){',(root/'qa/emery_stress.h').read_text()+'\nint main(void){')
replace('layer_set_update_proc(layer,draw);','layer_set_update_proc(layer,stress_draw);')
replace(' app_event_loop();',' app_timer_register(1700,stress_start,NULL);\n app_event_loop();')
if len(sys.argv)>2:
 from emery_variants import variant
 src=variant(sys.argv[2],tmp,src)
c.write_text(src)
pebble=Path.home()/'.local/bin/pebble'
with (out/'build.log').open('w') as f:
 p=subprocess.run([pebble,'build'],cwd=tmp,stdout=f,stderr=subprocess.STDOUT)
print('\n'.join((out/'build.log').read_text().splitlines()[-18:]),flush=True)
p.check_returncode()
shutil.copyfile(tmp/'build/bench.pbw',out/'bench.pbw')
