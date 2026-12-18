# Security Policy

## Reporting a vulnerability

Please **do not** open a public issue, discussion or pull request for security vulnerabilities.

Report them privately through GitHub's security advisory flow:

**https://github.com/ArkoPDF/arkopdf-pc/security/advisories/new**

Please include:

- A description of the issue and its impact
- Affected component and version (client build / commit, plugin SDK header, provider SDK)
- Steps to reproduce or a proof of concept
- Any suggested mitigation

## Scope

This repository covers the ArkoPDF Desktop Windows client source code, the public plugin SDK header (`pluginsdk/amdplugin.h`) and the Provider SDK (`AmindPDF/providersdk/`).

The ArkoPDFCore engine is distributed as a proprietary binary under `sdk/`; issues that involve it are still welcome through the same private channel and we will route them appropriately.

## Disclosure

We will acknowledge your report through the advisory thread and coordinate a fix and disclosure with you. Please give us a reasonable opportunity to address the issue before any public disclosure.

## Please do not

- Post exploit details, crash dumps containing personal data, or sample files with private information in public channels.
- Test against systems or accounts you do not own or have permission to test.
