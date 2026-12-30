<p align="center"><img src="screenshots/logo.png" alt="MCP Inspector 2026 logo" width="96"></p>
<h1 align="center">MCP Inspector 2026</h1>
<p align="center">Debugs Model Context Protocol servers four ways: React web UI with a live message console, a scriptable CLI, an Ink terminal UI, and the experimental mcpdo connection CLI</p>
<p align="center"><b>MCP Inspector 2026 2.21.0 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-2.21.0-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_mcp-inspector-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

MCP Inspector is the official debugging tool for Model Context Protocol servers. On 30 December 2026 the repository at github.com/modelcontextprotocol/inspector had 11,595 stars, 1,627 forks and 19 open issues, was created on 3 October 2024, and was last pushed on 26 December 2026. The latest GitHub release is 2.21.0 from 26 December 2026, the same version published to npm as @modelcontextprotocol/inspector, which had 741,537 downloads in the week of 22 to 28 December 2026.

Version 2 is one package with four front ends. The web client is a Vite + React + Mantine single-page app served by a Node backend on port 6274. A scriptable CLI covers automation and CI, an Ink-based TUI stays in the terminal, and the experimental mcpdo connection CLI keeps one connection open behind a local daemon so many commands can reuse it. The web, CLI and TUI modes share one mcp-inspector binary.

The web UI shows the JSON-RPC traffic between client and server, lets you browse and call every tool, read resources and prompts, deal with OAuth without leaving the page, and review MCP Apps in a sandbox on port 6275. This page covers the Windows setup, the four modes, secret storage and the 18 tools the filesystem server exposed during the two screenshots, which were taken from a live local session.

## Screenshots

![MCP Inspector web UI connected to a filesystem MCP server, with the protocol console listing initialize, tools/list, resources/list and roots/list messages](screenshots/mcp-inspector-2026-1.jpg)

![MCP Inspector Tools tab showing 18 filesystem server tools and the generated list_directory form next to the protocol console](screenshots/mcp-inspector-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_mcp-inspector-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Four front ends in one package:** npx @modelcontextprotocol/inspector starts the web UI by default. Add --cli for the command-line client, --tui for the interactive terminal interface, and run npx -p @modelcontextprotocol/inspector mcpdo --help for the experimental connection CLI. All of them ship in the same tarball, so no separate installer is needed.
- **Web UI with a protocol console:** A Vite + React + Mantine app backed by a Node server. The Console tab lists every JSON-RPC frame with direction, duration and status, and each message can be expanded, replayed or edited and replayed, which is how you test a tool call with changed arguments without touching the server.
- **Tools, resources and prompts browser:** The server's capabilities appear as tabs. In the screenshots a filesystem server listed 18 tools, from append_file and directory_tree to search_files and write_file. Picking one opens a generated form from its JSON schema, with read-only and idempotent hints shown as badges.
- **CLI built for CI and agents:** The CLI runs the same connect, list, call and assert sequence from a shell or a pipeline. --format json output works with jq and the exit codes are mapped per failure class, so a smoke test can fail a build. OAuth can be kept non-interactive, which is what the repo's CLI smoke-testing guide describes.
- **MCP Apps sandbox:** The web launcher also starts a sandbox on port 6275 at /sandbox, where App tools render without getting access to the inspector's own origin. The repository documents an automated App-tool review recipe that starts with the CLI and finishes with a one-shot web review.
- **OAuth and secret storage:** The Inspector manages OAuth tokens, OAuth client secrets and stdio env values. It stores them in the OS keychain when one exists; on Linux without libsecret, on headless and SSH sessions, in Termux and in containers it falls back to ~/.mcp-inspector/secrets.json, unencrypted unless you set MCP_INSPECTOR_SECRET_KEY.
- **Config file and writable catalog:** Servers come from a config file or a catalog. Launching with --config or an ad-hoc command gives a read-only session, shown as a banner in the UI, while --catalog lets you add, edit and save server definitions from the interface. The v1 to v2 guide maps the old flags onto the new split.
- **HTTPS support:** INSPECTOR_TLS_KEY_PATH and INSPECTOR_TLS_CERT_PATH serve the web UI over TLS, with a documented mkcert setup for a locally trusted certificate, custom hostnames through ALLOWED_ORIGINS, and NODE_EXTRA_CA_CERTS for connecting to private-CA servers.
- **Safe default bind address:** The backend binds 127.0.0.1 and refuses wildcard hosts such as 0.0.0.0 or :: unless DANGEROUSLY_BIND_ALL_INTERFACES=true is set, the same flag the Docker image uses. A bare HOST=0.0.0.0 exits with an actionable error rather than exposing a process-spawning backend to the network.
- **Authentication token on startup:** Each launch prints a MCP_INSPECTOR_API_TOKEN in the URL and in the console. The token is required by the backend, which is why the browser has to open the exact address the launcher prints.
- **Docker image and test servers:** An official Dockerfile and image run the web UI with configurable ports and volumes. The repository's test-servers folder holds composable MCP servers and fixtures used by the integration and smoke tests, plus a showcase config that exercises every feature.
- **v1 stays available:** The v2 line is developed on v2/main and merged into main at milestone releases. The legacy v1 line lives on v1/main for security fixes and is published to the npm v1-latest tag, so older setups can still run npx @modelcontextprotocol/inspector@v1-latest.

## What's new in 2.21.0

- **Four front ends in one package**
- **Web UI with a protocol console**
- **Tools, resources and prompts browser**
- **CLI built for CI and agents**

## How to install

1. Install Node.js 22.23.4, 24.22.1 or 26.12.1 (or newer on the same lines) and confirm with node -v. On Windows run the commands in PowerShell or Windows Terminal.
2. Start the web UI against a server: npx @modelcontextprotocol/inspector npx -y @modelcontextprotocol/server-filesystem C:\path\to\folder. The launcher prints a URL on http://127.0.0.1:6274 with a MCP_INSPECTOR_API_TOKEN and opens it in the default browser.
3. Flip the Connect switch on the server card. The UI shows Connected with the round-trip time, the negotiated revision (2025-11-25 in the screenshots), and streams every JSON-RPC frame into the Console tab.
4. Open the Tools tab, pick a tool such as list_directory, fill the generated form, and press Execute Tool. The result and the raw message pair appear in the console; Use Replay or Edit and replay to run the same call again with different arguments.
5. For a headless run use the CLI: npx @modelcontextprotocol/inspector --cli npx -y @modelcontextprotocol/server-filesystem C:\path --method tools/list --format json. The same pattern with --method tools/call --tool-name list_directory --tool-arg path=... gives you a CI smoke test.
6. For terminal work run npx @modelcontextprotocol/inspector --tui with the same server command, and for repeated commands against one connection start mcpdo and open a named connection.
7. To keep a list of servers, launch with --catalog instead of a single command. An ad-hoc or --config launch is read-only and the UI says so, which keeps a temporary session from overwriting the saved catalog.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit; the package is cross-platform and runs the same on macOS and Linux | Windows 11 x64 with PowerShell 7 or Windows Terminal |
| Node.js | Node ^22.23.4, ^24.22.1 or >=26.12.1 — the patched release on each supported line, with npm 10 or newer | Node 26.12.1 or newer LTS-wide line; v2.0.0 raised the engine requirement |
| Browser | A current Chrome, Edge, Firefox or Safari for the web UI; the CLI and TUI do not need one | Chrome or Edge on Windows 11 |
| Memory (RAM) | The inspector itself is light, but each MCP server it launches runs as a child process | 4 GB or more when several servers are connected at once |
| Disk space | The npm package and its dependencies; npx caches them under the user npm cache directory | 500 MB free for the package plus server dependencies |
| Network | Needed for the first npx download and for remote MCP servers; local stdio servers work without it | Any connection; ports 6274 and 6275 stay bound to 127.0.0.1 by default |

## Compatibility

- Windows 10 and Windows 11 x64; macOS and Linux run the same package and the Docker image covers containers
- npm package @modelcontextprotocol/inspector 2.21.0, 741,537 downloads in the week of 22 to 28 December 2026
- Node engine ^22.23.4 || ^24.22.1 || >=26.12.1; v2 raised the requirement from v1
- Licence: Apache-2.0 for new code and specifications, MIT for contributions whose authors have not consented to relicensing, CC-BY-4.0 for documentation excluding specifications
- Protocol revision negotiated in the screenshots: 2025-11-25; MCP Apps sandbox served on port 6275 next to the web UI on 6274
- Web client stack: Vite, React and Mantine; TUI built with Ink; CLI and mcpdo bundled with tsdown
- Server transports shown by the inspector: STDIO, Standard I/O; remote servers over HTTP with OAuth
- Docker: official image, loopback binding by default, DANGEROUSLY_BIND_ALL_INTERFACES=true inside the container
- Secrets: OS keychain, else ~/.mcp-inspector/secrets.json, or memory only when MCP_INSPECTOR_SECRET_STORE=memory
- Source: github.com/modelcontextprotocol/inspector, 11,595 stars, 1,627 forks, 19 open issues, last push 26 December 2026

## FAQ

<details>
<summary>Is MCP Inspector free?</summary>

Yes. It is an open-source project under Apache-2.0 (with MIT for older contributions), published on npm as @modelcontextprotocol/inspector. There is no paid tier and no account is needed to inspect local servers.

</details>

<details>
<summary>How do I install it on Windows 10 or 11?</summary>

Install Node.js 22.23.4, 24.22.1 or 26.12.1 or newer, then run npx @modelcontextprotocol/inspector from PowerShell or Windows Terminal. npx downloads the current release into the npm cache and starts the web UI on 127.0.0.1:6274; nothing is installed system-wide.

</details>

<details>
<summary>What is new in version 2.21.0?</summary>

It is the release published on 26 December 2026 on GitHub and npm, in the v2 line that replaced the old single-client inspector. The v2 design splits the tool into web, CLI, TUI and the experimental mcpdo connection CLI, adds the MCP Apps sandbox on port 6275, and moves secrets into the OS keychain.

</details>

<details>
<summary>What is the difference between web, CLI, TUI and mcpdo?</summary>

Web is the React interface with the message console and generated tool forms. CLI is the scriptable client for automation and CI, with JSON output and mapped exit codes. TUI is an Ink-based terminal interface for quick interactive checks. mcpdo is experimental: it keeps one connection open behind a local daemon so many commands can reuse it.

</details>

<details>
<summary>Why does the launcher print a token in the URL?</summary>

The backend requires MCP_INSPECTOR_API_TOKEN on every request, and the launcher prints it as a query parameter so the opened page can authenticate. Copy the full URL, not just the port, if you open the UI by hand.

</details>

<details>
<summary>Where are OAuth tokens and secrets stored?</summary>

In the OS keychain when the system provides one. Without a keychain (Linux without libsecret, headless or SSH sessions, containers) they go to ~/.mcp-inspector/secrets.json with mode 0600, unencrypted unless you set MCP_INSPECTOR_SECRET_KEY or use MCP_INSPECTOR_SECRET_STORE=memory to keep them in RAM only.

</details>

<details>
<summary>Can I test an MCP server in CI?</summary>

Yes, with the CLI. The documented pattern is connect, list, call and assert, using --format json with jq and relying on the exit-code map. The repository's cli-smoke-testing guide also explains how to keep OAuth non-interactive in a pipeline.

</details>

<details>
<summary>Does the web UI work over HTTPS or on another port?</summary>

Yes. Set INSPECTOR_TLS_KEY_PATH and INSPECTOR_TLS_CERT_PATH for TLS, and use ALLOWED_ORIGINS for custom hostnames. The repo documents a mkcert setup for a locally trusted certificate and NODE_EXTRA_CA_CERTS for servers behind a private CA.

</details>

<details>
<summary>Why can I not edit the server list in the UI?</summary>

That happens when the inspector was launched with --config or an ad-hoc server command. Such a session is read-only and the UI shows a banner saying changes will not be saved. Use --catalog, or no server flag at all, to manage a writable catalog.

</details>

<details>
<summary>What do the two screenshots show?</summary>

Both come from a live local session against @modelcontextprotocol/server-filesystem pointed at a folder on this machine. The first shows the connection at 3510 ms with the protocol console listing initialize, notifications/initialized, tools/list, resources/list and roots/list. The second shows the Tools tab with 18 tools and the generated form for list_directory.

</details>

<details>
<summary>Is version 1 still maintained?</summary>

The legacy v1 line lives on the v1/main branch and receives security fixes only, published from that branch to the npm v1-latest tag. Run it with npx @modelcontextprotocol/inspector@v1-latest when a setup has not been migrated to v2.

</details>

<details>
<summary>Can it inspect remote MCP servers?</summary>

Yes. The inspector connects to servers over HTTP as well as stdio, handles OAuth for remote ones, and the local web UI binds 127.0.0.1 so only your machine can reach the backend that spawns child processes.

</details>

<details>
<summary>Where can I download MCP Inspector 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the MCP Inspector 2026 2.21.0 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: mcp inspector 2026 free download, mcp inspector 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_mcp-inspector-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 Model Context Protocol.
