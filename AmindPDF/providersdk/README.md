# ArkoPDF Provider SDK

源码级接口，不属于动态库 ABI。所有接口都与客户端编在同一个 `ArkoPDF.exe` 里。

## 选择实现

构建时通过 `ArkoProvider` 属性选择：

| 值 | 目录 | 用途 |
|---|---|---|
| `generic` | `providers/generic` | 公开仓默认；端点由 `provider.ini` / 环境变量配置 |
| `null` | `providers/null` | 纯本地构建；在线入口显示“未配置在线服务” |
| `official` | `provider-official`（私有） | 官方内部发行版；源码不随公开仓提供，公开仓无法选择该值 |

## 接入自己的后端

1. 实现 `IAccountService` / `ICloudService` / `IConvertService` / `IAiService` /
   `ITranslateService` / `IOcrService` 中你需要的部分。
2. 实现 `CreateArkoProvider()`，返回你的聚合对象。
3. 把源文件放进 `providers/<your-name>/`，在 `AmindPDF.vcxproj` 里加条件
   ItemGroup（或直接改默认 provider）。
4. 对照 `providersdk/include/arkopdf/` 里的接口定义与 `/api/v1/**` 契约做端到端验证。

不支持的子能力请返回 `FALSE`（并把 `CApiError.strCode` 设为 `unsupported`），
不要假装成功；客户端会把入口灰掉或提示“暂不支持”。

## Generic provider 配置

`generic` provider 从 `%APPDATA%\ArkoPDF\provider.ini` 读取配置：

```ini
[provider]
endpoint=https://your-server.example.com
token=<session-token>
```

也可用环境变量 `ARKOPDF_PROVIDER_ENDPOINT` / `ARKOPDF_PROVIDER_TOKEN` 覆盖。
`endpoint` 填站点根地址，不要带 `/api/v1` 后缀和末尾斜杠；客户端会自行拼接
`/api/v1/...`。

## 约束

- 接口使用 MFC 类型（`CString` / `CArray`），与客户端一致；不要求跨 DLL ABI。
- 所有方法都是**阻塞**的；从 UI 线程调用时请放到工作线程。
- provider 不得在公开代码里写死官方域名/密钥；配置由部署方提供。
