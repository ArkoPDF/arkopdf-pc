# TweetNaCl（vendored，只用于验签）

- **来源**：<https://tweetnacl.cr.yp.to/20140427/tweetnacl.c> ·
  <https://tweetnacl.cr.yp.to/20140427/tweetnacl.h>
- **取回日期**：2026-10-24
- **SHA-256**：
  - `tweetnacl.c` = `02e65bc3013ff2168983365e55906bc783c4c7e0a60d8100f17bb303a17175c4`
  - `tweetnacl.h` = `43f29ad721d9927b747b0100ab4160c119e7bb180c7c98a66e4bf79d31244287`
- **许可证**：public domain（见 <https://tweetnacl.cr.yp.to/>）。

## 为什么带它进来

客户端要验 `plugin.json` 的 Ed25519 签名，而 PC 树里只有 micro-ecc（ECDSA），
没有 Ed25519。按机制稿 §5.5 的决定，用**单文件、可审计**的实现，只走验签路径。

## 改了什么

**源码一字未改。** 只加了一个 `randombytes_stub.c`：

- 完整的 `tweetnacl.c` 里 `crypto_box_keypair` / `crypto_sign_keypair` 会引用
  `randombytes`；链接时必须有这个符号，即使客户端从不调用它们。
- 为了让"误用密钥生成"直接失败，vcxproj 在编译 `tweetnacl.c` 时把
  `randombytes` 重定义为 `amd_tweetnacl_randombytes_unused`，stub 里那个函数
  **直接 abort**。
- 客户端只调用 `crypto_sign_open`（验签）。

## 别做的事

- **不要**在客户端启用 `crypto_sign_keypair` / `crypto_box_*`：私钥永远不在客户端。
- 升级 TweetNaCl 时重算上面的 SHA-256，并重跑 RFC 8032 向量
  （`plugin_manifest.cpp` 的 `SelfTest`）。
