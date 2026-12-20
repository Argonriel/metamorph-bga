#!/usr/bin/env python3
"""Export the full v12 MOV in 12-second sections on x86-64 Linux."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import shutil
import subprocess as sp
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = Path(__file__).resolve().parents[1]
SAMPLES = 11_405_357
MD5 = "3c4d4fc78a7d537c985e965ac62c27d3"
FPS = 120
FRAMES = (SAMPLES * FPS + 47999) // 48000
STEP = 12 * FPS
FF = ["ffmpeg", "-nostdin", "-v", "error", "-n"]
CLOCK = ["-video_track_timescale", "60000", "-movie_timescale", "60000"]
ENCODE = [
    "-f", "rawvideo", "-pix_fmt", "yuv420p", "-video_size", "3840x2160",
    "-framerate", str(FPS), "-colorspace", "bt709", "-color_primaries", "bt709",
    "-color_trc", "bt709", "-color_range", "tv", "-i", "-", "-filter_threads", "3", "-vf", "setsar=1",
    "-c:v", "libx264", "-profile:v", "high", "-level:v", "6.0",
    "-preset", "veryfast", "-threads", "6", "-crf", "14.5", "-g", "240",
    "-maxrate", "166M", "-bufsize", "180M", "-fps_mode", "passthrough",
    "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709",
    "-color_range", "tv", *CLOCK, "-movflags", "+write_colr",
]


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def decode_audio(music, raw):
    # Some decoders report a trailing frame warning on this FLAC. Only
    # accept a complete, exact match to the original audio samples.
    result = sp.run([*FF, "-i", music, "-map", "0:a:0", "-ar", "48000", "-ac", "2",
                     "-c:a", "pcm_s24le", "-f", "s24le", raw], stderr=sp.PIPE)
    match = (raw.is_file() and raw.stat().st_size == SAMPLES * 6
             and hashlib.md5(raw.read_bytes()).hexdigest() == MD5)
    require(match, result.stderr.decode(errors="replace") + "\nSource PCM mismatch.")
    if result.stderr or result.returncode:
        print("Decoder warning. All PCM samples verified.", flush=True)


def build(folder):
    src = folder / "src"
    shutil.copytree(ROOT / "src", src)
    shutil.copyfile(ROOT / "takes/B/whorl.h", src / "whorl.h")
    shutil.copyfile(ROOT / "tools/fast.h", folder / "fast.h")
    source = (src / "film.cpp").read_text()
    entry = '#include "run.h"'
    require(source.count(entry) == 1, "Check the renderer entry point in film.cpp.")
    (src / "fast.cpp").write_text(source.replace(entry, '#include "../fast.h"'))
    sp.run(["g++", "-std=c++17", "-O3", "-mprefer-vector-width=512",
            "-march=native", "-ffast-math", "-ffp-contract=off", "-fopenmp",
            "src/fast.cpp", "-o", "fast", "-l:libcairo.so.2"], cwd=folder, check=True)
    return folder / "fast"


def verify_video(path, count):
    probe = ["ffprobe", "-v", "error", "-select_streams", "v:0",
             "-show_entries", "stream=codec_name,width,height,time_base,nb_frames:packet=pts",
             "-of", "json", path]
    info = json.loads(sp.check_output(probe))
    video = info["streams"][0]
    require((video["codec_name"], video["width"], video["height"]) == ("h264", 3840, 2160),
            f"Invalid picture format in {path.name}")
    require(video["time_base"] == "1/60000" and int(video["nb_frames"]) == count,
            f"Unexpected clock or length in {path.name}")
    # Packet order may differ from display order because of B frames.
    times = sorted(int(p["pts"]) for p in info["packets"])
    require(times == list(range(0, 500 * count, 500)), f"Broken cadence in {path.name}")


def encode(exe, start, stop, clip):
    env = os.environ.copy()
    env.pop("METAMORPH_INK", None)
    env.update(BUBBLES="", SHAPE="2", SURGE="A", BIRD="3", WING="3", DUET="3")
    with sp.Popen([exe, str(start), str(stop)], stdout=sp.PIPE, env=env) as process:
        try:
            sp.run([*FF, *ENCODE, clip], stdin=process.stdout, check=True)
        finally:
            process.stdout.close()
        require(process.wait() == 0, f"Renderer failed at section starting {start}")
    verify_video(clip, stop - start)


def mux(folder, sections, raw):
    manifest = folder / "clips.ffconcat"
    lines = ["ffconcat version 1.0"]
    for start, stop, clip in sections:
        lines.extend([f"file {clip.name}", f"duration {(stop - start) / FPS:.9f}"])
    manifest.write_text("\n".join(lines) + "\n")
    movie = folder / "master.mov"
    sp.run([*FF, "-f", "concat", "-auto_convert", "0", "-i", manifest,
            "-f", "s24le", "-ar", "48000", "-ac", "2", "-i", raw,
            "-map", "0:v:0", "-map", "1:a:0", "-c:v", "copy", "-c:a", "pcm_s24le",
            *CLOCK, "-movflags", "+faststart+write_colr", "-metadata", "title=Metamorph",
            movie], check=True)
    verify_video(movie, FRAMES)
    digest = sp.check_output([*FF, "-i", movie, "-map", "0:a:0", "-c:a", "pcm_s24le",
                              "-f", "md5", "-"], text=True).strip()
    require(digest == "MD5=" + MD5, "Muxed PCM checksum mismatch.")
    return movie


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("music", type=Path, nargs="?", default=ROOT / "Metamorph.flac")
    parser.add_argument("--output", type=Path, default=ROOT / "renders/Metamorph_v12_4K120_PCM24.mov")
    parser.add_argument("--jobs", type=int, choices=[1, 2], default=1,
                        help="Concurrent sections, each with four render and six encoder threads.")
    args = parser.parse_args()
    if platform.system() != "Linux" or platform.machine() != "x86_64":
        parser.error("This helper targets x86-64 Linux. Use render.py --mode 4k120 here.")
    out = args.output.resolve()
    if out.suffix.lower() != ".mov" or out.exists():
        parser.error("Choose a new .mov destination.")
    if not args.music.is_file():
        parser.error("Supply the complete 48 kHz stereo FLAC.")
    out.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix=".master-", dir=out.parent) as tmp:
        folder = Path(tmp)
        raw = folder / "track.s24"
        decode_audio(args.music.resolve(), raw)
        print("Audio verified. Building the v12 renderer.", flush=True)
        exe = build(folder)
        sections = [(i, min(i + STEP, FRAMES), folder / f"part{i:05}.mp4")
                    for i in range(0, FRAMES, STEP)]

        def render_lane(lane):
            for start, stop, clip in sections[lane::args.jobs]:
                encode(exe, start, stop, clip)
                print(f"Verified frames {start}–{stop - 1}", flush=True)

        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            list(pool.map(render_lane, range(args.jobs)))
        movie = mux(folder, sections, raw)
        # Publish only a verified result, without replacing an existing path.
        os.link(movie, out)
    print(f"Verified {FRAMES} frames and PCM MD5 {MD5}\n{out}")


if __name__ == "__main__":
    main()
