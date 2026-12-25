"""disegno_viste.py — straight front and rear views of the Panda at the drawings' scale, 8 dots a point (disegno.py --check).

    blender -b --factory-startup --python remaster/tools/disegno_viste.py -- <panda.glb> <out dir>
"""
import bpy, os, sys
from mathutils import Vector
src, out = sys.argv[sys.argv.index("--") + 1:]
SCALE = 95.5 * 8                              # dots a metre; the ground (0.01 m) is the bottom of row 186
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.gltf(filepath=src)
s = bpy.context.scene
engines = [e.identifier for e in s.render.bl_rna.properties["engine"].enum_items]
s.render.engine = "BLENDER_EEVEE" if "BLENDER_EEVEE" in engines else "BLENDER_EEVEE_NEXT"
s.world = bpy.data.worlds.new("w")
s.world.use_nodes = True
s.world.node_tree.nodes["Background"].inputs[0].default_value = (1, 1, 1, 1)
s.view_settings.view_transform = "Standard"
s.render.film_transparent = True
s.render.resolution_x, s.render.resolution_y = 1760, 1600
for name, side in (("front", 1), ("rear", -1)):
    cam = bpy.data.cameras.new(name)
    cam.type, cam.ortho_scale = "ORTHO", 1760 / SCALE
    o = bpy.data.objects.new(name, cam)
    s.collection.objects.link(o)
    d = Vector((side, 0, 0))
    o.location = d * 10 + Vector((0, 0, 0.01 + (187 * 8 - 800) / SCALE))
    o.rotation_euler = (-d).to_track_quat("-Z", "Y").to_euler()
    s.camera = o
    s.render.filepath = os.path.join(out, "view_%s.png" % name)
    bpy.ops.render.render(write_still=True)
