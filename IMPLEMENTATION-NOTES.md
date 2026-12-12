# QuickLaunch implementation notes

## Current SDK-safe baseline

- Uses Pulse Native SDK 1.0.62 and the `pulse::sdk::App` lifecycle.
- Runtime commands are registered with `Command(...).Run(...)`; registration failures now abort activation instead of being silently ignored.
- Runtime launch commands are hidden from the generic file context menu. The settings page remains the fallback launch surface.
- Declares `context.read` because the SDK `App::StartInternal()` unconditionally calls `ContextClient::TryQuery(host_)`, even when the extension does not register folder/selection callbacks. The declaration is required by the strict runtime resource audit.
- `build.ps1` now validates the manifest, checks every Python CLI exit code, runs the command/resource smoke test, stages the native manifest, packs and verifies the `.pulse-ext` artifact.
- GitHub Actions delegates the full pipeline to `build.ps1`, avoiding two independently maintained packaging flows.

## UI placement limitation

SDK 1.0.62 does not expose a public arbitrary toolbar-container API that allows an extension to insert a separator and ten custom icon buttons after the host's Cut/Copy/Paste controls. `PULSE_COMMAND_TOOLBAR` is a pin suggestion for at most two commands per package, not a ten-item custom toolbar. This baseline therefore does not pretend to implement that placement. The exact ten-icon strip requires a new public host extension point or a supported custom surface from Pulse.

## Verification status

The SDK offline manifest/snapshot validation passes. A Windows/MSVC build and runtime smoke test must run in GitHub Actions (or a Windows machine with the SDK harness) before this package is considered installable. No compiled DLL or installable `.pulse-ext` is included in this source-only revision.
