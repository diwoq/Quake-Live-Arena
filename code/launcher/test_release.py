"""Exercise draft assembly and signing without network access or production keys."""
import hashlib
import json
from pathlib import Path
import shutil
import tempfile
from unittest.mock import patch

from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PrivateKey
from package import pack, read_archive
from release import prepare, finalize, targets, whatsnew_items

key = Ed25519PrivateKey.generate()
public = key.public_key().public_bytes_raw().hex()
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    out = root/"release"
    for target in targets:
        system, arch = target.split("-")
        windows = system == "windows"
        suffix = ".exe" if windows else "."+arch
        names = ["qla"+suffix, "qla-vulkan"+suffix, "SDL3.dll" if windows else "libSDL3.so.0"]
        names += ["qla-"+r+arch+(".dll" if windows else ".so") for r in ("opengl1","opengl2","vulkan")]
        files = {n:n.encode() for n in names}
        files["baseqz/qla/iobin.pk3"] = pack({"ui":target.encode()})
        files["baseqz/qla/pak01.pk3"] = pack({"test":b"assets"})
        if windows:
            (root/f"qla-1-{target}.zip").write_bytes(pack(files))
        else:
            import tarfile
            import io
            with tarfile.open(root/f"qla-1-{target}.tar.gz","w:gz") as archive:
                for n, data in files.items():
                    info = tarfile.TarInfo(n)
                    info.size = len(data)
                    archive.addfile(info, io.BytesIO(data))
        (root/f"qla-1-macos-{arch}.zip").write_bytes(pack({"app":b"app"}))
    assert whatsnew_items("0.0.1-alpha-12")[0] == "Restored +wstats"
    try:
        whatsnew_items("missing-version")
        raise AssertionError("Missing WHATSNEW section accepted")
    except ValueError:
        pass
    with patch("release.whatsnew_items", return_value=["Test note"]):
        prepare(root,out,"1",9,"test/QLA")
    notes = (root/"release-notes.md").read_text(encoding="utf8")
    header, whatsnew, archives, components = notes.split("<details>")
    assert "Quake Live Arena" in header and "qla-logo-dark.png" in header
    assert "Play on Quake III Arena servers" not in header
    assert "<summary>What's new</summary>" in whatsnew and "- Test note" in whatsnew
    assert "<details open" not in notes
    assert header.index("Quake Live Arena") < notes.index("<summary>What's new</summary>")
    assert notes.index("</details>") < notes.index('width="187"')
    assert whatsnew.count('width="187"') == 2 and '</a><a href="https://github.com/diwoq/QLA-Launcher/' in whatsnew
    assert "launcher-windows-split-en.svg" in whatsnew and "launcher-linux-split-en.svg" in whatsnew
    assert "<img " not in archives + components
    assert "<summary>Download without the launcher</summary>" in archives
    assert "Apple Silicon" in archives and "Documentation.md#installation" in archives
    assert "<summary>Individual components</summary>" in components
    assert "pak01.pk3" in components and components.count(">Engine</a>") == len(targets)
    assert components.index("</details>") < components.index("SHA256SUMS.txt")
    assert "https://github.com/diwoq/QLA-Launcher/releases/latest/download/qla-launcher-win64.zip" in notes
    assert "https://github.com/diwoq/QLA-Launcher/releases/latest/download/qla-launcher-win-arm64.zip" in notes
    for arch in ("x64", "arm64"):
        assert f"https://github.com/diwoq/QLA-Launcher/releases/latest/download/qla-launcher-linux-{arch}.tar.gz" in notes
    manifest = json.loads((out/"manifest.json").read_bytes())
    for parts in manifest["platforms"].values():
        assert "launcher" not in parts
    assert not any(asset.name.startswith("qla-launcher-") for asset in out.iterdir())
    for asset in out.iterdir():
        if asset.name != "manifest.json":
            assert f"/releases/download/v1/{asset.name}" in notes, asset.name
    checks = "".join(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}\n"
                     for p in sorted(out.iterdir(),key=lambda p:p.name))
    digest = hashlib.sha256(checks.encode()).hexdigest()
    from signing import create, decrypt, public_hex
    import os
    password = os.urandom(24).hex().encode()
    directory = root/"signing"
    temporary = create(directory,password)
    encrypted = (directory/"private.qla.enc").read_bytes()
    assert public_hex(temporary) == public_hex(decrypt(encrypted,password))
    for payload, secret in [(encrypted,b"wrong"), (encrypted[:-1]+bytes([encrypted[-1]^1]),password)]:
        try:
            decrypt(payload,secret)
            raise AssertionError("Invalid key accepted")
        except ValueError:
            pass
    try:
        finalize("1",out,public,"0"*64,lambda: None)
        raise AssertionError("Wrong digest accepted")
    except ValueError as exc:
        assert "differs" in str(exc)
    copied = root/"signed-by-ci"
    shutil.copytree(out, copied)
    from release import sign_prepared
    ci_sig, ci_sums = sign_prepared("1", copied, public, lambda: key)
    key.public_key().verify(ci_sig.read_bytes(), (copied/"manifest.json").read_bytes())
    assert "manifest.json.sig" in ci_sums.read_text()
    sig, sums = finalize("1",out,public,digest,lambda:key)
    key.public_key().verify(sig.read_bytes(),(out/"manifest.json").read_bytes())
    assert "manifest.json.sig" in sums.read_text()
    for arch in ("x86_64","arm64"):
        shutil.copy(root/f"qla-1-macos-{arch}.zip",root/f"qla-2-macos-{arch}.zip")
    with patch.dict("os.environ",QLA_PUBLIC_KEY=public), patch("release.whatsnew_items", return_value=["Test note"]):
        prepare(root,root/"next","2",10,"test/QLA",out)
        assert json.loads((root/"next/manifest.json").read_bytes())["platforms"]==json.loads((out/"manifest.json").read_bytes())["platforms"]
    print("PASS: verified binary reuse, six manual archives, shared resources, four component sets, draft verification, local signature, encrypted key roundtrip and tamper rejection")
