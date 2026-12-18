# Contributing to ArkoPDF Desktop

Thanks for taking the time to contribute.

## Where to start

- **Questions and troubleshooting** → [GitHub Discussions · Q&A](https://github.com/ArkoPDF/arkopdf-pc/discussions/categories/q-a)
- **Feature requests and ideas** → [GitHub Discussions · Ideas](https://github.com/ArkoPDF/arkopdf-pc/discussions/categories/ideas)
- **Bugs in the source code** → [GitHub Issues](https://github.com/ArkoPDF/arkopdf-pc/issues) (use the bug report template)
- **Security vulnerabilities** → see [SECURITY.md](SECURITY.md) — never a public issue

## Before you code

Open an issue or discussion first for anything larger than a small fix, so we can agree on the approach before you invest time.

## Pull requests

- Keep changes focused: one fix or feature per pull request.
- Build the project as described in the [README](../README.md) — Visual Studio 2026 with the MFC workload, **x86**, and confirm your change builds in both `Debug` and `Release`.
- Follow the existing code style and keep diffs readable.
- Do not add new third-party dependencies without discussing it first.
- Do not commit official service domains, credentials or keys; provider configuration belongs to the deployer.
- Do not include code or assets you don't have the right to contribute.

## Licensing

The client/UI source code is licensed under the Apache License 2.0 (see [LICENSE](../LICENSE) and [NOTICE](../NOTICE)). By contributing, you agree that your contributions are provided under the same license.

The binary files under `sdk/` remain proprietary and are subject to separate terms.

## Out of scope for this repository

- ArkoPDFCore engine source code
- Official online backend, account and service implementation
- Domestic build configuration, partner/OEM product variants and the OFD module

If your change touches a provider, keep it in `AmindPDF/providers/<your-name>/` and make sure the default build still works.
