wpp386 /mf -fospk.obj app_spkt.cpp
wpp386 /mf -fokeys.obj app_keys.cpp
wpp386 /mf -fovid.obj app_vid.cpp
wpp386 /mf -fomp3.obj app_mp3.cpp
wpp386 /mf app_phys.cpp
wpp386 /mf /xr app_gltf.cpp
wpp386 /mf app_img.cpp
wpp386 /mf app_mpg.cpp
wpp386 /mf /xr -fos.obj string.cpp
wpp386 /mf /xr cgltfa.cpp
wpp386 /mf /xr vector.cpp
wpp386 /mf /xr matrix.cpp
wpp386 /mf /xr quaternn.cpp
wpp386 /mf -fosb.obj sndblstr.cpp
wpp386 /mf -fogl.obj glimpl.cpp
wpp386 /mf -foi1.obj imgui.cpp
wpp386 /mf -foi2.obj imguigl.cpp
wpp386 /mf -foo.obj object.cpp
wpp386 /mf -fosp.obj speaker.cpp
wpp386 /mf -fod.obj dos.cpp
wpp386 /mf -fof.obj filedlg.cpp
wpp386 /mf -foe.obj glega.cpp
wpp386 /mf -foc.obj cursor.cpp
wpp386 /mf image.cpp
wpp386 /mf charset.cPP
wpp386 /mf keymtrix.cpp
wpp386 /mf mpeg1.cpp
wpp386 /mf -fottf.obj truetype.cpp
wpp386 /mf app_ttf.cpp
wpp386 /mf -foogg.obj app_ogg.cpp
wpp386 /mf -fotile.obj app_tile.cpp
wpp386 /mf -foapp_zip.obj app_zip.cpp 
wpp386 /mf -foz.obj miniz.cpp
wpp386 /mf -fosa2.obj app_sa2.cpp
wpp386 /mf -fosa.obj sa2.cpp
wpp386 /mf -foapp_ldir.obj app_ldir.cpp 
wpp386 /mf -foas.obj app_scal.cpp 
wpp386 /mf -foacsv.obj app_csv.cpp 
wpp386 /mf -foautf8.obj app_utf8.cpp 
wpp386 /mf -foajson.obj app_json.cpp 
wcl.exe APP_SPPL.C
wcl.exe APP_C.CPP
wcl386 /mf APP_SVG.CPP GLIMPL.CPP
wlink @appkeys.lnk OPTION QUIET OPTION STack = 65536 NAME APP_KEYS.EXE
wlink @appvid.lnk OPTION QUIET OPTION STack = 65536 NAME APP_VID.EXE
wlink @appspkt.lnk OPTION QUIET OPTION STack = 65536 NAME APP_SPKT.EXE
wlink @appgltf.lnk OPTION QUIET OPTION STack = 65536 NAME APP_GLTF.EXE
wlink FILE gl.obj FILE app_phys.obj OPTION QUIET OPTION STack = 65536 NAME APP_PHYS.EXE
wlink FILE sb.obj FILE mp3.obj FILE c.obj OPTION QUIET OPTION STack = 65536 NAME APP_MP3.EXE
wlink FILE sb.obj FILE ogg.obj FILE c.obj OPTION QUIET OPTION STack = 65536 NAME APP_OGG.EXE
wlink @appttf.lnk OPTION QUIET OPTION STack = 65536 NAME APP_TTF.EXE
wlink @appimg.lnk OPTION QUIET OPTION STack = 65536 NAME APP_IMG.EXE
wlink @appmpg.lnk OPTION QUIET OPTION STack = 65536 NAME APP_MPG.EXE
wlink FILE gl.obj FILE tile.obj OPTION QUIET OPTION STack = 65536 NAME APP_TILE.EXE
wlink @appzip.lnk OPTION QUIET OPTION STack = 65536 NAME APP_ZIP.EXE
wlink FILE sa2.obj FILE sa.obj FILE sb.obj OPTION QUIET OPTION STack = 65536 NAME APP_SA2.EXE
wlink FILE app_ldir.obj FILE d.obj FILE s.obj FILE o.obj OPTION QUIET OPTION STack = 65536 NAME APP_LDIR.EXE
wlink FILE as.obj FILE image.obj OPTION QUIET OPTION STack = 65536 NAME APP_SCAL.EXE
wlink @appcsv.lnk OPTION QUIET OPTION STack = 65536 NAME APP_CSV.EXE
wlink @apputf8.lnk OPTION QUIET OPTION STack = 65536 NAME APP_UTF8.EXE
wlink @appjson.lnk OPTION QUIET OPTION STack = 65536 NAME APP_JSON.EXE
@echo off
del keys.obj
del spk.obj
del vid.obj
del mp3.obj
del sb.obj
del gl.obj
del i1.obj
del i2.obj
del o.obj
del s.obj
del sp.obj
del d.obj
del f.obj
del e.obj
del c.obj
del app_sppl.obj
del app_phys.obj
del app_gltf.obj
del app_img.obj
del app_mpg.obj
del cgltfa.obj
del vector.obj
del matrix.obj
del quaternn.obj
del image.obj
del charset.obj
del keymtrix.obj
del mpeg1.obj
del ttf.obj
del app_ttf.obj
del ogg.obj
del tile.obj
del app_svg.obj
del glimpl.obj
del app_zip.obj
del z.obj
del sa.obj
del sa2.obj
del app_ldir.obj
del as.obj
del app_c.obj
del acsv.obj
del autf8.obj
del ajson.obj
