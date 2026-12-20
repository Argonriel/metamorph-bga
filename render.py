#!/usr/bin/env python3
"""Metamorph — deterministic full-song render, no Python dependencies."""
import shutil, argparse, hashlib, os, subprocess as sp, tempfile, math
from pathlib import Path
ROOT=Path(__file__).resolve().parent
SAMPLES=11405357
CHECKSUM="3c4d4fc78a7d537c985e965ac62c27d3"
DURATION=SAMPLES/48000
p=argparse.ArgumentParser(description=__doc__)
p.add_argument("music", nargs="?", type=Path, default=ROOT/"Metamorph.flac")
p.add_argument("--mode",choices=["draft","hd","4k","hd120","4k120"],default="hd")
p.add_argument("--start",type=float,default=0.,help="seconds from the beginning")
p.add_argument("--end",type=float,default=DURATION,help="seconds from the beginning")
p.add_argument("--still",nargs="+",type=float,help="write PNGs at these seconds instead")
p.add_argument("--output",type=Path,help="path of the output movie")
p.add_argument("--rebuild",action="store_true")
p.add_argument("--reflection",type=int,choices=[1,2,3,4],default=2)
p.add_argument("--shape",type=int,choices=[1,2],default=2)
p.add_argument("--bubbles",choices=["AC","A","B","C","D"],default="AC")
p.add_argument("--duet",choices=["A","B","high"],default="high",help="The default uses the treble score. A/B restore the two earlier regular patterns.")
p.add_argument("--surge",choices=list("ABC"),default="A",help="Transition into daylight: A scores the wave, B breaks the surface, C passes through the curl.")
p.add_argument("--whorl",choices=list("ABCDEF"),default="B",help="The default uses the original full-song spiral and fish transition.")
args=p.parse_args()
music=args.music.resolve()
if not (0 <= args.start < args.end <= DURATION+1.e-8):p.error("Time range outside 0–237.611604 s.")
if args.still and not all(0<=t<=DURATION+1.e-8 for t in args.still):p.error("Invalid still time.")
if not args.still and not music.is_file():p.error("Supply the original FLAC or use --still.")
mode=args.mode
big=mode.startswith("4k")
speed=120 if "120" in mode else 60
w=3840 if big else 960 if mode=="draft" else 1920
h=w*9//16
a=round(args.start*speed)
b=min(math.ceil(DURATION*speed),math.ceil(args.end*speed-1.e-8))
if b<=a:p.error("No frames in the requested interval.")
suffix=".mov" if big else ".mp4"
tag="" if (a==0 and b==math.ceil(DURATION*speed)) else "_%d-%d"%(a,b)
tag+=f"_{args.duet}_surge{args.surge}_whorl{args.whorl}"
out=(args.output or ROOT/"renders"/("Metamorph_v12_"+mode+tag+suffix)).resolve()
if out.suffix.lower()!=suffix:p.error("Use "+suffix+" for this mode")
os.chdir(ROOT)
Path("work").mkdir(exist_ok=True)
out.parent.mkdir(parents=True,exist_ok=True)
keys=[args.whorl]
variants=[ROOT/"takes"/k for k in keys]
exe=ROOT/"work"/("film_"+"_".join(keys))
inputs=[*Path("src").glob("*"),*(f for path in variants for f in path.glob("*")),Path("build.sh"),Path("render.py")]
if args.rebuild or not exe.exists() or max(f.stat().st_mtime for f in inputs)>exe.stat().st_mtime:
    with tempfile.TemporaryDirectory(dir=ROOT/"work") as td:
        sub=Path(td)/"src"
        shutil.copytree(ROOT/"src",sub)
        for variant in variants:
            if variant.exists():
                for override in variant.iterdir():
                    if override.suffix in [".cpp",".h"]:shutil.copy(override,sub/override.name)
        sp.run(["bash",str(ROOT/"build.sh"),str(exe)],cwd=td,check=True)
env=os.environ.copy()
env.pop("METAMORPH_INK",None)
env["BUBBLES"]="" if args.bubbles=="AC" else args.bubbles
env["SHAPE"]=str(args.shape)
env.update(SURGE=args.surge, BIRD="3", WING="3", DUET={"A":"1","B":"2"}.get(args.duet,"3"))
cmd=[str(exe),str(w),str(args.reflection)]
if args.still:
    for t in args.still:
        n=str(t); sp.run(cmd+[n],env=env,check=True)
        dest=out.parent/f"Metamorph_v12_{n}_{w}_{args.duet}_surge{args.surge}_whorl{args.whorl}.png"
        Path("work",str(args.reflection)+n+".png").replace(dest)
        print(dest)
    raise SystemExit
if out.exists():p.error("Output already exists. Set --output or rename the previous render.")
ff=["ffmpeg","-nostdin","-hide_banner","-v","error"]
with tempfile.TemporaryDirectory(dir=out.parent) as tmp:
    folder=Path(tmp)
    raw=folder/"full.s24"
    dec=sp.run(ff+["-i",str(music),"-map","0:a:0","-ar","48000","-ac","2","-c:a","pcm_s24le","-f","s24le",str(raw)],stderr=sp.PIPE)
    if not raw.exists() or raw.stat().st_size!=6*SAMPLES or hashlib.md5(raw.read_bytes()).hexdigest()!=CHECKSUM:
        raise SystemExit(dec.stderr.decode(errors="replace")+"\nAudio mismatch. Use the full, original 48 kHz stereo FLAC.")
    print("Audio verified, 11,405,357 samples per channel.",flush=True)
    if dec.stderr or dec.returncode:print("The decoder reported a warning. All PCM samples match the original STREAMINFO MD5.",flush=True)
    dest=folder/("film"+suffix)
    level="6.0" if big and speed==120 else "5.2" if big else "5.2" if speed==120 else "4.2"
    codec=["-c:v","libx264","-profile:v","high","-level:v",level,"-preset","veryfast","-threads","7",
           "-crf","14.5" if big else "15.5","-g",str(2*speed),"-fps_mode","passthrough"]
    if big:codec+=["-maxrate","166M","-bufsize","180M"]
    opts=["-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709","-color_range","tv",
          "-video_track_timescale","60000","-movie_timescale","60000","-movflags","+faststart+write_colr","-metadata","title=Metamorph"]
    filt="scale=in_range=pc:out_range=tv:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int,format=yuv420p,setsar=1"
    first,last=a*(48000//speed),min(SAMPLES,b*(48000//speed))
    sound=["-af","atrim=start_sample=%d:end_sample=%d,asetpts=PTS-STARTPTS"%(first,last)]
    sound+=["-c:a","pcm_s24le"] if big else ["-c:a","aac","-b:a","320k"]
    encode=ff+["-stats","-f","rawvideo","-pix_fmt","bgr0","-video_size",f"{w}x{h}","-framerate",str(speed),"-i","-",
              "-f","s24le","-ar","48000","-ac","2","-i",str(raw),"-map","0:v","-map","1:a","-filter_threads","2","-vf",filt]+codec+sound+opts+[str(dest)]
    with sp.Popen(cmd+["render",str(a),str(b),str(speed)],stdout=sp.PIPE,env=env) as proc:
        try:sp.run(encode,stdin=proc.stdout,check=True)
        finally:proc.stdout.close()
        if proc.wait():raise SystemExit("Rendering failed")
    frames=int(sp.check_output(["ffprobe","-v","error","-select_streams","v:0","-show_entries","stream=nb_frames","-of","csv=p=0",str(dest)]))
    if frames!=b-a:raise SystemExit("Frame count failed")
    dest.replace(out)
print(out)
