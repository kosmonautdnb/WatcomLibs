gpp -c -O3 -ospk.obj app_spkt.cpp
gpp -c -O3 -okeys.obj app_keys.cpp
gpp -c -O3 -ovid.obj app_vid.cpp
gpp -c -O3 -ogl.obj glimpl.cpp
gpp -c -O3 -oi1.obj imgui.cpp
gpp -c -O3 -oi2.obj imguigl.cpp
gpp -c -O3 -oo.obj object.cpp
gpp -c -O3 -os.obj string.cpp
gpp -c -O3 -osp.obj speaker.cpp
gpp -c -O3 -od.obj dos.cpp
gpp -c -O3 -of.obj filedlg.cpp
gpp -c -O3 -oe.obj glega.cpp
gpp -c -O3 -op.obj app_phys.cpp
gpp -c -O3 -osndblstr.obj sndblstr.cpp
gpp -c -O3 -oapp_mp3.obj app_mp3.cpp
gpp -c -O3 -oc.obj cursor.cpp
gpp -c -O3 -oapp_gltf.obj app_gltf.cpp
gpp -c -O3 -oapp_img.obj app_img.cpp
gpp -c -O3 -oapp_mpg.obj app_mpg.cpp
gpp -c -O3 -ocgltfa.obj cgltfa.cpp
gpp -c -O3 -ovector.obj vector.cpp
gpp -c -O3 -omatrix.obj matrix.cpp
gpp -c -O3 -oquaternn.obj quaternn.cpp
gpp -c -O3 -oimage.obj image.cpp
gpp -c -O3 -ocharset.obj charset.cpp
gpp -c -O3 -okeymtrix.obj keymtrix.cpp
gpp -c -O3 -omp.obj mpeg1.cpp
gpp -c -O3 -ottf.obj truetype.cpp
gpp -c -O3 -oapp_ttf.obj app_ttf.cpp
gpp -c -O3 -oogg.obj app_ogg.cpp
gpp -c -O3 -otile.obj app_tile.cpp
gpp -c -O3 -osvg.obj app_svg.cpp
gpp -c -O3 -oapp_zip.obj app_zip.cpp 
gpp -c -O3 -oz.obj miniz.cpp
gpp -c -O3 -osa.obj sa2.cpp
gpp -c -O3 -osa2.obj app_sa2.cpp
gpp -c -O3 -oapp_ldir.obj app_ldir.cpp
gpp -c -O3 -oapp_scal.obj app_scal.cpp
gpp -c -O3 -oapp_csv.obj app_csv.cpp
gpp -c -O3 -oapp_utf8.obj app_utf8.cpp
gpp -c -O3 -oapp_json.obj app_json.cpp
gpp -o APP_C.EXE app_c.cpp
gpp -o APP_KEYS.EXE gl.obj keys.obj keymtrix.obj
gpp -o APP_VID.EXE gl.obj e.obj vid.obj
gpp -o APP_SPKT.EXE gl.obj i1.obj i2.obj o.obj s.obj sp.obj d.obj f.obj e.obj spk.obj
gpp -o APP_SPPL.EXE app_sppl.c
gpp -o APP_PHYS.EXE gl.obj p.obj
gpp -o APP_MP3.EXE sndblstr.obj app_mp3.obj c.obj
gpp -o APP_OGG.EXE sndblstr.obj ogg.obj c.obj
gpp -o APP_GLTF.EXE app_gltf.obj s.obj o.obj cgltfa.obj vector.obj matrix.obj quaternn.obj image.obj charset.obj keymtrix.obj gl.obj
gpp -o APP_IMG.EXE app_img.obj charset.obj image.obj gl.obj
gpp -o APP_MPG.EXE app_mpg.obj mp.obj gl.obj sndblstr.obj
gpp -o APP_TTF.EXE app_ttf.obj ttf.obj gl.obj
gpp -o APP_TILE.EXE tile.obj gl.obj
gpp -o APP_SVG.EXE svg.obj gl.obj
gpp -o APP_ZIP.EXE app_zip.obj z.obj s.obj o.obj d.obj
gpp -o APP_SA2.EXE sa.obj sa2.obj sndblstr.obj
gpp -o APP_LDIR.EXE s.obj d.obj o.obj app_ldir.obj
gpp -o APP_SCAL.EXE app_scal.obj image.obj
gpp -o APP_CSV.EXE app_csv.obj s.obj gl.obj i1.obj i2.obj o.obj
gpp -o APP_UTF8.EXE app_utf8.obj s.obj gl.obj i1.obj i2.obj o.obj
gpp -o APP_JSON.EXE app_json.obj s.obj gl.obj i1.obj i2.obj o.obj
@echo off
del keys.obj
del spk.obj
del vid.obj
del gl.obj
del i1.obj
del i2.obj
del o.obj
del s.obj
del sp.obj
del d.obj
del f.obj
del e.obj
del p.obj
del sndblstr.obj
del app_mp3.obj
del c.obj
del mp.obj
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
del app_ttf.obj
del ttf.obj
del ogg.obj
del tile.obj
del svg.obj
del app_zip.obj
del z.obj
del sa.obj
del sa2.obj
del app_ldir.obj
del app_scal.obj
del app_csv.obj
del app_utf8.obj
del app_json.obj
