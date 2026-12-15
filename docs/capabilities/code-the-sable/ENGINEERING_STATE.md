# Code The Sable — Engineering state and capability demonstrator

Date: 2026-12-15
Host: canonical Z890 SableLinux
Base: 5938a8d2f9c65f7773392dc30f5cc1d65a1b4b00 (development)
Scope: independent Code The Sable project documented on an isolated BLFS branch; Project Sable Genome is its artistic demonstrator.

## Release boundary

Validated cosmetic and desktop usability improvements on canonical Z890 should propagate into the next release. Applications are evaluated individually (calendar and Foot scrollbar have explicit rollout objectives in docs/journal/2026-12-15.md). BOINC and scientific/personal workloads are not automatically distributed. Demonstrative projects belong in a future Capabilities Guide: document prerequisites, procedures, evidence and limitations. Ship only approved underlying platform functionality; make particular configurations structurally feasible rather than imposing them. Do not ship model weights, guest disks, agent configurations, research data, credentials or personal settings. BLFS retains release authority; project branch does not imply release inclusion.

## Mission and security policy

Produce a naturalistic Martes zibellina constituted by authentic microscopic hexadecimal and assembly typography, initially about 80/20. SVG is authoritative; test recoverability before claiming it. First milestone SG-001 is a radial iris using verified instruction bytes and corresponding mnemonics. Subsequent studies cover fur, ears, whiskers, claws and full anatomy. Local AI develops rendering software in a validated isolated QEMU/KVM guest. No AI-generated code execution on host; no credentials, host shares, unrestricted networking, research data or production repository in guest. Trusted host provides GPU inference through a narrowly scoped broker. Separate education guest. No background work without authorization.

## Checkpoint journal — 2026-12-15

- AI-STORAGE-001 PASS: encrypted ext4 /dev/mapper/sable_research mounted at /srv/research; local-ai hierarchy models, vms/{base,development,snapshots}, workspaces/{calendar-school,sable-genome}, artifacts, manifests, tools, logs, staging; owner sable:research, mode 2770, inherited ACLs verified. Planning budget 360 GiB, no quota/reservation.
- AI-STORAGE-002 PASS: manifests/AI-STORAGE-002-20261215T125332Z.txt and SHA256 sidecar verified. 938 GiB capacity, 41 GiB used, 888 GiB available at checkpoint.
- AI-INVENTORY-001 assessed PASS: curl, wget, aria2c, Python 3.13.7, NumPy 2.4.3, GCC, ImageMagick, QEMU 9.2.3, qemu-img, qemu-nbd, xorriso. llama.cpp commit 15fa3c4, GNU 15.2.0, supports offline operation, explicit GPU offload, JSON schema/grammar, Unix socket. Raw inventory not yet archived on host. No existing development qcow2 found in searched locations; search incomplete. Kubuntu desktop ISO and production SableLinux installer found. User namespaces unavailable; KVM access verified, actual guest isolation not tested.
- AI-MODEL-001A halted on incorrect assumed shard count; R1 PASS: official repository offers both single and split files. Qwen/Qwen2.5-Coder-14B-Instruct-GGUF, Apache-2.0, revision d0a692ef765eefbf2fabb130b3cb2e8917e3d225. Metadata and SHA256 sidecar: manifests/AI-MODEL-001A-20261215T125756Z.json.
- AI-MODEL-001B PASS: models/qwen2.5-coder-14b-instruct-q4_k_m.gguf, 8988110272 bytes, SHA256 c1e659736d89ac1065fb495330fb824d94001974a4bfa78e7270e43476a8d940. File size, digest and GGUF signature verified; acquisition report manifests/AI-MODEL-001B-20261215T132552Z.txt and sidecar. 879 GiB available after acquisition. No inference yet.
- AI-INFERENCE-001A partial: physical RX 9060 XT Navi 44 PCI 1002:7590, amdgpu, ROCm 7.2.2, native gfx1200 (prior gfx1201 assumption corrected), 32 CUs, llama.cpp ROCm0 16304 MiB total / 15768 MiB free. No HSA override in reported environment. Kernel 6.16.1-sable-portable-test1. RAM 30 GiB, 27 GiB available, zero swap reported. Script halted at unsupported BusyBox swapon --show; remaining process/service checks deferred. Device nodes reported world read/write; review as separate BLFS security issue before guest integration. No permission changes made.
- BLFS journal synchronization PASS, operator reported; untracked configs/boot/z890-menu.cfg preserved in canonical checkout /home/sable/sablelinux. Build workspace /srv/sablelinux is not canonical checkout.

## Next step: AI-INFERENCE-001B (not executed)

Verify mount, acquisition hash, /proc/swaps, existing inference processes and inactive obsolete service; test foreground offline llama-cli with ROCm0, all layers, 4096 context, 256 generated tokens, 4 threads, temperature 0, seed 42, no HSA override. Verify CLI flags before loading. Request elementary to_hex Python function; inspect output only, never execute generated code on host. Capture log, performance, offload, resource release and SHA256. No inference success claimed yet. Old service remains obsolete and must not be started.

## Roadmap and acceptance gates

1. Validate inference and benchmark 8192 context.
2. Build independent guest (proposed 4 vCPU, 6 GiB RAM, 40 GiB sparse disk, no GPU passthrough); validate isolation before execution.
3. Design and validate bounded broker and agent delegation; disable built-in host tools and MCP proxy.
4. Commission SG-001; verify assembly/disassembly, deterministic SVG, tests and decoding map.
5. Extend anatomical studies and render full artwork; SVG master, 8K exports, manifests, reproduction instructions.

At each verified checkpoint append dated evidence, commands/configuration, hashes, acceptance results, failures and next action. Keep large/private artifacts on trusted local storage; review all exported material. No automatic merges into development. Documentation is a retrospective summary of operator-provided outputs, not independently collected host evidence.
