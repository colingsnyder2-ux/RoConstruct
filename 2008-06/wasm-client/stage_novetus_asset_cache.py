"""Add locally available numeric Novetus assets to the server's fallback cache.

Existing cache entries are preserved. The same source index is used when place
assets are staged during a browser build; this also covers runtime asset IDs and
maps added after that build.
"""
import os
import shutil
import tempfile
from pathlib import Path

from stage_place_assets import index_sources

ROOT = Path(__file__).resolve().parents[3]
CACHE = ROOT / 'work/wasm-client/asset-cache'


def main():
    CACHE.mkdir(parents=True, exist_ok=True)
    sources = index_sources()
    copied = existing = failed = 0
    for asset_id, name in sources.items():
        if not asset_id.isascii() or not asset_id.isdigit():
            continue
        target = CACHE / asset_id
        temp_name = None
        try:
            if target.is_file():
                existing += 1
                continue
            # Publish complete files atomically without replacing a cache entry
            # another process created while this copy was in progress.
            with tempfile.NamedTemporaryFile(dir=CACHE, prefix='.novetus-', delete=False) as out:
                temp_name = out.name
                with open(name, 'rb') as src:
                    shutil.copyfileobj(src, out)
            os.link(temp_name, target)
            copied += 1
        except FileExistsError:
            existing += 1
        except OSError as exc:
            failed += 1
            print(f'Could not stage asset {asset_id}: {exc}', flush=True)
        finally:
            if temp_name:
                Path(temp_name).unlink(missing_ok=True)
    print(f'Novetus asset cache: {copied} copied, {existing} already present, {failed} failed.')
    return 1 if failed else 0


if __name__ == '__main__':
    raise SystemExit(main())
