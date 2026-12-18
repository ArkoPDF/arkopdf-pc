# ArkoPDF Desktop

ArkoPDF Desktop is the Windows desktop PDF client (MFC, 32-bit).

This repository contains the client/UI source code, the public Provider SDK
and the public plugin SDK header. The PDF engine (`ArkoPDFCore.dll` /
`ArkoPDFCore.lib`) is provided as a proprietary binary under `sdk/`; its
source code is not part of this repository. The official online backend and
account implementation are also not part of this repository.

The client/UI source code is licensed under the Apache License 2.0 — see
[LICENSE](LICENSE) and [NOTICE](NOTICE). The binary files under `sdk/` remain
proprietary and are subject to separate terms.

## Scope

Included:

- Windows client/UI source code and local PDF features (`AmindPDF/`)
- Provider interfaces and reference providers (`AmindPDF/providersdk/`,
  `AmindPDF/providers/generic/`, `AmindPDF/providers/null/`)
- Public plugin SDK header (`pluginsdk/amdplugin.h`)
- Import libraries and runtime DLL for the proprietary engine (`sdk/`)

Not included:

- `ArkoPDFCore` engine source code
- Official online backend, account and service implementations
- Domestic (Chinese) build configuration, partner/OEM product variants and
  the OFD module

Online features are accessed only through provider interfaces. By default the
client builds with the `generic` provider; the `null` provider disables online
features.

## Layout

| Path | What |
|---|---|
| `AmindPDF/` | Client sources: MFC app, UI, local PDF features |
| `AmindPDF/providersdk/` | Source-level provider interfaces and DTOs |
| `AmindPDF/providers/generic/` | Generic `/api/v1` provider configured by `provider.ini` (bring your own backend) |
| `AmindPDF/providers/null/` | Empty provider — local-only build |
| `pluginsdk/` | Public plugin SDK header (`amdplugin.h`) |
| `sdk/` | Import libraries and runtime DLL for the proprietary engine |

See [`AmindPDF/providersdk/README.md`](AmindPDF/providersdk/README.md) for
details on implementing a provider.

## Build

Requirements:

- Visual Studio 2026 with the MFC workload (toolset `v145`)
- Windows SDK `10.0.26100.0`
- Platform: `x86` (32-bit)

Build Release (recommended for distribution):

```bat
MSBuild ArkoPDF.sln -p:Configuration=Release -p:Platform=x86
```

Build Debug (local development only):

```bat
MSBuild ArkoPDF.sln -p:Configuration=Debug -p:Platform=x86
```

The output is `Release\ArkoPDF.exe` or `Debug\ArkoPDF.exe`. Copy
`sdk\bin\ArkoPDFCore.dll` next to `ArkoPDF.exe` before running the client.

> Debug builds do not verify plugin signatures. Use Release builds for any
> distribution.

### Provider selection

Online provider selection uses the MSBuild property `ArkoProvider`:

| Value | Default | Behaviour |
|---|---|---|
| `generic` | yes | Endpoint and token read from `%APPDATA%\ArkoPDF\provider.ini` or environment variables |
| `null` | | No online services; online entries show “not configured” |
| `official` | | Reserved for official internal builds; its sources are not part of this repository, so it cannot be built from this tree |

The product is fixed to the overseas build (`ArkoProduct=intl`, English
resources); there is no domestic configuration in this repository.

## Generic provider

Create `%APPDATA%\ArkoPDF\provider.ini`:

```ini
[provider]
endpoint=https://your-server.example.com
token=<session-token>
```

`ARKOPDF_PROVIDER_ENDPOINT` and `ARKOPDF_PROVIDER_TOKEN` environment variables
can be used to override the INI values. The `token` value is normally written
by the sign-in flow.

The generic provider implements the account, cloud-file, conversion, AI,
translation and OCR interfaces described in
`AmindPDF/providersdk/include/arkopdf/`. Anything it does not implement returns
`unsupported`, and the UI disables the corresponding entry point. No official
service addresses or credentials are included in this repository.

## Community

- Questions, plugins and ideas: [GitHub Discussions](https://github.com/ArkoPDF/arkopdf-pc/discussions)
- Bug reports and pull requests: [GitHub Issues](https://github.com/ArkoPDF/arkopdf-pc/issues)
- Contributing guidelines: [.github/CONTRIBUTING.md](.github/CONTRIBUTING.md)
- Reporting security issues: [.github/SECURITY.md](.github/SECURITY.md)

## Third-party components

See [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).
