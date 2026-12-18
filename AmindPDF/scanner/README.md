# 从扫描仪创建 PDF（实现）

设计稿与验收基准：`design/scanner/`（HTML/CSS/JS 原型 + README）。

## 入口

- `文件 > 创建 > 从扫描仪…`
- 标题栏「+」菜单 > `从扫描仪创建…`
- 两个菜单项复用 `ID_CREATE_FROMSCANER`，最终都进
  `CMainFrame::OnFileCreateFromScanner()` → `CScannerDlg`。

## 文件

| 文件 | 内容 |
|---|---|
| `scan_dlg.*` | 一个自绘窗口，按状态切换：设置 → 扫描 → 继续扫描 → 创建 PDF → 完成 / 失败 |
| `scan_twain.*` | TWAIN worker 会话：DSM 加载、枚举、能力、native / memory 传输 |
| `scan_session.*` | `DetectTask` / `ScanSession` / `BuildTask` 三个后台任务 |
| `scan_image.*` | DIB → JPEG（质量 90/75/55）或 1bpp BMP；写 DPI |
| `scan_draw.*` / `scan_icons.*` / `scan_theme.*` | 自绘基座、线性图标、SkinMgr 取色 |
| `twain.h` | TWAIN Working Group 头文件（原样 vendor） |

## 两条必须知道的实现细节

### 1. 检测分两段，避免 OPENDS 把对话框卡死

`OPENDS` 在设备离线 / 网络扫描仪休眠时可能阻塞几十秒（本机 HP eSCL 实测）。
所以 `DetectTask` 枚举完立刻发 `EV_DETECT_FOUND`（设备列表 + 默认能力），
主框先退出「检测中」；`OPENDS + ReadCaps` 在后台继续，4 秒没回来就发超时，
UI 用默认值并提示「设备未响应」。设备正常时第二段会紧接着把真实能力补上。

- 枚举（`MSG_GETFIRST/GETNEXT`）很快，不打开设备。
- 能力探测卡住时 Scan 按钮保持禁用，避免第二个 DSM 会话和卡住的线程打架。
- 设备离线时 HP 驱动自己会弹一个「重试 / 取消 / 更改端口」的系统框；
  点「取消」后 `OPENDS` 返回失败，主框进入设计稿的「无法打开扫描仪」空状态。

### 2. 黑白页为什么要再走 Optimizer

`ArkoPDFCore/sdk/impl/pdfcombin.cpp` 的 `gImg2Page()`：

- `.jpg/.jpeg` → `SetJpegImage`，原样嵌 DCT；
- `.bmp/.png/.tiff/.gif` → `SetImage(pBmp, 0)`，`0 = PDF_IMAGE_NO_COMPRESS`。

所以彩色 / 灰度落 JPEG；黑白落 1bpp BMP，合成后交给 `IPDF_Optimizer`
（`monoCompressionType = CCITT4`，`bMustReduceSize = 0`，保证一定换成
`CCITTFaxDecode`）。`Optimize` 的 `out` 参数不能传 NULL —— 底层会直接返回 1。

## 临时文件

`%TEMP%\ArkoPDF\Scan\<时间-PID>\page-0001.jpg|bmp`。
成功、取消、关闭都会清理；启动时清理超过 24 小时的旧目录。
创建时逐级建 `ArkoPDF` 和 `Scan`（`CreateDirectory` 不会补父目录）。

## v1 边界

与 `design/scanner/README.md` 的「v1 明确不做」一致：WIA 原生后端、OCR、
自动裁边/纠偏、扫描后预览删除排序、预设菜单、插入到指定页、x64。
当前客户端是 x86，直接加载 `C:\Windows\twain_32.dll`。
