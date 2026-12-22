# SableLinux BLFS Engineering Journal — Network Privacy Engineering

Date: 2026-12-21  
Objective: BLFS-NET-PRIVACY-001  
Status: Proposed engineering objectives; not yet implemented or release-qualified.

## Operator objective

Investigate and measure improvements to network metadata privacy without sending routine bulk internet traffic through a commercial VPN or the existing private relay. Preserve the working WireGuard split tunnel and its inter-host engineering connectivity. Evaluate privacy by observed packet behavior rather than provider marketing claims.

## Existing architecture and reliability evidence

The canonical Z890 uses a split-tunnel WireGuard connection for the private inter-host network; ordinary public internet routing remains separate. On 2026-12-21 the desktop indicator correctly reported loss of private relay reachability despite the WireGuard interface and service remaining active. The last handshake was over 20 hours old. A targeted restart of the WireGuard service restored private relay reachability (three successful ICMP replies) and a new handshake. The exact cause of the outage was not established. This is evidence of a connectivity failure, not evidence of a security compromise.

A prominent, independent desktop watchdog and outage/recovery logging were proposed and subsequently developed, with the operator reporting completion of the warning/recovery work. WG-002 manual recovery reported 0% relay ping loss, a five-second-old handshake and an active service. The operator also accepted `.vpn-stop` (intentional unmonitored stop) and `.vpn-start` (monitored start). See the [December 21 engineering journal](2026-12-21.md) for implementation design, host evidence and outstanding qualification. Validate the automatic recovery and acknowledgment branches, intentional stop/start, logging, false-positive handling and session startup persistence separately; preserve current split-tunnel behavior and independently verified local LAN SSH access.

## Research objectives

1. **Threat model and baseline.** Distinguish content confidentiality, hostname/DNS confidentiality, IP-address metadata, source identity, packet timing/size, and application-layer identifiers. Identify what is visible to the local network, ISP, resolver, remote relay, and destination. Do not promise anonymity.
2. **Encrypted DNS.** Evaluate DNS over HTTPS (DoH), DNS over TLS (DoT), and a resolver reachable only through the private WireGuard tunnel. Record resolver trust, caching, failure behavior and application overrides. Test IPv4/IPv6 and DNS leakage, including browser and system resolver paths.
3. **Address discovery separated from data transport.** Evaluate VPN-routed DNS queries with direct HTTPS delivery as a low-bandwidth control-plane/data-plane separation. Test against ordinary direct encrypted DNS. Recognize that ordinary direct IP forwarding still exposes destination IP addresses to the local network; hiding DNS alone does not hide the subsequent connection.
4. **TLS hostname privacy.** Verify Firefox support and actual negotiation of TLS Encrypted Client Hello (ECH) for supported test sites. Test ECH + encrypted DNS, non-ECH fallback behavior, and the metadata that remains inferable from destination addresses and traffic patterns.
5. **Application privacy and security.** Evaluate HTTPS-only browsing, tracking protection, and secure update practices. Distinguish site-level identifiers and fingerprinting from network-layer privacy.
6. **Reproducible measurements.** Use authorized, locally generated test connections and narrowly scoped tcpdump/Wireshark captures to compare conventional DNS/HTTPS, DoH/DoT, ECH, and VPN-routed DNS with direct bulk data. Where practical compare the same controlled destination and payload size. Record packet counts, metadata visibility, routing decisions, resolver behavior, elapsed time and relay bandwidth. Protect packet captures, addresses and credentials; do not commit sensitive personal traffic or secrets.
7. **Selective relay routing.** Evaluate per-destination or per-application tunnel routing only when the threat model warrants hiding the public destination IP from the access network or changing the public source address. Recognize that proxies/relays relocate trust, and that multi-hop approaches have distinct costs and limitations.

## Acceptance and release boundaries

- Existing inter-host WireGuard and direct LAN SSH capabilities remain operational.
- Test DNS resolution, browser behavior, routes and bulk downloads under normal operation and relay outage; explicitly document fail-open/fail-closed choices.
- Verify observed behavior rather than assuming a browser configuration flag implies successful ECH or that DNS encryption conceals the destination IP.
- Document repeatable experiments and measurable outcomes, limitations and rollback procedures before adopting changes into the canonical configuration.
- No production network, resolver, browser, firewall or routing changes are authorized by this journal alone.
- No credentials, host-specific addresses or raw packet captures are included.

## Reference material

- [WireGuard quick start](https://www.wireguard.com/quickstart/)
- [Mozilla: Encrypted Client Hello FAQ](https://support.mozilla.org/en-US/kb/faq-encrypted-client-hello)
- [Mozilla: DNS over HTTPS](https://support.mozilla.org/en-US/kb/firefox-dns-over-https)
- [EFF: Choosing the VPN That's Right for You](https://ssd.eff.org/module/choosing-vpn-thats-right-you)
- [Tor Project: privacy and anonymity protections](https://support.torproject.org/about-tor/introduction/protections/)


## Unplanned recovery incident — 18:04 EST, 2026-12-21

- Canonical Z890 recovery journal recorded VPN loss at 18:04:44, attempted one automatic restart at 18:04:46, and declared recovery failed at 18:05:16. The WireGuard unit successfully stopped and recreated the local interface; it remained active/exited with a correct private relay route. No new handshake, zero bytes received and 9,620 transmitted at subsequent comparison. The GUI warning appeared and the Waybar status reported loss. LAN remained accessible. The operator acknowledged the notification behavior; no deliberate outage was induced.
- Independent Pavilion comparison: relay ping failed on both hosts and Pavilion's most recent handshake was 410 seconds old. Pavilion recovery/notification services had been installed but intentionally not started. This corroborates a shared connectivity interruption, not proof of a relay-side cause.
- Public-facing administrative SSH to the relay remained available; the relay was Ubuntu 24.04 LTS, uptime 20 days, WireGuard service active/exited and interface present. Two unrelated diagnostic/security-scan units were reported failed; no compromise or causal role established. Login banner reported outstanding routine/security updates and a required restart. Operator attached Ubuntu Pro without default optional services, verified esm-apps and esm-infra enabled, and initiated maintenance/reboot. Completion and post-reboot health are not yet recorded.
- **Root cause unresolved.** No pre-reboot packet-path evidence establishes whether WireGuard UDP traffic reached the relay or whether responses were generated, returned, or filtered. Reboot/patching may restore connectivity without establishing causation. Inspect previous-boot journals, network/filtering events and provider evidence if retained. If historical evidence is insufficient, record the limitation and design bounded read-only incident capture for a future recurrence. Preserve the one-restart-per-incident policy; ten-second health polling and 30-minute unacknowledged warning reminders are independent. No credentials, tokens, public endpoint addresses or personal account identifiers recorded.

## Incident continuation and end-of-day checkpoint — 2026-12-21

- The relay returned after the operator's maintenance/reboot and public administrative SSH was available. The WireGuard listener was present on UDP 51820, canonical peer registration and server public-key correspondence passed, UFW reported inactive, and the cloud firewall was visually verified attached to the correct relay with inbound IPv4 UDP 51820 allowed. These observations do not establish all filtering state or the original outage cause. Exact package-upgrade results were not supplied.
- Separate bounded captures showed no matching arrivals at the relay and seven outbound handshake-sized UDP datagrams on Z890, with no inbound responses. These captures were **not simultaneous**, so do not infer a proven point of packet loss. Both desktops still failed relay pings after the relay reboot.
- EliteBook passed relay pings over phone hotspot, home Wi-Fi and home wired Ethernet; route and recent handshake evidence confirmed the latter two paths. Z890 networkd showed DHCPv4 via the router, a normal default route, and reachable gateway neighbor. The operator confirmed MAC-based address reservations and recalled earlier local static-address experiments on both desktops. A DHCP reservation itself is compatible with DHCP; residual local config, lease/binding conflicts, device-specific filtering and NAT remain hypotheses, not diagnoses.
- Operator manually stopped the canonical VPN using .vpn-stop and started WireGuard independently of the recovery/notification helpers. Relay pings passed 3/3, a new handshake was reported 36 seconds old, and byte counters showed bidirectional traffic. The local WireGuard UDP source port changed. Operator confirmed the same manual intervention on Pavilion, where 3/3 relay pings passed, handshake age was 34 seconds, and counters were bidirectional. Local LAN SSH remained available through the established alias. Both desktops recovered with helpers inactive by operator report. The Pavilion recovery service had not been started during the earlier failure, so helper involvement in causing the interruption is not established.
- **Two distinct open defects:** cause of original disconnection; failure of automatic restart to restore reachability. The operator's successful stop/start procedure is a reference experiment, not evidence that the pause, port change, helper inactivity, router state or any particular factor caused recovery. Earlier outage recovery via a simple restart also remains valid historical evidence.
- Source inspected during this session: root recovery checks route, relay ping and handshake age (up to 240 seconds); polls at nominal 10-second intervals, requires two failures, attempts one service restart per incident and checks for recovery for 30 seconds; incident state survives service restart. The desktop watchdog's unacknowledged reminder is 30 minutes, separate from health checks and WireGuard's own handshake retransmission. Do not interpret polling as repeated service restarts.
- Candidate for subsequent controlled qualification: one explicit stop, a proposed 15-second settling interval, start, and a proposed 60-second verification window; failure warning then monitoring without repeat restarts. Values and causal rationale remain unvalidated. Preserve prior source; test helper on/off, service stop/start versus restart, source-port changes, deliberate stop, notification/acknowledgment, and service failure in isolation and with operator approval. Evaluate bounded redacted local/relay incident evidence collection and maintenance verification, including DHCP/reservation state. No fleet activation or code change tonight. Keep working unmonitored WireGuard connectivity while this is investigated.
