#!/bin/bash
# 封裝：final.mp4 與左右對照（<28 MB）；兩支平行。RGB→YUV 明確用 bt709 並寫進標記（只做格式轉換，不調色）
F=${1:-out/frames}
T="-colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv"
Y="scale=out_color_matrix=bt709:out_range=tv:flags=bicubic+accurate_rnd+full_chroma_int,format=yuv420p"
ffmpeg -y -loglevel error -framerate 30 -i $F/%04d.png -vf "$Y" $T -c:v libx264 -preset fast -crf 17 -threads 5 -movflags +faststart out/scratch/final.tmp.mp4 && mv out/scratch/final.tmp.mp4 out/final.mp4 &
ffmpeg -y -loglevel error -i ref/clip.mp4 -framerate 30 -i $F/%04d.png -filter_complex "[0:v]fps=30,scale=540:960:in_color_matrix=bt709:in_range=pc,format=gbrp[a];[1:v]scale=540:960,format=gbrp[b];[a][b]hstack,$Y" $T -an -c:v libx264 -preset fast -b:v 5000k -maxrate 6000k -bufsize 8M -threads 5 out/scratch/sbs.tmp.mp4 && mv out/scratch/sbs.tmp.mp4 out/side_by_side.mp4 &
wait
