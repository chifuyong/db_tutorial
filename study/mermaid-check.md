# Mermaid 渲染自检（packet-beta / block-beta）

本文件用于确认你的编辑器 / 博客能否渲染本教程用到的图型。

- **CLion / IntelliJ IDEA**：`Settings → Plugins` 安装官方免费插件 **Mermaid**（JetBrains 出品），然后在 Markdown 预览里查看。插件内置 mermaid 12.x，应能渲染下面全部图。
- **博客（本仓库 Jekyll 站点）**：需要在页面里引入 mermaid.js（v11 或 v12）才会渲染，见 `study/README.md` 的“日记/博客”一节。
- 若某图显示为纯文本，说明渲染器版本过低，请升级插件或博客的 mermaid.js 版本。

> 说明：本教程统一使用 **`packet-beta`** 与 **`block-beta`** 这两个关键字（新旧版本都识别），因此兼容性最好。

## 1. block-beta（地址空间 / 槽位）

```mermaid
block-beta
  columns 1
  高地址["高地址 0x7fff..."]
  栈["栈 stack（向低地址生长）"]
  堆["堆 heap（向高地址生长）"]
  bss[".bss 未初始化数据"]
  低地址["低地址 0x400000"]
```

## 2. packet-beta（位 / 字节布局）

```mermaid
packet-beta
title IEEE-754 float 的 32 位布局
0: "符号 S"
1-8: "阶码 E (8 位)"
9-31: "尾数 M (23 位)"
```

## 3. flowchart（流程 / 指针关系）

```mermaid
flowchart LR
    A["源码 .c"] --> B["预处理 .i"]
    B --> C["编译 .s"]
    C --> D["汇编 .o"]
    D --> E["链接 可执行文件"]
```

如果以上三张图都能正常显示，说明可以略过文档里的“降级为表格”说明。
