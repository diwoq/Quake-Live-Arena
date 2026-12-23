"""Assemble a GitHub draft in CI, then verify and sign its contents locally."""
import argparse
import hashlib
from html import escape
import json
import os
from pathlib import Path
import shutil

from package import build, pack, read_archive

targets = ["windows-x86_64", "windows-arm64", "linux-x86_64", "linux-arm64"]


def whatsnew_items(version):
    path = Path(__file__).resolve().parents[2]/"WHATSNEW.md"
    heading = f"## {version}"
    items = []
    in_section = False
    for line in path.read_text(encoding="utf8").splitlines():
        if line.startswith("## "):
            if in_section:
                break
            in_section = line.strip() == heading
            continue
        if in_section and line.strip().startswith("- "):
            items.append(line.strip()[2:].strip())
    if not items:
        raise ValueError(f"WHATSNEW.md has no notes for {version}")
    return items


def checksum(file):
    return hashlib.sha256(file.read_bytes()).hexdigest()


def reuse_inputs(previous, source, public, serial):
    """Reconstruct inputs from a signed release, discarding the old resources."""
    from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PublicKey
    raw = (previous/"manifest.json").read_bytes()
    Ed25519PublicKey.from_public_bytes(bytes.fromhex(public)).verify(
        (previous/"manifest.json.sig").read_bytes(), raw)
    old = json.loads(raw)
    if old["schema"] != 2 or old["serial"] >= serial:
        raise ValueError("Expected an earlier schema 2 release")
    inputs = []
    for target in targets:
        win = target.startswith("windows")
        label = target.replace("x86_64", "x64")
        archive = previous/("qla-"+label+(".zip" if win else ".tar.gz"))
        manual = read_archive(archive)
        launcher = previous/("qla-launcher-"+label+(".exe" if win else ""))
        parts = old["platforms"][target]
        verified = {}
        for component in ("engine", "vm", "renderers", "dependencies", "launcher"):
            for name, info in parts[component]["files"].items():
                data = launcher.read_bytes() if component=="launcher" else manual[name]
                if hashlib.sha256(data).hexdigest() != info["sha256"]:
                    raise ValueError("Invalid previous file: "+name)
                if component!="launcher":
                    verified[name] = data
        for extra in ("COPYING.txt", "README.txt", "q3a/Copy pak0-pak8 here.txt"):
            if extra in manual:
                verified[extra] = manual[extra]
        path = source/f"verified-{target}.zip"
        path.write_bytes(pack(verified))
        inputs.append((target,path,launcher))
    return inputs


def prepare(source, out, version, serial, repo, previous=None):
    inputs = []
    for target in targets:
        win = target.startswith("windows")
        archive = source / ("qla-" + version + "-" + target + (".zip" if win else ".tar.gz"))
        launcher = source / ("qla-launcher-" + target + (".exe" if win else ""))
        inputs.append((target, archive, launcher))
    if previous:
        inputs = reuse_inputs(previous, source, os.environ["QLA_PUBLIC_KEY"], serial)
    # Use one checkout for the shared PK3, independent of OS checkout line endings.
    content = Path(__file__).resolve().parents[2]/"content"/"pak01"
    resources = out.parent/"shared.pk3"
    resources.write_bytes(pack({p.relative_to(content).as_posix():p.read_bytes()
                                for p in content.rglob("*") if p.is_file()}))
    manifest = build(version, serial, inputs, out, None, resources, reuse_vm=bool(previous))
    if previous:
        old = json.loads((previous/"manifest.json").read_bytes())
        for target in targets:
            for part in ("engine", "vm", "renderers", "dependencies", "launcher"):
                if old["platforms"][target][part]["files"] != manifest["platforms"][target][part]["files"]:
                    raise ValueError("Resource-only release changed "+part)
    for arch in ("x86_64", "arm64"):
        shutil.copyfile(source/f"qla-{version}-macos-{arch}.zip",
                        out/f"qla-macos-{arch.replace('x86_64', 'x64')}.zip")
    write_release_notes(out, version, repo, manifest)


def write_release_notes(out, version, repo, manifest):
    prefix = f"https://github.com/{repo}/releases/download/v{version}/"
    revision = os.getenv("GITHUB_SHA") or f"v{version}"
    docs = f"https://raw.githubusercontent.com/{repo}/{revision}/docs"
    guide = f"https://github.com/{repo}/blob/{revision}/docs/Documentation.md#installation"
    launcher = "https://github.com/diwoq/QLA-Launcher/releases/latest/download/"

    def link(label, name):
        if not (out/name).is_file():
            raise ValueError(name)
        return f'<a href="{prefix}{name}">{label}</a>'

    def button(system, name):
        image = f"launcher-{system.lower()}-split-en.svg"
        if not (Path(__file__).resolve().parents[2]/"docs/release"/image).is_file():
            raise ValueError(f"Missing launcher artwork for {system}")
        return (f'<a href="{launcher}{name}">'
                f'<img src="{docs}/release/{image}" width="187" alt="Launcher · {system} x64"></a>')

    archives = []
    for system, ext in [("Windows", "zip"), ("Linux", "tar.gz"), ("macOS", "zip")]:
        x64, arm = ("Intel", "Apple Silicon") if system == "macOS" else ("x64", "ARM64")
        base = f"qla-{system.lower()}"
        archives.append(f'<strong>{system}</strong>{"&nbsp;" * (10-len(system))}'
                        f'{link(x64, base+"-x64."+ext)}{"&nbsp;" * (7-len(x64))}'
                        f'{link(arm, base+"-arm64."+ext)}{"&nbsp;" * (13-len(arm))}')

    components = []
    for target, parts in manifest["platforms"].items():
        system, arch = target.split("-")
        arch = "x64" if arch == "x86_64" else "ARM64"
        links = [link(label, parts[name]["asset"]) for name, label in
                 [("engine", "Engine"), ("vm", "VM"), ("renderers", "Renderers"),
                  ("dependencies", "SDL3")]]
        components.append(f'{system.title()}{"&nbsp;" * (10-len(system))}'
                          f'{arch}{"&nbsp;" * (8-len(arch))}{" · ".join(links)}')

    whatsnew = "\n".join(f"- {escape(item)}" for item in whatsnew_items(version))
    notes = f"""<h1 align="center"><picture><source media="(prefers-color-scheme: dark)" srcset="{docs}/qla-logo.png"><img src="{docs}/qla-logo-dark.png" width="44" align="absmiddle" alt=""></picture> Quake Live Arena</h1>

<div align="center">
<details>
<summary>What's new</summary>

{whatsnew}

</details>
</div>

<p align="center">
  {button("Windows", "qla-launcher-win64.zip")}{button("Linux", "qla-launcher-linux-x64.tar.gz")}<br>
  <sub>ARM64　<a href="{launcher}qla-launcher-win-arm64.zip">Windows</a>　·　<a href="{launcher}qla-launcher-linux-arm64.tar.gz">Linux</a></sub>
</p>

<div align="center">
<details>
<summary>Download without the launcher</summary>

<p align="center"><samp>
{"<br>".join(archives)}
</samp></p>

<p align="center"><a href="{guide}">How to install the archive</a></p>
</details>

<details>
<summary>Individual components</summary>

<p align="center">Shared resources · {link("pak01.pk3", "pak01.pk3")}</p>

<p align="center"><samp>
{"<br>".join(components)}
</samp></p>
</details>
</div>

---

<p align="center"><a href="{prefix}SHA256SUMS.txt">SHA-256 checksums</a></p>
"""
    (out.parent/"release-notes.md").write_text(notes, encoding="utf8")


def sign_prepared(version, folder, public, unlock):
    folder = Path(folder).resolve(strict=True)
    names = {p.name for p in folder.iterdir()} - {"manifest.json.sig", "SHA256SUMS.txt"}
    checks = "".join(f"{checksum(folder / name)}  {name}\n" for name in sorted(names))
    return finalize(version, folder, public, hashlib.sha256(checks.encode()).hexdigest(), unlock)


def finalize(version, folder, public, digest, unlock):
    folder = folder.resolve(strict=True)
    if any(not p.is_file() or p.is_symlink() for p in folder.iterdir()):
        raise ValueError("Select the extracted draft folder containing only release files")
    names = {p.name for p in folder.iterdir()} - {"manifest.json.sig", "SHA256SUMS.txt"}
    checks = "".join(f"{checksum(folder/n)}  {n}\n" for n in sorted(names))
    if hashlib.sha256(checks.encode()).hexdigest() != digest:
        raise ValueError("Draft differs from reviewed CI output")
    raw = (folder/"manifest.json").read_bytes()
    manifest = json.loads(raw)
    if manifest["version"] != version or manifest["schema"] != 2 or set(manifest["platforms"]) != set(targets):
        raise ValueError("Unexpected release")
    expected = {"manifest.json", "qla-launcher-win64.zip", "qla-macos-x64.zip", "qla-macos-arm64.zip"}
    for target, parts in manifest["platforms"].items():
        if set(parts) != {"engine","renderers","dependencies","vm","launcher","assets"}:
            raise ValueError("Incomplete release")
        label = target.replace("x86_64", "x64")
        name = "qla-"+label+(".zip" if target.startswith("windows") else ".tar.gz")
        expected.add(name)
        manual = read_archive(folder/name)
        if set(manual) - {"COPYING.txt","README.txt","q3a/Copy pak0-pak8 here.txt"} != {
                n for part, item in parts.items() if part != "launcher" for n in item["files"]}:
            raise ValueError(name)
        for part, item in parts.items():
            asset = item["asset"]
            if asset not in names or Path(asset).name != asset or checksum(folder/asset) != item["sha256"]:
                raise ValueError(asset)
            if part == "launcher" and public.encode() not in (folder/asset).read_bytes():
                raise ValueError("Wrong public key embedded in "+asset)
            expected.add(asset)
            for path, meta in item["files"].items():
                data = (folder/asset).read_bytes() if part == "launcher" else manual[path]
                if hashlib.sha256(data).hexdigest() != meta["sha256"]:
                    raise ValueError(path)
    win = manifest["platforms"]["windows-x86_64"]["launcher"]["asset"]
    if read_archive(folder/"qla-launcher-win64.zip") != {"qla-launcher.exe": (folder/win).read_bytes()}:
        raise ValueError("Launcher ZIP mismatch")
    if names != expected:
        raise ValueError("Unexpected draft assets")
    key = unlock()
    if key.public_key().public_bytes_raw().hex() != public:
        raise ValueError("Signing key does not match the release public key")
    signature = key.sign(raw)
    key.public_key().verify(signature,raw)
    sig = folder/"manifest.json.sig"
    sums = folder/"SHA256SUMS.txt"
    if sig.exists() or sums.exists():
        raise ValueError("Signature or checksums already exist. Use a fresh draft folder.")
    with sig.open("xb") as file:
        file.write(signature)
    with sums.open("x", encoding="ascii", newline="\n") as file:
        file.write(checks+f"{checksum(sig)}  {sig.name}\n")
    return sig, sums


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", required=True)
    parser.add_argument("--repo", required=True)
    sub = parser.add_subparsers(dest="action", required=True)
    ci = sub.add_parser("prepare")
    ci.add_argument("--previous", type=Path)
    ci.add_argument("--source", type=Path, required=True)
    ci.add_argument("--out", type=Path, required=True)
    ci.add_argument("--serial", type=int, required=True)
    args = parser.parse_args()
    prepare(args.source, args.out, args.version, args.serial, args.repo, args.previous)
