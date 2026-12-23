# Workstation Synchronization — 2026-12-22

## Desktop engineering and local inference checkpoint

### Pavilion workstation

Pavilion engineering was conducted remotely via SSH from
the Z890 Kubuntu installation, then continued from the
canonical Z890 SableLinux installation after reboot.

Earlier Pavilion work was documented in commits:

- 1430d51: Celluloid reproducibility and JACK metadata repair.
- c3fa48b: VPN recurrence and deliberate helper retirement.
- 855084f: Player integration and desktop inventory checkpoint.

Consolidated results:

- Completed Celluloid 0.29 source build.
- Recovered GTK4, Graphene, HarfBuzz, AppStream,
  libadwaita and libmpv dependencies.
- Repaired malformed JACK pkg-config metadata.
- Verified standalone mpv remained unchanged.
- Celluloid executable matched the canonical Z890 SHA256.
- Integrated Celluloid into the lower Waybar.
- Installed native calendar and screen-recording applications.
- VPN recovery and desktop notification helpers disabled
  and masked following connectivity failures.
- WireGuard connectivity restored manually without helpers.
- Advanced Ardour installation remains excluded.

### Canonical Z890 desktop

- Compact 26-pixel lower Waybar.
- Native GTK Applications popup.
- Native GTK Layout selector.
- Tabbed layout selected as workspace default.
- Escape, selection and click-away popup dismissal.
- Individual-window dynamic taskbar.
- Workspace-aware focus, hiding and restoration.
- Sway IPC event-driven window observation.
- Eight visible taskbar slots and overflow selection.
- Existing upper Waybar preserved.
- Layout popup floating control requires further review.
- Keyboard floating controls retained as workaround.

### Chattie local AI application

- Native GTK3 graphical client.
- Python standard-library inference bridge.
- Streaming responses and multi-turn conversation.
- Private local JSON conversation records.
- Desktop launcher installed and visible in All Applications.
- Qwen2.5-Coder-14B-Instruct Q4_K_M model.
- llama.cpp commit 15fa3c4.
- ROCm 7.2.2 GPU backend.
- All 49 model layers successfully offloaded.
- Initial context: 4096 tokens.
- Local API: 127.0.0.1:8091.

Globally installed llama-server crashed during model warm-up
with Flash Attention both enabled and disabled.

The preserved December 15 llama.cpp bundle, using its own
inference libraries, successfully initialized and completed
inference with Flash Attention disabled.

The global runtime was not modified. The precise cause of
the discrepancy remains subject to investigation.

Successful multi-turn conversation and persistent history
were verified by the operator.

### Development objectives

- Complete native desktop source and build recipe recovery.
- Validate taskbar persistence across login and overflow behavior.
- Repair floating-window selection in the Layout popup.
- Add Chattie favorite button and native model lifecycle controls.
- Add Markdown rendering and saved-conversation navigation.
- Introduce controlled read-only engineering knowledge retrieval.
- Investigate SSH-forwarded inference from Pavilion and laptops,
  using Z890 compute without exposing the API to the LAN.
- Improve Pavilion temperature information.
- Migrate validated desktop functionality to secondary systems.
- Keep automated VPN recovery excluded pending redesign.
- Review untracked configs/boot/z890-menu.cfg separately.

Today establishes a working local AI desktop application
and an independently developed workspace-aware desktop
interface on the canonical SableLinux installation.
