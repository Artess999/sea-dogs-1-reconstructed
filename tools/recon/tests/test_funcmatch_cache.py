import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import pytest

from funcmatch import cache, config

BASE = dict(
    module="touch",
    tool_version="funcmatch/test",
    ref_set="recovered",
    ref_image="a" * 64,
    our_image="b" * 64,
    ref_dump="c" * 64,
    our_dump="d" * 64,
    patch_sha="",
    accepted_sha="e" * 64,
    map_sha="f" * 64,
    objects="e" * 64,
    marker="d" * 64,
    ghidra="c" * 64,
    patch_dump="b" * 64,
)


def test_key_is_stable_and_depends_on_every_component():
    first = cache.cache_key(**BASE)
    assert cache.cache_key(**BASE) == first

    perturbations = {
        "module": "other",
        "tool_version": "funcmatch/other",
        "ref_set": "patch2019",
        "ref_image": "f" * 64,
        "our_image": "f" * 64,
        "ref_dump": "f" * 64,
        "our_dump": "f" * 64,
        "patch_sha": "a" * 63,
        "accepted_sha": "a" * 63,
        "map_sha": "a" * 63,
        "objects": "a" * 63,
        "marker": "a" * 63,
        "ghidra": "a" * 63,
        "patch_dump": "a" * 63,
    }
    for field, value in perturbations.items():
        changed = dict(BASE)
        changed[field] = value
        assert cache.cache_key(**changed) != first, field


def test_policy_fields_cover_every_config_constant():
    """A new verdict-affecting knob must be added to POLICY_FIELDS."""
    source = Path(config.__file__).read_text(encoding="utf-8")
    constants = {
        match.group(1)
        for match in re.finditer(r"^([A-Z][A-Z0-9_]*)\s*=", source, re.MULTILINE)
    }
    assert constants == set(cache.POLICY_FIELDS)


def test_policy_payload_follows_config(monkeypatch):
    payload = cache.policy_payload()
    assert set(payload) == set(cache.POLICY_FIELDS)
    monkeypatch.setattr(config, "STATIC_WITNESS", not config.STATIC_WITNESS)
    assert cache.policy_payload()["STATIC_WITNESS"] != payload["STATIC_WITNESS"]


def test_tool_code_digest_tracks_a_source_change(tmp_path, monkeypatch):
    package = tmp_path / "funcmatch"
    package.mkdir()
    source = package / "verdict.py"
    source.write_text("VALUE = 1\n", encoding="utf-8")
    (tmp_path / "funcmatch_cli.py").write_text("print('entry')\n", encoding="utf-8")

    monkeypatch.setattr(cache, "__file__", str(package / "cache.py"))
    monkeypatch.setattr(cache, "_tool_code", None, raising=False)
    first = cache.tool_code_digest()

    monkeypatch.setattr(cache, "_tool_code", None, raising=False)
    assert cache.tool_code_digest() == first

    source.write_text("VALUE = 2\n", encoding="utf-8")
    monkeypatch.setattr(cache, "_tool_code", None, raising=False)
    assert cache.tool_code_digest() != first


def test_dump_digest_tracks_metadata_content_and_derived_inventory(tmp_path):
    dump = tmp_path / "dump"
    (dump / "asm").mkdir(parents=True)
    (dump / "manifest.json").write_text('{"sha256": "x"}', encoding="utf-8")
    (dump / "procedures.json").write_text('[{"addr": "0x1"}]', encoding="utf-8")
    (dump / "asm" / "1000.asm").write_text("push eax\n", encoding="utf-8")
    first = cache.dump_digest(dump)
    assert first

    # Same size, different content: the metadata is hashed by content.
    (dump / "procedures.json").write_text('[{"addr": "0x2"}]', encoding="utf-8")
    assert cache.dump_digest(dump) != first

    before = cache.dump_digest(dump)
    (dump / "asm" / "1001.asm").write_text("ret\n", encoding="utf-8")
    assert cache.dump_digest(dump) != before

    before = cache.dump_digest(dump)
    (dump / "asm" / "1001.asm").write_text("ret\nnop\n", encoding="utf-8")
    assert cache.dump_digest(dump) != before

    assert cache.dump_digest(tmp_path / "missing") == ""


def test_lookup_is_a_miss_for_anything_unexpected(tmp_path):
    path = tmp_path / "touch.json"
    document = {"schema": cache.SCHEMA, "cache_key_v2": "K", "rows": [], "pairing": {}}
    cache.write_atomic(path, document)
    assert cache.lookup(path, "K") is not None
    assert cache.lookup(path, "other") is None
    assert cache.lookup(tmp_path / "absent.json", "K") is None

    bad = dict(document, schema=cache.SCHEMA + 1)
    path.write_text(json.dumps(bad), encoding="utf-8")
    assert cache.lookup(path, "K") is None

    path.write_text("{not json", encoding="utf-8")
    assert cache.lookup(path, "K") is None

    path.write_text(json.dumps({"schema": cache.SCHEMA, "cache_key_v2": "K",
                                "rows": "no", "pairing": {}}), encoding="utf-8")
    assert cache.lookup(path, "K") is None


def test_write_atomic_leaves_no_temporary_file(tmp_path):
    path = tmp_path / "cache" / "touch.json"
    cache.write_atomic(path, {"schema": cache.SCHEMA, "cache_key_v2": "K"})
    assert path.is_file()
    assert [item.name for item in path.parent.iterdir()] == ["touch.json"]
    assert json.loads(path.read_text(encoding="utf-8"))["cache_key_v2"] == "K"


def test_base_covers_every_cache_key_field():
    """A new key field must be added to BASE and to the perturbation table."""
    import inspect

    fields = set(inspect.signature(cache.cache_key).parameters)
    assert fields == set(BASE)
    perturbations = {
        "module": "other",
        "tool_version": "funcmatch/other",
        "ref_set": "patch2019",
        "ref_image": "a" * 63,
        "our_image": "a" * 63,
        "ref_dump": "a" * 63,
        "our_dump": "a" * 63,
        "patch_sha": "a" * 63,
        "accepted_sha": "a" * 63,
        "map_sha": "a" * 63,
        "objects": "a" * 63,
        "marker": "a" * 63,
        "ghidra": "a" * 63,
        "patch_dump": "a" * 63,
    }
    assert set(perturbations) == set(BASE)


def test_dump_digest_covers_every_metadata_file(tmp_path):
    """Every file the gate reads from the dump must move the digest."""
    dump = tmp_path / "dump"
    dump.mkdir()
    for name in cache.DUMP_METADATA:
        (dump / name).write_text("[]", encoding="utf-8")
    base = cache.dump_digest(dump)
    for name in cache.DUMP_METADATA:
        path = dump / name
        path.write_text("[1]", encoding="utf-8")
        assert cache.dump_digest(dump) != base, name
        path.write_text("[]", encoding="utf-8")
    assert cache.dump_digest(dump) == base
