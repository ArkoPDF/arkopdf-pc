# Third-party notices

This repository contains or links against the following components:

| Component | Location | License / notes |
|---|---|---|
| jsoncpp (merged source, `jsoncpp.cpp`) | `AmindPDF/ExternalModule/json/` | MIT — keep the upstream copyright notice |
| libcurl headers | `AmindPDF/ExternalModule/curl/` | curl license (MIT-like) |
| Microsoft MFC / ATL | linked from Visual Studio | Redistributed as part of the VC++ runtime under Microsoft terms |
| Microsoft MAPI stub library | `AmindPDF/Email/MapiStubLibrary/` | Microsoft Sample Code license |
| micro-ecc (static, inside `ArkoPDFCore.dll`) | `sdk/bin/ArkoPDFCore.dll` | BSD 2-Clause — Copyright 2014 Kenneth MacKay |
| PDFium (inside `ArkoPDFCore.dll`) | `sdk/bin/ArkoPDFCore.dll` | BSD-3-Clause and bundled third-party notices |
| ArkoPDFCore (`ArkoPDFCore.dll`, `ArkoPDFCore.lib`) | `sdk/` | Proprietary in-house PDF engine binary; source is not included and separate terms apply |

See the upstream projects for the full license texts. The binaries under
`sdk/` are prebuilt proprietary components; their redistribution is governed
by separate terms.

The OFD module (`amdofdmini32`) is domestic-only and is not part of this
repository.
