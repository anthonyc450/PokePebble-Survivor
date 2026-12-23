"""Match a built Time 2 installer against the resources that were tested."""
import hashlib,json,sys,zipfile
from pathlib import Path

root=Path(__file__).resolve().parents[1]
def check(path):
    package=json.loads((root/'package.json').read_text(encoding='utf-8-sig'))
    config=package['pebble']
    with zipfile.ZipFile(path) as app:
        assert app.testzip() is None
        info=json.loads(app.read('appinfo.json'))
        assert info['versionLabel']==package['version']
        assert info['uuid']==config['uuid']
        code=app.read('emery/pebble-app.bin')
        resources=app.read('emery/app_resources.pbpack')
        print(info['shortName'],info['versionLabel'],info['uuid'])
        for name in ('Heat Wave','Leaf Storm','Hydro Pump','Thunderbolt',
                     'Venoshock','Metal Burst','Avalanche','Phantom Force',
                     'Tailwind','Electroweb','Knock Off','Attack Order',
                     'Rollout','Circle Throw','Charm','Scale Shot'):
            assert name.encode()+b'\0' in code,name
        for asset in config['resources']['media']:
            blob=(root/'resources'/asset['file']).read_bytes()
            if asset.get('menuIcon'):
                assert blob[:8]==b'\x89PNG\r\n\x1a\n'
                assert blob[16:24]==(25).to_bytes(4,'big')*2
                assert any(item.get('menuIcon') for item in info['resources']['media'])
                continue
            for target in config['targetPlatforms']:
                data=app.read(target+'/app_resources.pbpack')
                assert len(data)<(128 if target=='aplite' else 256)*1024
                expected=target in asset.get('targetPlatforms',config['targetPlatforms'])
                assert blob and (blob in data)==expected,(target,asset['file'])
            print(asset['file'],len(blob),hashlib.sha256(blob).hexdigest())
        assert len(resources)<256*1024
        print('Time 2 code',len(code),'resources',len(resources))
    print('Installer SHA-256',hashlib.sha256(path.read_bytes()).hexdigest())

if __name__=='__main__':check(Path(sys.argv[1]))
