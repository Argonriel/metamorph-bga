# Metamorph

[![Metamorph · 游鱼与海浪 · Fish above the tide](docs/fish-tide.png)](docs/fish-tide.png)

一颗红日落进湖里，穿过气泡、漩涡与鱼群。片尾，22 颗水滴升上夜空，再随钢琴声一颗颗落回湖里。

A red sun dives into a lake and passes through bubbles, a whirlpool and a shoal of fish. At the end, 22 droplets rise to become stars. Each returns to the lake on a piano note.

**Music · 音乐**　*Metamorph* — PHONO, Mestie, Pota  
**Animation · 动画**　Full-length 2D BGA · v12 · 3:57.61 · C++17 / Cairo

## 快速开始 · Quick start

在项目根目录运行。渲染器按时间逐帧计算曲线、色块与粒子。首次运行自动编译，输出在 `renders/`。只看静帧无需音频。

Run from the repository root. The renderer evaluates each frame at its own timestamp. The first run builds the C++ renderer. Files go to `renders/`. Stills work without the music.

| 环境 · Platform | 依赖 · Dependencies |
| --- | --- |
| macOS | Xcode Command Line Tools + Homebrew · `brew install python cairo ffmpeg libomp` |
| Linux / Windows with WSL | Bash, Python 3.9+, g++ with OpenMP, libcairo.so.2, FFmpeg 6+ with ffprobe, libx264 and AAC |

```bash
python3 tools/check_project.py
python3 render.py --mode hd --still 90.3 207.0
```

视频导出需要自行提供与时间表匹配的完整 FLAC。将它命名为 `Metamorph.flac` 放在项目根目录，或在命令中指定路径。仓库只包含动画工程和时间表，原曲与导出视频另存。

Supply your own copy of the matching full-length FLAC for video export. Place it at `Metamorph.flac` in the project root or pass its path as the first argument. The recording and rendered movies are excluded from the repository.

```bash
python3 render.py "Metamorph.flac" --mode draft --start 77 --end 96
python3 render.py "Metamorph.flac" --mode 4k120 --output renders/Metamorph_4K120_PCM24.mov
```

## 导出参数 · Render settings

| `--mode` | 像素 · Pixels | fps | 封装与音轨 · Container and audio |
| --- | --- | ---: | --- |
| `draft` | 960 × 540 | 60 | MP4 · AAC |
| `hd` (default) | 1920 × 1080 | 60 | MP4 · AAC |
| `hd120` | 1920 × 1080 | 120 | MP4 · AAC |
| `4k` | 3840 × 2160 | 60 | MOV · PCM 24-bit |
| `4k120` | 3840 × 2160 | 120 | MOV · PCM 24-bit |

默认组合为 v12 定稿。时间参数为原曲秒数。若输出视频已存在，请换一个 `--output` 文件名。

The v12 cut uses these defaults. Times are absolute seconds from the start of the track. Existing movies are protected against overwriting.

```text
--mode hd --reflection 2 --shape 2 --bubbles AC --duet high --surge A --whorl B
```

## 核对母版 · Verify the master

[可选的 x86-64 Linux 分段导出流程 · Optional segmented export for x86-64 Linux](docs/master.md)

4K120 全曲共 28,514 帧，正常速度播放。画面使用 H.264，音轨为 48 kHz 双声道 24 位无压缩 PCM。渲染脚本校验原曲解码后的采样，以下命令还可核对成片。

The full 4K120 export has 28,514 H.264 frames at normal speed. Its uncompressed stereo PCM track carries 11,405,357 samples per channel at 48 kHz, 24 bits. The renderer checks the decoded source before encoding. Verify the MOV independently with the commands below.

```bash
ffprobe -v error -show_entries stream=codec_name,width,height,avg_frame_rate,nb_frames,sample_rate,channels,bits_per_sample -of compact renders/Metamorph_4K120_PCM24.mov
ffmpeg -v error -i renders/Metamorph_4K120_PCM24.mov -map 0:a:0 -c:a pcm_s24le -f md5 -
```

音频采样校验值 · Expected MD5 of the interleaved little-endian PCM samples  
`3c4d4fc78a7d537c985e965ac62c27d3`

## 工程地图 · Project map

| 路径 · Path | 内容 · Purpose |
| --- | --- |
| [src/film.cpp](src/film.cpp) | 场景调度 · Scene timeline |
| [src/Starfall.h](src/Starfall.h) · [src/Coda.h](src/Coda.h) | 水滴成星与触水 · Ascent, starfall and ripples |
| [takes/](takes/) | 漩涡 A–F 的源码变体 · Variant headers overlay a temporary source copy. C uses the base source. |
| [timing/](timing/) | 音乐卡点参考表 · Reference CSVs. Edit the corresponding C++ headers to change timing. |
| [render.py](render.py) · [build.sh](build.sh) | 编译、绘制与封装 · Build, rendering and muxing |
| [docs/production.md](docs/production.md) | 中文制作笔记、分镜时间表与镜头选择 · Production notes and scene guide in Chinese |

## 封面 · Cover art

[游鱼与海浪 · Fish and tide](docs/fish-tide.png)　3840 × 4320 PNG · 01:31.117 + 01:49.500

### [银杏 · Ginkgo](docs/cover.jpg)

在项目根目录运行 `bash tools/cover.sh`，按 120 fps 的第 16,602 帧（从 0 起算，2:18.350）绘制银杏。封面上的深蓝字标带米白细描边和青色投影。由图像生成工具制作的[字标](artwork/metamorph.png)单独保存，正片始终无字。

Run `bash tools/cover.sh` to draw the ginkgo shot at 2:18.350 with and without the title. The generated wordmark is a separate layer. The slight cyan shadow and ivory outline use the same palette as the film.

| 输出文件 · File | 内容 · Contents |
| --- | --- |
| `renders/Metamorph_Ginkgo_Cover_4K.png` | 3840 × 2160 · 带标题的银杏封面 · Cover |
| `renders/Metamorph_Ginkgo_Still_4K.png` | 3840 × 2160 · 无字原帧 · Clean still |
