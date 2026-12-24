import os
import traceback

import unreal

ROOT = r"C:\Users\mox\OneDrive\Desktop\unreal\PaperPractice\RawSprites"
LOG = r"C:\Users\mox\OneDrive\Desktop\unreal\PaperPractice\replace_sprites.log"
FRAMES = ["Idle_0", "Run_0", "Run_1", "Jump_0", "Fall_0", "Death_0"]


def log(msg):
    unreal.log(f"SPRITES {msg}")
    with open(LOG, "a", encoding="utf-8") as handle:
        handle.write(str(msg) + "\n")


def load(path):
    asset = unreal.EditorAssetLibrary.load_asset(path)
    if not asset:
        raise RuntimeError(f"missing {path}")
    return asset


def import_frames():
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    for name in FRAMES:
        task = unreal.AssetImportTask()
        task.filename = os.path.join(ROOT, f"{name}.png")
        task.destination_path = "/Game/Sprites"
        task.destination_name = f"T_{name}"
        task.replace_existing = True
        task.automated = True
        task.save = True
        tools.import_asset_tasks([task])
        tex = load(f"/Game/Sprites/T_{name}")
        tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_EDITOR_ICON)
        tex.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_UI)
        tex.set_editor_property("mip_gen_settings", unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
        tex.set_editor_property("filter", unreal.TextureFilter.TF_NEAREST)
        tex.set_editor_property("srgb", True)
        tex.set_editor_property("never_stream", True)
        unreal.EditorAssetLibrary.save_loaded_asset(tex)

        spr = load(f"/Game/Sprites/SPR_{name}")
        spr.set_editor_property("source_texture", tex)
        spr.set_editor_property("source_uv", unreal.Vector2D(0.0, 0.0))
        spr.set_editor_property("source_dimension", unreal.Vector2D(200.0, 200.0))
        spr.set_editor_property("source_texture_dimension", unreal.Vector2D(200.0, 200.0))
        spr.set_editor_property("pixels_per_unreal_unit", 1.0)
        spr.set_editor_property("pivot_mode", unreal.SpritePivotMode.BOTTOM_CENTER)
        unreal.EditorAssetLibrary.save_loaded_asset(spr)
        log(
            f"{name} dim={spr.get_editor_property('source_dimension')} "
            f"pivot={spr.get_editor_property('pivot_mode')}"
        )


def assign(asset_name, names, fps):
    path = f"/Game/Anim/{asset_name}"
    if unreal.EditorAssetLibrary.does_asset_exist(path):
        unreal.EditorAssetLibrary.delete_asset(path)
    fb = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
        asset_name, "/Game/Anim", unreal.PaperFlipbook, unreal.PaperFlipbookFactory()
    )
    frames = unreal.Array(unreal.PaperFlipbookKeyFrame)
    for name in names:
        frame = unreal.PaperFlipbookKeyFrame()
        frame.set_editor_property("sprite", load(f"/Game/Sprites/SPR_{name}"))
        frame.set_editor_property("frame_run", 1)
        frames.append(frame)
    fb.set_editor_property("frames_per_second", float(fps))
    fb.set_editor_property("key_frames", frames)
    unreal.EditorAssetLibrary.save_loaded_asset(fb)
    loaded = [fb.get_sprite_at_frame(i).get_name() for i in range(fb.get_num_key_frames())]
    log(f"{asset_name} fps={fps} {loaded}")


def retarget_hero():
    bp = load("/Game/BP_Hero")
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    cdo = unreal.get_default_object(bp.generated_class())
    for prop, asset_name in (
        ("idle_flipbook", "FB_Hero_Idle"),
        ("run_flipbook", "FB_Hero_Run"),
        ("jump_flipbook", "FB_Hero_Jump"),
        ("fall_flipbook", "FB_Hero_Fall"),
        ("death_flipbook", "FB_Hero_Death"),
    ):
        cdo.set_editor_property(prop, load(f"/Game/Anim/{asset_name}"))
    flip = cdo.get_editor_property("flipbook")
    flip.set_editor_property("relative_rotation", unreal.Rotator(pitch=0.0, yaw=0.0, roll=0.0))
    flip.set_editor_property("relative_location", unreal.Vector(0.0, 0.0, -60.0))
    flip.set_editor_property("relative_scale3d", unreal.Vector(1.0, 1.0, 1.0))
    cdo.modify()
    saved = unreal.EditorAssetLibrary.save_loaded_asset(bp)
    log(f"hero saved={saved} scale={flip.get_editor_property('relative_scale3d')} idle={cdo.get_editor_property('idle_flipbook').get_name()}")


try:
    open(LOG, "w", encoding="utf-8").close()
    import_frames()
    assign("FB_Hero_Idle", ["Idle_0"], 6)
    assign("FB_Hero_Run", ["Run_0", "Run_1"], 8)
    assign("FB_Hero_Jump", ["Jump_0"], 8)
    assign("FB_Hero_Fall", ["Fall_0"], 8)
    assign("FB_Hero_Death", ["Death_0"], 8)
    retarget_hero()
    log("DONE")
except Exception:
    log(traceback.format_exc())
    raise
