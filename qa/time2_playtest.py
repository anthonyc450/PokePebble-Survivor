"""Build the separate Time 2 playtest installer. Run from the project root."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import zipfile

root = Path.cwd()
out = Path(sys.argv[1]).resolve()
out.mkdir(exist_ok=True, parents=True)
test_id = '27ece4d5-02df-4326-83b7-b717d3d9d420'
package = json.loads((root/'package.json').read_text())
assert test_id != package['pebble']['uuid']
package['name'] = 'pps-physical-test'
package['pebble'].update(uuid=test_id, displayName='PPS 4.2 Test', targetPlatforms=['emery'])

with tempfile.TemporaryDirectory(prefix='playable-') as tmp:
    app = Path(tmp)/'play42'
    app.mkdir()
    for tree in ('src', 'resources', 'qa'):
        shutil.copytree(root/tree, app/tree)
    shutil.copyfile(root/'wscript', app/'wscript')
    (app/'package.json').write_text(json.dumps(package))
    title = app/'src/c/reefguard.c'
    source = title.read_text()
    assert source.count('label(c,"PokePebble",') == 1
    title.write_text(source.replace('label(c,"PokePebble",','label(c,"PokePebble 4.2",'))
    with (out/'playable-build.log').open('w') as log:
        subprocess.run(['pebble', 'build'], cwd=app, stdout=log, stderr=subprocess.STDOUT, check=True)
    pbw = app/'build/play42.pbw'
    with (out/'playable-check.log').open('w') as log:
        subprocess.run([sys.executable, 'qa/check_bundle.py', pbw], cwd=app, stdout=log, check=True)
    with zipfile.ZipFile(root/'PokePebble-Survivor-4.1.0.pbw') as old, zipfile.ZipFile(pbw) as new:
        assert json.loads(new.read('appinfo.json'))['uuid'] == test_id
        assert new.read('emery/app_resources.pbpack') == old.read('emery/app_resources.pbpack')
    shutil.copyfile(pbw, out/'PPS-Time2-4.2-balanced.pbw')
print((out/'playable-check.log').read_text().splitlines()[-1])
