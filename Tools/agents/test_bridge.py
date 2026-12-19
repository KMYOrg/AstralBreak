"""Local fixtures only. No editor, model calls, server launches or user configuration."""
import json
import subprocess
import sys
import tomllib

import pytest

import bridge


@pytest.fixture
def checkout(tmp_path, monkeypatch):
    monkeypatch.setenv("CODEX_HOME", str(tmp_path / "home"))
    root = (tmp_path / "work tree").resolve()
    (root / ".claude").mkdir(parents=True)
    for path in (bridge.PYTHON, "Tools/test.py"):
        file = root / path
        file.parent.mkdir(parents=True, exist_ok=True)
        file.touch()
    (root / ".mcp.json").write_text(json.dumps({"mcpServers": {
        "test": {"command": bridge.PYTHON, "args": ["Tools/test.py"]}}}))
    return root


def test_sync(checkout):
    target = checkout / ".codex/config.toml"
    assert not tomllib.loads(bridge.render(checkout))["mcp_servers"]["test"]["enabled"]
    local = checkout / ".claude/settings.local.json"
    local.write_text("{}")
    bridge.config(checkout, True)
    first = target.read_bytes()
    bridge.config(checkout, True)
    assert first == target.read_bytes()
    server = tomllib.loads(first.decode())["mcp_servers"]["test"]
    assert server["enabled"] and server["cwd"] == checkout.as_posix()
    local.write_text('{"disabledMcpjsonServers":["test"]}')
    with pytest.raises(ValueError, match="stale"):
        bridge.config(checkout, False)
    bridge.config(checkout, True)
    assert not tomllib.loads(target.read_text(encoding="utf8"))["mcp_servers"]["test"]["enabled"]
    target.write_bytes(first + b"# custom")
    with pytest.raises(ValueError, match="unmanaged"):
        bridge.config(checkout, True)
    assert target.read_bytes() == first + b"# custom"


@pytest.mark.parametrize("change", [{"env": {"API_KEY": "fixture"}}, {"args": ["../outside.py"]},
                                    {"args": ["-c.py"]}, {"args": ["Tools/../other.py"]},
                                    {"env": {"ANIMGRAPH_MCP_PORT": "65536"}},
                                    {"args": ["--token", "test.py"]}, {"command": "other"}])
def test_refuse(checkout, change):
    source = checkout / ".mcp.json"
    data = bridge.read_json(source)
    data["mcpServers"]["test"].update(change)
    source.write_text(json.dumps(data))
    with pytest.raises(ValueError):
        bridge.config(checkout, True)
    assert not (checkout / ".codex").exists()


def test_skills_conflict(checkout):
    write_skill(checkout / ".claude/skills", "example")
    (checkout / ".agents/skills").mkdir(parents=True)
    with pytest.raises(ValueError, match="conflicting"):
        bridge.skills(checkout, True)


def write_skill(base, name):
    folder = base / name
    folder.mkdir(parents=True)
    (folder / "SKILL.md").write_text(f"---\nname: {name}\ndescription: local test\n---\nReturn OK.\n")


def test_shared_skills(checkout):
    source = checkout / ".claude/skills"
    alias = checkout / ".agents/skills"
    write_skill(source, "from-claude")
    bridge.skills(checkout, True)
    write_skill(alias, "from-codex")
    for name in ("from-claude", "from-codex"):
        assert (source / name / "SKILL.md").samefile(alias / name / "SKILL.md")
    bridge.skills(checkout, False)
    (source / "incomplete").mkdir()
    with pytest.raises(ValueError, match="missing"):
        bridge.skills(checkout, False)


def test_global_collision(checkout):
    home = checkout.parent / "home"
    home.mkdir()
    (home / "config.toml").write_text("[mcp_servers.test]\n")
    with pytest.raises(ValueError, match="collision"):
        bridge.config(checkout, True)


def test_new_checkout_without_venv(checkout):
    other = checkout.parent / "second checkout"
    (other / ".claude").mkdir(parents=True)
    (other / ".mcp.json").write_bytes((checkout / ".mcp.json").read_bytes())
    (other / ".claude/settings.local.json").write_text("{}")
    (other / "Tools").mkdir()
    (other / "Tools/test.py").touch()
    bridge.config(other, True)
    server = tomllib.loads((other / ".codex/config.toml").read_text(encoding="utf8"))["mcp_servers"]["test"]
    assert not server["enabled"] and server["cwd"] == other.as_posix()
    assert server["command"] == (other / bridge.PYTHON).as_posix()


def test_blender_without_session(checkout):
    (checkout / ".claude/settings.local.json").write_text("{}")
    source = checkout / ".mcp.json"
    item = bridge.read_json(source)["mcpServers"]["test"]
    item["env"] = {"AP_BLENDER_SESSION": "C:/fixture-missing/ap_blender_session.json"}
    source.write_text(json.dumps({"mcpServers": {"asset-blender": item}}))
    server = tomllib.loads(bridge.render(checkout))["mcp_servers"]["asset-blender"]
    assert not server["enabled"] and server["env"]["AP_CALLER"] == "codex_session"


@pytest.mark.parametrize("tool,command,allowed", [
    ("Bash", "git status", True), ("Bash", "git status && touch example", False),
    ("Bash", "git status > example", False), ("Other", "git status", False)])
def test_claude_hook(tool, command, allowed):
    hook = bridge.ROOT / ".claude/hooks/allow_readonly.py"
    result = subprocess.run([sys.executable, "-B", str(hook)], check=True, text=True,
                            input=json.dumps({"tool_name": tool, "tool_input": {"command": command}}),
                            capture_output=True, timeout=10)
    if allowed:
        output = json.loads(result.stdout)["hookSpecificOutput"]
        assert (output["hookEventName"], output["permissionDecision"]) == ("PreToolUse", "allow")
    else:
        assert not result.stdout


def test_missing_and_new(checkout):
    (checkout / ".claude/settings.local.json").write_text("{}")
    source = checkout / ".mcp.json"
    data = bridge.read_json(source)
    data["mcpServers"]["second"] = {"command": bridge.PYTHON, "args": ["Tools/missing.py"]}
    source.write_text(json.dumps(data))
    servers = tomllib.loads(bridge.render(checkout))["mcp_servers"]
    assert servers["test"]["enabled"] and not servers["second"]["enabled"]
