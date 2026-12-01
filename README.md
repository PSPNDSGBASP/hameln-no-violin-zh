# 《魔法提琴手》Windows 移植版

《ハーメルンのバイオリン》（**Hameln no Violin**，1994 年 SNES 作品）嘅
Windows x64 原生移植版，支援 **日本語 / 简体中文 / 繁體中文**。

移植基於 [snesrecomp](https://github.com/RetroPortingToolkit/snesrecomp) 靜態
重編譯框架：整台遊戲機（65c816 CPU、PPU、DMA、音效）喺 PC 上重新編譯 /
模擬，唔係逐幀錄影，所以反應時間同原機一樣。

漢化係 ROM 層面嘅 IPS 補丁：補丁內含中文點陣字型同改寫過嘅 65c816
程式，所以譯文係真係由 ROM 自己畫出嚟。

## 三語對照

![三語對照](docs/screenshots/compare_three_langs.png)

《魔法提琴手》嘅日文原文同兩個中文版本（簡體 / 繁體）對照，係 Windows 移植版
實際跑出嚟嘅畫面（snesrecomp 移植 + ROM 層面 IPS 漢化）。

## 下載

去 [Releases](https://github.com/PSPNDSGBASP/hameln-no-violin-zh/releases) 攞
`hameln-zh-win64-3lang-norom.zip`。

⚠️ 發布包【唔包含任何 ROM 檔案】。你必須自己準備一份合法擁有嘅日版原版 ROM。

## 點樣玩

1. 解壓 `hameln-zh-win64-3lang-norom.zip`
2. 將日版原版 ROM 改名做 `hameln_jp.sfc`，放入 `roms\` 資料夾
3. 雙擊 `開始遊戲.bat`
4. 喺語言選擇器揀 **日本語 / 简体中文 / 繁體中文**
   （中文版本由 EXE 內置嘅 IPS 補丁即時套用，唔使事先打好補丁，
   亦都唔使裝 Python）

原版 ROM 校驗：

| | |
|---|---|
| 大小 | 1,572,864 bytes（12 Mbit LoROM） |
| CRC32 | `fb500926` |
| MD5 | `5b042f9443d8338e0eb7e2604f9a3363` |
| SHA1 | `9a1451c46b10d1c6b85f1bbd9825805d9171fb2d` |
| SHA256 | `078b9c48524ec20a0ce4bde69c581e446dcacb28033574e344801b4fd2872ad7` |

## 淨係想要漢化補丁？

唔想用 Windows 移植版、想自己用模擬器打補丁？直接下載呢兩份 IPS
（release 頁面有獨立下載連結，亦都擺咗喺 repo 嘅 `patches/`）：

| 補丁 | 對應版本 |
|---|---|
| [`Hameln_ZH-CN.ips`](patches/Hameln_ZH-CN.ips) | 简体中文 |
| [`Hameln_ZH-TW.ips`](patches/Hameln_ZH-TW.ips) | 繁體中文 |

⚠️ 呢兩份補丁用**絕對 offset**，而且要**由 1.5 MB 擴容到 2 MB** 先套用
（新增嘅 bank 放中文點陣字型 + 翻譯引擎）。用 repo 內置工具最穩陣：

```bash
python3 patches/ips_tool.py apply hameln_jp.sfc patches/Hameln_ZH-CN.ips hameln_cn.sfc
python3 patches/ips_tool.py verify hameln_cn.sfc
```

對應嘅 patched ROM 校驗（供參考）：

| 版本 | CRC32 | SHA256 |
|---|---|---|
| 简体中文 | `63ce51a2` | `1555286d34c6a732e4a2efb7e1fa96cb21d634ad7cfc4a5bc6323396e49fa075` |
| 繁體中文 | `aef5b32f` | `26989cc4d23fceaaa6f7984ab08dfc4fb6729ab76d1670b30fa5e8248dcac4bb` |

## 由源碼砌

```bash
git clone https://github.com/PSPNDSGBASP/hameln-no-violin-zh.git
cd hameln-no-violin-zh
# 框架（snesrecomp + recomp-ui）
git submodule update --init --recursive
# 生成 src/patch_data.h（把兩份 IPS 內嵌成 C array）
python3 scripts/gen_patch_data.py
# 用自己嘅 ROM 生成重編譯碼
SNESRECOMP_ROM=/path/to/hameln_jp.sfc ./tools/regen.sh
# 編譯（Windows x64）
cmake -S . -B build-win64 -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-x86_64.cmake \
      -DCMAKE_BUILD_TYPE=Release
cmake --build build-win64 -j
```

## 專案結構

| 位置 | 內容 |
|---|---|
| `src/` | 主程式、語言選擇器、IPS 執行時套用器（`rom_patch.c`） |
| `recomp/` | 分析設定（vectors / symbols） |
| `patches/` | 兩份漢化 IPS 補丁 + 打補丁工具 |
| `scripts/` | 打包、發佈、補丁工具 |
| `docs/README_ZH.txt` | 玩家說明書（隨包附） |

## 授權

- 漢化翻譯（IPS 內嘅譯文同中文點陣字型）：© **Ashley Yan**，
  授權 **CC BY-NC-SA 4.0**（署名 / 非商用 / 相同方式分享）
- 移植框架：[snesrecomp](https://github.com/RetroPortingToolkit/snesrecomp)
- 遊戲本身版權屬原版版權方所有，本 repo 同發布包都唔包含任何遊戲 ROM
