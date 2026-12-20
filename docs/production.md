# Metamorph · 全曲 v12

全曲时长 3 分 57.61 秒。红点从太阳变成水下的气泡核心，穿过轨道和鱼群，最后回到湖面上方。开场和结尾用同一幅星图。音乐为 PHONO, Mestie, Pota 的《Metamorph》。全片以二维曲线、色块、遮罩和粒子绘制。

## v12 · 水花成星与片尾飞鸟

30 秒预览对应全曲 3:20.95 至 3:50.95。预览第 6.05 秒可以看水滴，第 17 至 22 秒可以看飞鸟。

- 22 颗水滴升空时去掉了蓝青色的尖尾，保留高光和散落的小粒子。星星回落时的短光迹、触水卡点和涟漪沿用 v11。
- 片尾去掉了两只较大的前景鸟及水中倒影。其余 10 只保留原来的编号、路径和振翅节奏。对应的代码在 `src/Coda.h` 的 `skimmers()`。

### 水花与星空的时间表

- 3:22.36 起，湖面从画面下方升起。水环压低，3:23.10 红点撞上水面。
- 3:23.40 至 3:26.525，前后两排浪尖先后弹出水珠，碎沫回落。22 颗水珠各自对应开头的一颗星。
- 3:27.15 至 3:28.80，水珠分批收成光点。3:29.30 起，湖面和星星由片尾镜头接手。
- 片尾的红日触水和 22 颗星落水的时刻沿用 v10。

`src/Starfall.h` 的 jets 决定每个浪尖的高度、倾斜和释出时间。beads 按 `src/starlight.h` 的星图顺序指定浪尖、半径、落位时刻和脱离延迟。修改源码后重新运行脚本即可。对应表在 `timing/ascent.csv`，与 `timing/stars.csv` 使用相同星号，从 1 起算。CSV 仅供查阅。

```bash
python3 render.py --mode hd --still 203.4 205.8 207.0 218.63 221.67
python3 render.py "Metamorph.flac" --mode hd --start 200.95 --end 230.95
```

早期 1080p60 预览沿用 v11 的音轨和大部分画面，只重编码了 202.95 至 208.95 秒、214.95 至 228.95 秒两段。最终 [4K120 母版](master.md)由 v12 源码逐帧重绘，整轨 24 位 PCM 来自原曲 FLAC。录音单独保存。

## 海浪与白昼

选项 `--surge` 控制海浪切法，`--whorl` 控制 1:30 附近的漩涡。三个选项可以单独导出。

| 参数 | 转场 | 画面 |
| --- | --- | --- |
| A | 横切浪腹 | 太阳折返，切出一道弯曲的白缝。海浪向上下分开，白色填满天空。 |
| B | 冲破浪顶 | 红点潜入浪底，向上挑起两侧水墙，跟着涌起的白光跃出水面。 |
| C | 穿过浪眼 | 浪头弯成带孔的水壁。红点在中心破开一孔，镜头跟着穿出。 |

三个海浪镜头的开头相同。第一浪冲高后回落，第二浪于 105.6 秒附近抬起。太阳的运动和浪尖的卷落用不同的曲线控制。三版在 115.2 秒回到原来的水面。

`src/Breakers.h` 负责浪面、波峰和碎沫。`src/Daybreak.h` 负责三种切法、太阳和穿出浪花的小鱼。`src/Flight.h` 负责水环和水花。`src/starlight.h` 中的星位和 `src/Coda.h` 中的触水信息决定片尾。旧卷页和丝带代码已从本版工程移除。

```bash
python3 render.py --mode hd --surge A --still 102.6 105.6 107.68 108.1 109.65
python3 render.py --mode hd --surge B --still 108.5 109.8 110.48
python3 render.py --mode hd --surge C --still 109.5 110.04 111.18
python3 render.py --mode hd --still 193.5 201.6 203.4 204.4 208.8
python3 render.py "Metamorph.flac" --mode draft --start 98 --end 118 --surge C
python3 render.py "Metamorph.flac" --mode draft --start 189 --end 215
```

## 漩涡选项

| 参数 | 漩涡转场 | 可用范围 |
| --- | --- | --- |
| A | 短片 v04，最早使用漩涡的版本 | 全曲 |
| B | 全曲初版 | 全曲，默认 |
| C | 全曲 v06 | 全曲 |
| D | 沿弧游出 | 全曲 |
| E | 留白成鱼 | 全曲 |
| F | 蜷起再舒展 | 全曲 |

```bash
python3 render.py "Metamorph.flac" --mode hd --start 208
python3 render.py "Metamorph.flac" --mode hd --start 87 --end 93 --whorl E
python3 render.py --mode draft --whorl B --still 89.9 90.1 90.3
```

每个选项编译到独立的临时目录。用 takes 子目录里的同名文件覆盖源码副本，保留 src 原文件。试片都使用全曲绝对时钟。B 版漩涡的曲线与色带见 `takes/B/whorl.h`。

## 快速开始

本工程含全部画面源代码、音频分析得到的控制数据和导出脚本。音乐请使用原来的完整版 FLAC。只看静帧无需音源。进入解压后的目录，准备好 Python 3.9 或更新版本、C++17 编译器、Cairo、FFmpeg（含 ffprobe、libx264 和 AAC 编码器）。Python 只用标准库。建议用 FFmpeg 6 或更新版本。

- macOS 可用 Xcode Command Line Tools 和 Homebrew。终端中安装依赖的命令为 `brew install cairo ffmpeg libomp python`，没有 libomp 时 Apple Clang 自动改为单线程。
- Linux 可用 g++、libcairo.so.2、FFmpeg 和 Python 3。工程在 Linux 上测试过。Windows 可使用 WSL。

在终端进入工程目录。首次执行会编译，修改 src 内的源文件后再运行也会重新编译。下面各条命令可以独立运行。把示例路径换成自己的 FLAC 路径，或给文件取名 Metamorph.flac 放在本目录。

```bash
python3 render.py --mode hd --still 17.116667 23.116667 49.212 90.3 103.2 108.1 133.95 196.85 217.46
python3 render.py "/path/to/Metamorph.flac" --mode draft --start 180 --end 212
python3 render.py "/path/to/Metamorph.flac" --mode hd
python3 render.py "/path/to/Metamorph.flac" --mode 4k
```

默认输出在 renders 目录。脚本会保护同名视频，可用 `--output renders/take02.mp4` 指定新文件。静帧按时间与分辨率命名。可以用 `--rebuild` 强制重新编译。时间参数采用全曲绝对秒数，开始位置对齐到最近一帧。局部输出按同一帧位置剪切音轨。

| --mode | 画幅 | 帧率 | 输出 |
| --- | --- | --- | --- |
| draft | 960 × 540 | 60 | MP4 · AAC |
| hd | 1920 × 1080 | 60 | MP4 · AAC |
| 4k | 3840 × 2160 | 60 | MOV · PCM 24 bit |
| hd120 | 1920 × 1080 | 120 | MP4 · AAC |
| 4k120 | 3840 × 2160 | 120 | MOV · PCM 24 bit |

所有模式都以原速播放，按指定帧率重新求每帧曲线。120 fps 需要较强的解码性能，部分播放器可能启用慢动作控制。此脚本可一次性导出全曲，分段位置及编码线程可能影响压缩结果。全曲默认 60 fps 共 14,257 帧，图像最后一帧覆盖到录音结束后的约 5 毫秒。音频长度保持原样。

## 剪辑和画面

| 时间（秒） | 重点 | src 内的主要文件 |
| --- | --- | --- |
| 0–15.84 | 22 个闪烁的小光点、红日、红白倒影 | coast.h、sun.h、starlight.h |
| 15.84–35.91 | 水面向两侧让开、泡泡上浮并按音头破开 | coast.h、deep.h、glint.h、impact.h |
| 35.91–57.59 | 琴音拨动水弦、断裂和碎片 | chords.h、chime.h、harp.h、score.h、ligament.h |
| 57.59–76.896 | 轨道中心留空，红点沿轨道运行，弧线合拢成滴 | after.h、sections.h、whale.h、tension.h、flume.h |
| 76.896–95.90 | 水滴、开孔、全曲初版漩涡 B、鱼 | v06.cpp、cuts.h、foam.h、whorl.h、swimmer.h、school.h |
| 95.90–115.20 | 太阳引浪，水面分开露出白昼 | Shoals.h、Breakers.h、Daybreak.h |
| 115.20–133.55 | 翻越水面、泡内海景、初生叶柄 | Prism.h |
| 133.55–153.60 | 银杏扇面、拨弦、浪头 | garden.h、alive.h |
| 153.60–170.40 | 收缩、漂浮与水母群 | medusa.h |
| 170.40–192.00 | 旋转开孔、双层网与螺旋反色 | Signal.h、veins.h |
| 192.00–209.30 | 水环碎成水珠，停在星位 | Flight.h、Starfall.h、starlight.h |
| 209.30–237.6116 | 光点竖直落水、涟漪散开、红日回到开头 | Coda.h、coast.h、sun.h、starlight.h |

- src/film.cpp 决定全曲的场景切换。src/run.h 调度帧。坐标基准为 1600 × 900，向右和向下为正方向。src/v06.cpp 中的 ink、cyan、blue、bone、red 为五个主色。
- 前奏保留动态机位及水纹翻面。用 `--shape 1` 可以试看片中的结形变体，默认是 2。倒影用 `--reflection 1` 到 `--reflection 4` 切换，默认是 2。
- 主泡沫在高音前两帧贴上水面，音头当帧闭合泡壁消失，余下向外散开的水点或子泡。23.1167 和 29.1167 秒各有一颗大泡分裂。选项 `--bubbles` 控制破裂方式，默认 AC。选项 `--duet` 控制节奏。以下时间表的帧号从 0 起算。
- src/meter.h 存放每秒 40 组频带包络。src/rhythm.h 负责读取包络及节奏控制。重要动作另有逐个设定的时间，例如 Signal.h 靠近 191.5 秒的四下鼓和 Coda.h 的钢琴触水。
- 时间 11405357 / 48000 落在两帧之间。此时的尾声画面与时间 0 的开场画面一致。正常导出省去重复帧。音轨保留原曲余响。

## 泡泡卡点

默认使用 `--duet high`，按原曲高音触水。保留 `--duet A` 和 `--duet B` 两套早期节奏，分别对应每 0.90 秒和每 0.45 秒一对。

## 调整细节

- `timing/bubbles_high.csv` 记录选取的高音、峰值频率、相对前一时间窗的增幅、60 fps 消散帧、绝对时间、完整泡壁的最后一帧、动作和同拍消散的子泡数。音高标签用于查找频谱中的明亮声部，部分可能是泛音。前 28 处由 impact.h 驱动，最后两处由 chime.h 驱动。CSV 仅供查阅，修改卡点请改对应源码。
- `timing/treble.csv` 记录 47.25–55.95 秒的高音和较弱的回应。crest 对应抬升的水弦，echo 对应较轻的水纹。原曲秒数由 score.h 读取，位置和力度随画面编排。chords.h 控制波形和沿弦传递的高光。
- `timing/bubbles_A.csv` 与 `timing/bubbles_B.csv` 附有触水记录。第一列为编号，第二列中 −1 表示主泡，其他数字表示子泡。第三、四列为目标音在原曲的秒数和从 0 起算的 60 fps 帧序号，最后一列是局部像素测试得到的首次接触帧相对目标帧的偏差，单位毫秒。子泡分组回到水面，因此会有重合的时间。修改目标时间、起始位置和颜色分别查看 impact.h 及 glint.h。
- `timing/stars.csv` 记录 22 个选取的音符、测得的起音、从零开始的全曲 60 fps 帧号和触水时刻。src/Coda.h 的 keys 决定节拍，landing 根据镜头重算落点，shower 从落点反推下落。最后一颗在 230.567 秒触水。
- 默认的 1:30 漩涡对应 `takes/B/whorl.h`。3:00 段的反色区域由 veins.h 控制。
- 本工程用于绘制无文字的全曲和各个候选镜头。音乐及旧版工程另存。

## 校验音乐

导出时脚本会解码到临时目录，核对每声道 11,405,357 个采样以及 48 kHz 双声道的 24 位 PCM 校验值。使用本次的 FLAC 时，解码器可能在文件末尾报告帧头警告。全部音频与 FLAC 内置的 MD5 一致才会继续输出。脚本会清理临时文件。若换其他版本的录音，需要先重新校对时长和卡点，再更新 render.py 中的 SAMPLES、CHECKSUM 和相应时间数据。

`3c4d4fc78a7d537c985e965ac62c27d3`
