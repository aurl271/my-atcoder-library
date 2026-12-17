"""lib/ の各 .cpp で「// snippet: 略称 説明」より下の行を VS Code 用に登録する。"""

import argparse
import json
import re
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT.parent / ".vscode" / "atcoder.code-snippets"
MARKER = "// snippet: "


def run_test(path):
    test = ROOT / "tests" / path.relative_to(ROOT / "lib")
    if not test.is_file():
        print(f"{path.name} のテストはありません")
        return
    with TemporaryDirectory() as tmp:
        exe = Path(tmp) / "test"
        subprocess.run(["g++", "-std=gnu++17", "-D_GLIBCXX_ASSERTIONS", test, "-o", exe], check=True)
        subprocess.run([exe], check=True)


def expand(path, sources, seen):
    """lib 内の依存先のスニペットを先に展開し、a.cpp は含めない。"""
    seen.add(path)
    dependencies, code = sources[path]
    for dep in dependencies:
        if dep in sources and dep not in seen:
            yield from expand(dep, sources, seen)
    yield code


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--test", action="store_true", help="更新前に対応する tests/*.cpp を実行")
    args = parser.parse_args()
    entries = {}
    sources = {}
    for path in sorted((ROOT / "lib").rglob("*.cpp")):
        lines = path.read_text(encoding="utf-8").splitlines()
        for i, line in enumerate(lines):
            if not line.startswith(MARKER):
                continue
            prefix, description = line[len(MARKER):].split(maxsplit=1)
            if prefix in entries:
                raise ValueError(f"{path} で略称 {prefix} が重複しています")
            entries[prefix] = (path, description)
            includes = re.findall(r'^\s*#include\s*"([^"]+)"', "\n".join(lines[:i]), re.MULTILINE)
            dependencies = [(path.parent / name).resolve() for name in includes]
            sources[path] = (dependencies, "\n".join(lines[i + 1:]).strip("\n"))
            break

    # 依存先を単独のスニペットでも挿入したときの二重定義を防ぐ。
    shared = {dep for dependencies, _ in sources.values() for dep in dependencies}
    for prefix, (path, _) in entries.items():
        dependencies, code = sources[path]
        if path in shared and code.strip():
            guard = "CP_SNIPPET_" + re.sub(r"[^a-zA-Z0-9_]", "_", prefix)
            sources[path] = (dependencies, f"#ifndef {guard}\n#define {guard}\n{code}\n#endif")

    snippets = {}
    for prefix, (path, description) in entries.items():
        if not sources[path][1].strip():
            print(f"{path.name} は未実装です。入力欄だけを登録します")
            body = ["${0:// " + path.name + " に実装を書いてスニペットを再生成してください}"]
        else:
            if args.test:
                run_test(path)
            code = "\n\n".join(expand(path, sources, set()))
            body = code.replace("\\", "\\\\").replace("$", "\\$").splitlines()
        snippets[prefix] = {
            "scope": "cpp",
            "prefix": prefix,
            "description": description,
            "body": body,
        }

    OUTPUT.parent.mkdir(exist_ok=True)
    OUTPUT.write_text(json.dumps(snippets, ensure_ascii=False, indent=4) + "\n", encoding="utf-8")
    print(f"{len(snippets)} 件のスニペットを {OUTPUT} に出力しました")


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError:
        raise SystemExit("テストに失敗したためスニペットは更新していません")
