"""Content-based cache for compiler objects and their full dependency files."""
import hashlib
import json
import os
from pathlib import Path
import re


def dependencies(text):
    if not text.startswith('target:'):
        raise ValueError('Unexpected dependency target')
    body = re.sub(r'\\\r?\n', ' ', text[len('target:'):])
    return [Path(token.replace('\\ ', ' ').replace('\\#', '#').replace('$$', '$'))
            for token in re.findall(r'(?:\\[ #]|[^\s])+', body)]


def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def fingerprint(paths):
    return {str(path): digest(path) for path in paths}


def include_tree(paths):
    """Detect newly added or removed headers that can change include resolution."""
    result = hashlib.sha256()
    for root in paths:
        result.update(str(root).encode('utf-8') + b'\0')
        for directory, dirs, files in os.walk(root):
            dirs.sort()
            for name in sorted(files):
                result.update(os.path.relpath(os.path.join(directory, name), root).encode('utf-8') + b'\0')
    return result.hexdigest()


def valid(receipt, command, obj):
    try:
        data = json.loads(Path(receipt).read_text())
        return (data['command'] == command and data['object'] == digest(obj)
                and data['dependencies'] == fingerprint(map(Path, data['dependencies'])))
    except (OSError, ValueError, KeyError):
        return False


def record(receipt, command, obj, depfile):
    paths = dependencies(Path(depfile).read_text())
    if not paths:
        raise ValueError('Compiler returned an empty dependency list')
    Path(receipt).write_text(json.dumps({'command': command, 'object': digest(obj),
                                        'dependencies': fingerprint(paths)}, indent=2) + '\n')
