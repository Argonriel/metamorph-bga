# 4K120 分段母版 · Segmented 4K120 master

[tools/master.py](../tools/master.py) 复现 v12 全曲母版的分段导出流程，仅面向 x86-64 Linux。跨平台预览、静帧、单段试片及其他镜头组合请用 [render.py](../render.py)。

This optional exporter targets x86-64 Linux. It renders the full v12 cut with the segmented master settings. The regular renderer remains available on other platforms and supports stills, excerpts and alternate takes.

## 运行 · Run

需要 Python 3.9+、带 OpenMP 的 g++、`libcairo.so.2` 和带 libx264、ffprobe 的 FFmpeg 6+。从仓库根目录运行，提供自己的原曲 FLAC。以下两条命令任选其一。

Use Python 3.9+, g++ with OpenMP, `libcairo.so.2`, and FFmpeg 6+ with libx264 and ffprobe. Run one of these commands at the repository root with your own copy of the full FLAC.

```bash
python3 tools/master.py "Metamorph.flac"
python3 tools/master.py "Metamorph.flac" --jobs 2 --output renders/Metamorph_4K120_PCM24.mov
```

默认使用一个任务，导出到 `renders/Metamorph_v12_4K120_PCM24.mov`。`--jobs 2` 将奇偶段分给两个并发任务。每个任务有 4 个绘制线程和 6 个编码线程。请使用支持硬链接的本地文件系统，预留分段视频和完整母版同时存在的空间。临时文件在退出时清理，重新运行从头开始。已存在的输出文件受保护。

The default output is `renders/Metamorph_v12_4K120_PCM24.mov`. One worker is active by default. With `--jobs 2`, two workers alternate sections. Each worker uses four drawing threads and six encoding threads. Choose a local filesystem that supports hard links, with room for both the sections and the final MOV. Temporary sections are discarded on exit. Reruns start fresh and preserve existing output files.

## 流程 · Pipeline

1. 解码并核对原曲。Verify the decoded 48 kHz stereo PCM against the expected sample count and checksum before compiling.
2. 在临时目录构建。Overlay [takes/B/whorl.h](../takes/B/whorl.h) in a temporary copy of the source and substitute [fast.h](../tools/fast.h) for the frame driver. The compiler uses `-march=native` and `-ffp-contract=off`. The wave transition is A and the whirlpool is B.
3. 按绝对帧号逐帧绘制。Render 19 sections of 1,440 frames and one final section of 1,154 frames. Each frame samples the animation at its global frame number divided by 120. Convert to limited-range BT.709 YUV 4:2:0 and encode H.264 High Level 6.0, veryfast, CRF 14.5, maximum GOP 240.
4. 无需重编码即可拼接。Join the MP4 sections by stream copy, then add one continuous 24-bit PCM track. The video clock runs at 60,000 ticks per second with 500 ticks per frame.
5. 校验后写入成片。The script checks all 28,514 display timestamps and compares the MOV audio to the original PCM MD5 before publishing the output. Expected audio length is 11,405,357 samples per channel. Expected PCM MD5 is `3c4d4fc78a7d537c985e965ac62c27d3`.

不同处理器、编译器和编码器版本可能产生不同的视频字节。芯片和视频编码参数的变化不影响音频逐样本校验。

The reference audio checksum applies to decoded PCM. Video bytes can differ with CPU, compiler and encoder versions.
