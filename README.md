# WatcomLibs
Some useful libraries converted to WatcomC++ 11.0 (+OpenWatcom,+DJGPP).
All the libraries had to be slightly adapted due to the "different" WatcomC++ mechanics.

This should primarily serve as a starting point for your WatcomC++ FreeDOS experiments/projects. There aren't many WatcomC++ + FreeDOS sources available online yet. I've tried to gather some new and useful content and promote my DOS OpenGL implementation "WatcomGL".

The "apps" are mostly of inferior quality and should only serve as a starting point for own implementations/experiments.

This repository lives at: https://github.com/kosmonautdnb/WatcomLibs.git  

DOS is case agnostic. Filenames are upper case because it's DOS default.

## WatcomGL / OpenGL
https://github.com/kosmonautdnb/WatcomGL
- GL.h  - an OpenGL subset with fixed function pipeline, except projective textures, with some glu functions and Vesa/VGA support  
- GLIMPL.cpp - complete OpenGL implementation  

## ImGui v1.43 included and working
The original ImGui repository:  
https://github.com/ocornut/imgui (not required here)  

- GL.H  (WatcomGL)
- GLIMPL.CPP (WatcomGL)
- IMCONFIG.H  
- IMGUI.CPP  
- IMGUI.H  
- IMGUIGL.CPP  
- IMGUIGL.HPP
- STBRECT.HPP
- STBTTF.HPP
- STBTEXT.HPP

ImGui DOS Demo:
- IMGUIDMO.CPP
- IMGUIDMO.BAT (WatcomC++)
- IMDJGPP.BAT (DJGPP)

#### &emsp;ImGui howto:
  
&emsp;#include "gl.h"  
&emsp;#include "imguigl.hpp"  

&emsp;// be aware to take mouseX, mouseY, mouseButtons. currentKey and so on from imguigl.hpp  

&emsp;void main() {  
&emsp;&emsp;glVesa(640,480,32);  
&emsp;&emsp;InitImGui(640, 480);  
&emsp;&emsp;while(true) {  
&emsp;&emsp;&emsp;ImGuiNewFrame();  
&emsp;&emsp;&emsp;ImGui::Begin("default window");  
&emsp;&emsp;&emsp;if (ImGui::Button("button1##b1")) {} ImGui::SameLine();  if (ImGui::Button("button2##b2")) {}  
&emsp;&emsp;&emsp;ImGui::End();  
&emsp;&emsp;&emsp;glClearColor(0.1f,0.2f,0.3f,1);  
&emsp;&emsp;&emsp;glClear(GL_COLOR_BUFFER_BIT);  
&emsp;&emsp;&emsp;ImGui::Render();  
&emsp;&emsp;&emsp;glRefresh();  
&emsp;&emsp;}  
&emsp;&emsp;glDone();  
&emsp;}  

**try IMGUIDMO.BAT for WatcomC** and **IMDJGPP.BAT for DJGPP**

Here is a Youtube video of Dear ImGui at work on FreeDOS:  
https://www.youtube.com/watch?v=eVba98jsNVs  

## Some basic types
- ARRAY.HPP - a bit like std::vector  
- HASHMAP.HPP - a bit like std:map   
- MATRIX.HPP - some 3d matrix stuff    
- OBJECT.HPP - a bit like "java"  
- PAIR.HPP - a bit like std::pair  
- RANDOM.HPP - some basic "dependend random"
- SET.HPP - a bit like std::set
- SPOINTER.HPP - a tiny smart pointer, maybe like std::shared_ptr<TYPE>() or something.
- STRING.HPP - a bit like std::string  
- TYPES.HPP - a bit like "stdint"   
- VECTOR.HPP - some 3d vector stuff (w is handled differently than xyz)
- QUATERNN.HPP - a simple Quaternion class, mainly for interpolated rotations.  

## Some useful applications
**Use APPDJGPP.BAT to build the APPs with DJGPP and APPWAT.BAT to build the APPs with WatcomC/OpenWatcom.**
- APP_C.CPP - a very very simple calculator (by generating code for the c-compiler)
- APP_GLTF.CPP - a 3D model viewer for GLB/GLTF files, also supporting animations and skinning.
- APP_IMG.CPP - a simple image / picture viewer.
- APP_JSON.CPP - a simple json viewer. You need a good .ttf font to use it.
- APP_LDIR.CPP - a simple recursive long filename dir command to look for file extensions.
- APP_KEYS.CPP - outputs the Keyboard Scancodes of the input key.
- APP_MP3.CPP - Let's you play MP3 files via the Sound Blaster Interface (SBEMU tested, works).
- APP_MPG.CPP - a mpeg1 video player. Features Sound Blaster sound.
- APP_OGG.CPP - Let's you play OGG/Vorbis files via the Sound Blaster Interface (SBEMU tested, works).
- APP_PHYS.CPP - tiny app to test the 2D physics library "Physac", use the mouse and mouse buttons.
- APP_SA2.CPP - Surprise!Productions Adlib Tracker 2.0 Soundblaster replayer. Tracker: https://www.pouet.net/prod.php?which=70029
- APP_SCAL.CPP - A 2 times upscaling of an image using the SuperXBR pixel art scaling algorithm.
- APP_SPKT.CPP - a very rudimentary pc beeper tracker, not reprogramming the timerfrequency and just one voice at a time. Very simple export format. (**too slow for DosBOX**)
- APP_SPPL.C - a simple C program, a simple replayer for tunes exported by Speaker Tracker. (WatcomC in real mode around 24Kb).
- APP_SVG.CPP - a very basic loading of an SVG (Vector Graphics) image and displaying it.
- APP_TILE.CPP - a simple tilemap editor template, which may be used to edit tilemaps using STBTILED.HPP (stb_tilemap_editor.h)
- APP_TTF.CPP - a truetype (.ttf) font viewer.
- APP_UTF8.CPP - a simple graphical UTF8 text viewer. But you need a .ttf font for it.
- APP_VID.CPP - tests some of the WatcomGL video modies.
- APP_ZIP.CPP - a zip program that compresses the contents of a folder recursive and with long filenames.
- DEMOSNG1.SPK - a Speaker Tracker Demo Tune by 5tarbuck.
- DEMOSNG1.RAW - a Speaker Tracker exported Tune by 5tarbuck that can be played e.g. with APP_SPPL.C.

## Some useful classes
- CHARSET.HPP - a tiny font to be rendered per pixel
- CGLTF - a gltf loader https://github.com/jkuhlmann/cgltf
- CGLTFA - simple and fast coded GLTF scene object and skinning displayer
- COLL.HPP - simple collisions (includes capsules, velocity stretched spheres).
- CORNERS.HPP - Haris/Noble corner detection.
- CURSOR.HPP - BIOS Text Cursor Set/Get (e.g. for printf).
- DELAUNTR.HPP - 2D Delaunator derived from https://github.com/delfrrr/delaunator-cpp.git
- DELAUTST.CPP - 2D Delaunay triangulation test program. (Delaunator)
- DELAUTST.BAT - Builds 2D Delaunay triangulation test. (Delaunator)
- DOS.HPP - easy access to DOS functionality, comes with long file name support for WatcomC/OpenWatcom, DJGPP already has that.
- ENC_H264.HPP - an h264 encoder (with .cpp example). MINIH264. https://github.com/lieff/minih264 (ffmpeg -i your_file.h264 -vcodec copy output.mkv) or use minimp4.cpp
- FILEDLG.HPP - a DOS file dialog window written for IMGUI  
- GENANN.HPP - a simple neural net. https://github.com/codeplea/genann
- GLEGA.HPP - display WatcomGL in 16 Colors EGA modes instead of Vesa or VGA.
- GLRECORD.HPP - lets you record the whole OpenGL state per frame and render it to a H264 MP4.
- GTFLOG.CPP - just a temporary / very simple logger for CGLTF file structure.
- HMAP.HPP - a homography mapper that maps a 2d polygon onto a 2d polygon by a perspective 3d matrix.
- IMAGE.HPP - Image loading/saving/resizing PNG,JPG,BMP,TGA,GIF,PSD and others
- JOMPEG.HPP - A rudimentary mpeg1 encoder. https://github.com/yui0/slibs
- JSONREAD.HPP - a json reader https://github.com/rafagafe/tiny-json  
- JSONWRT.HPP - a json writer https://github.com/rafagafe/tiny-json  
- KEYMTRX.HPP - direct access to the keyboard matrix (for WatcomC and DJGPP) 
- MARCHING.HPP - Marching Cubes and Marching Tetraeders.
- MD4C.HPP - A markdown .md parser (not renderer) https://github.com/mity/md4c
- MD5.HPP - A public domain MD5 checksum generator https://github.com/galenguyer/md5
- MINIMP3.HPP - A mp3 decoder  https://github.com/lieff/minimp3  
- MINIMP4.HPP - A mp4 muxer/demuxer (e.g. for h264 movies) https://github.com/lieff/minimp4
- MINIZ.HPP - A mini version of the ZLib, so to say. Zip compression+decompression  https://github.com/richgel999/miniz
- MPEG1.HPP - mpeg1 wrapper for PLMPEG.hpp
- NANOSVG.HPP - a SVG (Vector Graphics) loader // https://github.com/memononen/nanosvg
- NSVGRAST.HPP - a SVG (Vector Graphics) renderer // https://github.com/memononen/nanosvg
- OCTREE.HPP - a more or less diletantic Octree but it paints with occlusion culling. Here around 2mio polygons.
- OPENGLFX.HPP - Some post processing OpenGL effects like antialiasing(FXAA(https://www.geeks3d.com/20110405/fxaa-fast-approximate-anti-aliasing-demo-glsl-opengl-test-radeon-geforce/ )), toon shader, motion blur, bloom, SSAO  
- PARSON.HPP - another json reader/writer https://github.com/kgabis/parson
- PCXLBML.HPP - a simple PCX and LBM loader supporting many subsets of these formats. (Source somehow converted from: https://github.com/RyandracusCodesGames/AGIDL)
- PHYSAC - a tiny, 2D physics library (demo in app_phys.cpp) https://github.com/victorfisac/Physac
- PLMPEG.HPP - MPEG1 (Video/Sound) Replay Single Header library https://github.com/phoboslab/pl_mpeg  
- PSDIMAGE.HPP - simple PhotoShop PSD loader featuring layers  (PSD image loader by DrPetter)  
- RANS.HPP - public domain Range Asymmetric Numeral System Compressor/Decompressor(Something like Huffman) by Ryg. https://github.com/rygorous/ryg_rans (may be patented by wrong persons)
- REGEX.HPP - a tiny almost complete regular expression library https://github.com/ximtech/Regex
- SA2.HPP - Surprise!Productions AdlibTracker 2.0 replayer. Tracker can be found here: https://www.pouet.net/prod.php?which=70029
- SMATH.HPP - Some string math functions. Maybe not usable at all..
- SMPLOBJL.HPP - a basic/tiny wavefront .OBJ/.MTL mesh loader  
- SNDBLSTR.HPP - Simple Sound Blaster 2.0 sample playback. Mainly done for testing SBEMU.
- SPEAKER.HPP - speaker sample playback, and current time lookup with finer granularity  
- SPRITE.HPP - a sprite (and 3D sphereParticle/ball) renderer compatible with WatcomGL  
- SPRTEOBJ - a billboard "class" to render an object 3D/rotated to a billboard and blit the billboard onto the scene.
- STBIMAGE.HPP - loader for different image formats. Like PNG,JPG,BMP,TGA,GIF,PSD. Wrapped in image.hpp  https://github.com/nothings/obbg/tree/master/stb  
- STBIMGRS.HPP - a image rescale library (many filters)  https://github.com/nothings/obbg/tree/master/stb  
- STBIMGWR.HPP - writer for different image formats. Like PNG,JPG,BMP,TGA. Wrapped in image.hpp  https://github.com/nothings/obbg/tree/master/stb  
- STBPERLIN.HPP - 3D Perlin Noise and fractal brownian motion (fbm) Noise. For "position dependend" random. https://github.com/nothings/obbg/tree/master/stb  
- STBTEXT.HPP - Text editor basics  https://github.com/nothings/obbg/tree/master/stb
- STBTILED.HPP - a little tilemap editor template.  https://github.com/nothings/obbg/tree/master/stb  
- STBTTF.HPP - Truetype text/font renderer  https://github.com/nothings/obbg/tree/master/stb  
- STBRECT.HPP - Texture atlas generator  https://github.com/nothings/obbg/tree/master/stb  
- STBOGG.HPP - STB_Vorbis.h to decode OGG (sound) files. https://github.com/nothings/obbg/tree/master/stb  
- STBPRINT.HPP - STB_SPRINTF.h some good replacements for snprintf/vsprintf etc. https://github.com/nothings/obbg/tree/master/stb  
- SUMARETB.HPP - (float) Summed Area Table / Integral Image
- SUPERXBR.HPP - The SuperXBR pixel art scaling algorithm https://github.com/janert/pixelscalers
- TEXTURES.HPP - a basic "texture cache"  
- TINYEXPR.HPP - a math expression solver (string input)  https://github.com/codeplea/tinyexpr  
- TRUETYPE.HPP - true type font rendering (also in OpenGL). Wraping of STBTTF.HPP  
- TSPLINE.HPP - a advanced spline evaluation/rendering library https://github.com/msteinbeck/tinyspline
- UTF8.HPP - a UTF8 String manipulation lib. Like the C strcmp,strcpy etc. functions. https://github.com/sheredom/utf8.h
- UFBX.HPP - an .fbx loader, however too big for WatcomC to diggest/compile https://github.com/ufbx/ufbx
- VALVETXT.HPP - can be used to transform a big black white bitmap into a tiny texture whilst maintaining the shapes and been rendering very fast (just alpha_test on).
- XML.HPP a single header xml parser https://github.com/mrvladus/xml.h  

### WatcomC with 256 MB of memory instead of the 32 MB with Dos4gw

**WatcomC also features 256MB with DOS4GW when used with SBEMUs HDPMI32i DPMI host, or maybe its JEMMEX.**

Maybe use PMODE/W (you can utilize around 256MB of memory this way)

PMODE/W is public domain since many years.

PMODE/W config.sys:

DEVICE=C:\_DOS_\BIN\HIMEMX.exe

DEVICE=C:\_DOS_\BIN\JEMM386.exe  /SB /MAX=262144

/MAX=262144 means 256MB may be available.

pmwsetup.exe to patch your PMODE/W program (V64 and A64 are maximum and mean 256 MB memory accessible):

pmwsetup.exe /M0 /B0 /A64 /V64 /P1024 myprg.exe

/M0 helps in running with DPMI hosts like HDPMI32I

Here a pmodew.lnk file:

system begin pmodew
    option osname='PMODE/W'
    libpath %WATCOM%\lib386
    libpath %WATCOM%\lib386\dos
    op stub=_build\pmodew.exe
    format os2 le
end

to be used this way:

wlink @pmodew.lnk @mylink.lnk OPTION QUIET OPTION STack = 65536 NAME myexe.exe


The original WatcomLibs repository lives at: https://github.com/kosmonautdnb/WatcomLibs.git
