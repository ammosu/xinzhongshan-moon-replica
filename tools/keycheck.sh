#!/bin/bash
# 影片版不變的檢查，兩項同時跑（約 10 秒）：
# 1. 影片版前處理後的原始碼（去空白）與開工前 00ee4d1 相同；2. 重算 8 個關鍵格，與 out/base_key/sha.txt 逐位元相同
cd "$(dirname "$0")/.."||exit 1;d=out/scratch/keycheck;b=out/scratch/base_src;mkdir -p $d;rm -f $d/*.png
(if [ ! -e $b/src/render.cpp ];then mkdir -p $b;git archive 00ee4d1 src shaders|tar x -C $b;fi
 h(){ g++ -std=gnu++20 -E -P -I/usr/include/freetype2 -DSHADER_DIR='""' $1/src/render.cpp|tr -d '[:space:]'|sha256sum|cut -c1-16;}
 s(){ for f in trace finish live;do glslc --target-env=vulkan1.2 -E $1/shaders/$f.comp|sed '/^#line/d'|tr -d '[:space:]';done|sha256sum|cut -c1-16;}
 x=$(h $b);y=$(h .);[ "$x" = "$y" ]&&echo "原始碼相同 $x"||echo "原始碼不同 FAILED $x $y";x=$(s $b);y=$(s .);[ "$x" = "$y" ]&&echo "著色器相同 $x"||echo "著色器不同 FAILED $x $y")&
./build/render --seq $d --list 0,170,340,510,680,850,1020,1199 --spp 16 >/dev/null 2>&1;(cd $d&&sha256sum -c ../../base_key/sha.txt 2>&1|awk '/OK/{n++}!/OK/{print}END{print "關鍵格相同 " n+0 "/8"}');wait
