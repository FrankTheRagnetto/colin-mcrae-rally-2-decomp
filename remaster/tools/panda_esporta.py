"""panda_esporta.py — reads the Panda's model (cars/panda/panda.glb) and writes what the game needs as plain data.

    blender -b --factory-startup --python remaster/tools/panda_esporta.py -- <panda.glb> <out dir> [body=0.65,wheel=0.5,glass=1]

Out: <out>/panda.json (every triangle: object, material, 3 corners with place, surface direction and picture
position, in Blender's metres) and <out>/tex/<image>.png. The model itself is never written. Without the third
word nothing is reduced (the car the player sees alone). With it, a lighter copy for the game's far-away versions:
each kind of piece keeps that share of its triangles (Blender's own Decimate, which keeps the picture positions).
The names of the objects in the model are Italian: finestrino, vetrino, lunotto and parabrezza are windows, luce a lamp,
interni the inside, volante the steering wheel, leva_cambio the gear lever, tergi a wiper.
"""
import bpy, json, os, sys
args = sys.argv[sys.argv.index("--") + 1:]
src, out = args[:2]
keep = dict((k, float(v)) for k, v in (w.split("=") for w in args[2].split(","))) if len(args) > 2 else {}
GLASS = ("finestrino_", "lunotto", "parabrezza", "vetrino_")
os.makedirs(os.path.join(out, "tex"), exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.gltf(filepath=src)
mats, tris, objs = {}, [], {}
for m in bpy.data.materials:
    img, col = None, [1, 1, 1, 1]
    if m.use_nodes:
        for n in m.node_tree.nodes:
            if n.type == "TEX_IMAGE" and n.image and img is None:
                img = n.image.name
            if n.type == "BSDF_PRINCIPLED":
                col = list(n.inputs["Base Color"].default_value)
                if n.inputs["Base Color"].is_linked:
                    l = n.inputs["Base Color"].links[0].from_node
                    if l.type == "TEX_IMAGE" and l.image:
                        img = l.image.name
    mats[m.name] = {"image": img, "color": col, "blend": m.blend_method}
for i in bpy.data.images:
    if i.size[0]:
        i.filepath_raw = os.path.join(out, "tex", i.name + ".png")
        i.file_format = "PNG"
        i.save()
dg = bpy.context.evaluated_depsgraph_get()
for o in bpy.data.objects:
    objs[o.name] = {"type": o.type, "parent": o.parent.name if o.parent else None,
                    "pos": list(o.matrix_world.translation)}
    if o.type != "MESH":
        continue
    kind = "body" if o.name == "body" else "wheel" if o.name.startswith("wheel_") else "glass" if o.name.startswith(GLASS) else None
    if keep.get(kind, 1) < 1:
        mod = o.modifiers.new("reduce", "DECIMATE")
        mod.ratio = keep[kind]
        mod.use_collapse_triangulate = True
        dg = bpy.context.evaluated_depsgraph_get()
    me = o.evaluated_get(dg).to_mesh()
    me.calc_loop_triangles()
    mw = o.matrix_world
    nm = mw.to_3x3().inverted().transposed()
    uv = me.uv_layers.active.data if me.uv_layers.active else None
    for t in me.loop_triangles:
        c = []
        for li in t.loops:
            v = me.vertices[me.loops[li].vertex_index]
            p = mw @ v.co
            n = (nm @ me.corner_normals[li].vector).normalized()
            c.append({"p": [round(x, 5) for x in p], "n": [round(x, 4) for x in n],
                      "uv": [round(x, 5) for x in uv[li].uv] if uv else [0, 0]})
        tris.append({"o": o.name, "m": me.materials[t.material_index].name if me.materials else None, "c": c})
json.dump({"materials": mats, "objects": objs, "tris": tris}, open(os.path.join(out, "panda.json"), "w"))
print("PANDA_ESPORTA tris=%d materials=%d" % (len(tris), len(mats)))
