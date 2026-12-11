"""Derive native-class source roster from current native linker response."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
WASM = Path(__file__).resolve().parent
RESPONSE = ROOT / 'out/one-build/link/dev-exactness-minimal-gyro-add.native-link.rsp'
NATIVE = ROOT / 'rebuild/2008-06/native-classes'
OUTPUT = WASM / 'native-class-roster-current.json'


def main():
    object_paths = [line.strip().strip('"').replace('\\', '/')
                    for line in RESPONSE.read_text(errors='replace').splitlines()
                    if '.obj' in line.lower()]
    source_names = sorted(path.name for path in NATIVE.glob('*.cpp'))
    mapped = set()
    for object_path in object_paths:
        stem = Path(object_path).stem
        matches = [name for name in source_names if stem.endswith('_' + name)]
        if matches:
            mapped.add(max(matches, key=len))
    if not mapped:
        raise SystemExit('native linker response did not map to native-class sources')
    result = {
        'response': str(RESPONSE.relative_to(ROOT)).replace('\\', '/'),
        'source_root': 'rebuild/2008-06/native-classes',
        'object_count': len(object_paths),
        'source_count': len(mapped),
        'mapping': 'object basename ends with native-class source filename; layout excluded',
        'sources': sorted(mapped),
    }
    OUTPUT.write_text(json.dumps(result, indent=2) + '\n')
    print(f"objects={result['object_count']} native-class sources={result['source_count']} roster={OUTPUT}")


if __name__ == '__main__':
    main()
