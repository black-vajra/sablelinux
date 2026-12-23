#!/usr/bin/env python3

import base64
import json
import os
import sys
import tempfile
import urllib.request
import uuid
from pathlib import Path

os.umask(0o077)

ROOT = Path.home() / ".local/state/chattie/conversations"
ROOT.mkdir(parents=True, exist_ok=True)
ROOT.chmod(0o700)

session = str(uuid.UUID(sys.argv[1]))
history_file = ROOT / (session + ".json")

URL = "http://127.0.0.1:8091/v1/chat/completions"

SYSTEM = (
    "You are Qwen, running locally on SableLinux through "
    "the Chattie application. You are a friendly, precise "
    "and practical engineering assistant. Be honest about "
    "uncertainty and explain technical concepts clearly."
)


def emit(kind, text):
    encoded = base64.b64encode(text.encode()).decode()
    print(kind + " " + encoded, flush=True)


try:
    prompt = sys.stdin.read().strip()

    if not prompt:
        raise ValueError("Empty message.")

    if history_file.exists():
        messages = json.loads(history_file.read_text())
    else:
        messages = [{"role": "system", "content": SYSTEM}]

    messages.append({"role": "user", "content": prompt})

    payload = {
        "model": "chattie-local",
        "messages": messages,
        "stream": True,
        "temperature": 0.7,
        "max_tokens": 768
    }

    opener = urllib.request.build_opener(
        urllib.request.ProxyHandler({})
    )

    request = urllib.request.Request(
        URL,
        data=json.dumps(payload).encode(),
        headers={"Content-Type": "application/json"}
    )

    answer = []
    complete = False

    with opener.open(request, timeout=180) as response:

        for raw in response:
            line = raw.decode().strip()

            if not line.startswith("data: "):
                continue

            data = line[6:]

            if data == "[DONE]":
                complete = True
                break

            event = json.loads(data)

            if "error" in event:
                raise RuntimeError(str(event["error"]))

            for choice in event.get("choices", []):
                token = choice.get("delta", {}).get("content")

                if token:
                    answer.append(token)
                    emit("T", token)

    if not complete or not answer:
        raise RuntimeError("Incomplete inference response.")

    messages.append({
        "role": "assistant",
        "content": "".join(answer)
    })

    with tempfile.NamedTemporaryFile(
        mode="w",
        dir=ROOT,
        delete=False,
        encoding="utf-8"
    ) as temporary:

        json.dump(
            messages, temporary,
            indent=2, ensure_ascii=False
        )

        temporary_path = Path(temporary.name)

    temporary_path.replace(history_file)

    print("DONE", flush=True)

except Exception as exc:
    emit("E", str(exc))
    sys.exit(1)
