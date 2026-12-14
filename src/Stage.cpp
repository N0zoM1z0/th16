#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "Stage.h"

#include "Ecl.h"
#include "FileSystem.h"
#include "GameErrorContext.h"
#include "Globals.h"
#include "Rng.h"
#include "ScreenEffect.h"
#include "Spellcard.h"
#include "StageData.h"
#include "Supervisor.h"
#include "ZunAngle.h"

// GLOBAL: TH16 0x4a6da0
Stage *g_Stage;

// GLOBAL: TH16 0x4a6d9c
Stage *g_Stage2;

// The stage table, g_stage_table (StageData.h), is defined in
// probes/reference-support/Opaque.cpp, out of LTCG's view.

// GLOBAL: TH16 0x4a6f18
StageData *g_stage_data;

// STD_FOG_TIME.
// FUNCTION: TH16 0x409490
void StageInner::set_sky_interp(i32 end_time, InterpMode method, const CameraSky &goal)
{
    camera_sky_i.end_time = end_time;
    camera_sky_i.method = method;
    camera_sky_i.initial = camera.sky;
    camera_sky_i.goal = goal;
    camera_sky_i.time.reset();
}

// SYNTHETIC: TH16 0x409d90
// Fog::`scalar deleting destructor'

// Camera's empty inline constructor (Camera.h). Its out-of-line copy, which
// g_Supervisor's initializer calls for each camera, comes from this file.
// SYNTHETIC: TH16 0x40d510
// Camera::Camera

// Deletes the VMs and frees the buffers.
// FUNCTION: TH16 0x409550
Fog::~Fog()
{
    delete_vm_and_clear(main_vm);
    if (vertices != NULL)
    {
        free(vertices);
        vertices = NULL;
    }
    if (points != NULL)
    {
        free(points);
        points = NULL;
    }
    for (i32 i = 0; i < strip_count - 1; i++)
    {
        delete_vm_inline_and_clear(vm_ids[i]);
    }
    if (vm_ids != NULL)
    {
        free(vm_ids);
        vm_ids = NULL;
    }
    if (vms != NULL)
    {
        free(vms);
        vms = NULL;
    }
}

// FUNCTION: TH16 0x409670
Stage::Stage()
{
    memset(this, 0, sizeof(Stage));
    flags |= 2;
}

// FUNCTION: TH16 0x409770
StageInner::~StageInner()
{
}

// Takes on_tick_callback's address for load_data. In the original the
// callback jumps to on_tick, which realigns itself: it is not entered with
// the known alignment load_data has from GameThread::thread_start. Taking the
// address in an inline helper node keeps LTCG from handing it down.
static inline UpdateFuncCallback stage_on_tick_callback()
{
    return Stage::on_tick_callback;
}

// Loads the STD file, sets the camera up from the Supervisor's camera 3 and
// registers the update functions (inactive until start_std_vms).
// FUNCTION: TH16 0x4097c0
HARNESS_CALLED i32 Stage::load_data(const char *path, i32 unused)
{
    g_Stage = this;
    stage_num = g_Globals.stage_num;
    if (load_std(path) != 0)
    {
        // Cannot load stage data; the data is corrupt.
        g_GameErrorContext.fatal("\x83X\x83" "e\x81[\x83W\x83" "f\x81[\x83^\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf"
                                 "\x82\xdc\x82\xb9\x82\xf1\x81" "B\x83" "f\x81[\x83^\x82\xaa\x89\xf3\x82\xea\x82\xc4"
                                 "\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    inner.stage = this;
    inner.camera = g_Supervisor.cameras[3];
    inner.camera.position = D3DXVECTOR3(0.0f, 0.0f, -600.0f);
    inner.camera.facing = D3DXVECTOR3(0.0f, 300.0f, 600.0f);
    inner.camera.up = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
    inner.camera.rocking_vector_1 = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
    inner.camera.rocking_vector_2 = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
    inner.draw_distance_sq = 9610000.0f;

    UpdateFunc *f = g_UpdateFuncRegistry->create_func(stage_on_tick_callback());
    f->flags &= ~UPDATE_FUNC_ACTIVE;
    f->arg = this;
    g_UpdateFuncRegistry->register_on_tick(f, 17);
    on_tick_func = f;

    f = g_UpdateFuncRegistry->create_func(on_draw_03_callback);
    f->flags &= ~UPDATE_FUNC_ACTIVE;
    f->arg = this;
    g_UpdateFuncRegistry->register_on_draw(f, 3);
    on_draw_func = f;

    f = g_UpdateFuncRegistry->create_func(on_draw_06_callback);
    f->flags &= ~UPDATE_FUNC_ACTIVE;
    f->arg = this;
    g_UpdateFuncRegistry->register_on_draw(f, 6);
    on_draw_func_2 = f;

    frame_count = 0;
    inner.time_in_stage = 0;
    stage_flags |= STAGE_VISIBLE;
    inner.camera_facing_i.end_time = 0;
    inner.camera_pos_i.end_time = 0;
    return 0;
}

// Keeps the stage's anm file loaded across a stage restart.
// FUNCTION: TH16 0x4099a0
Stage::~Stage()
{
    g_UpdateFuncRegistry->unregister_locked(on_tick_func);
    g_UpdateFuncRegistry->unregister_locked(on_draw_func);
    g_UpdateFuncRegistry->unregister_locked(on_draw_func_2);
    if (vms != NULL)
    {
        AnmVm *vm = vms;
        for (i32 i = 0; i < std->num_quads; i++, vm++)
        {
            vm->~AnmVm();
        }
        if (vms != NULL)
        {
            free(vms);
            vms = NULL;
        }
    }
    if (snapshot_vms != NULL)
    {
        AnmVm *vm = snapshot_vms;
        for (i32 i = 0; i < std->num_quads; i++, vm++)
        {
            vm->~AnmVm();
        }
        if (snapshot_vms != NULL)
        {
            free(snapshot_vms);
            snapshot_vms = NULL;
        }
    }
    for (i32 i = 0; i < 8; i++)
    {
        inner.anm_vms[i].~AnmVm();
        lolk_snapshot_inner.anm_vms[i].~AnmVm();
    }
    if (std != NULL)
    {
        free(std);
        std = NULL;
    }
    if (std_file != NULL)
    {
        free(std_file);
        std_file = NULL;
    }
    std_file = NULL;
    if (inner.fog != NULL)
    {
        delete inner.fog;
        inner.fog = NULL;
    }
    if (lolk_snapshot_inner.fog != NULL)
    {
        delete lolk_snapshot_inner.fog;
        lolk_snapshot_inner.fog = NULL;
    }
    if (!(g_Globals.flags_45c_fields.flags_lo_45c & GLOBALS_SAME_STAGE_AGAIN))
    {
        g_AnmManager->unload_anm(ANM_SLOT_STAGE + (stage_num & 1));
    }
    if (g_Stage == this)
    {
        g_Stage = NULL;
    }
    if (g_Stage2 == this)
    {
        g_Stage2 = NULL;
    }
}

// FUNCTION: TH16 0x409db0
HARNESS_CALLED Stage *Stage::create(const char *path)
{
    Stage *stage = new Stage;
    if (stage->load_data(path, 0) != 0)
    {
        delete stage;
        return NULL;
    }
    return stage;
}

// Runs the objects' VMs and the script (not while entering, for its first
// 30 frames), copies the camera to the Supervisor's camera 3 and moves the
// distortion mesh.
// FUNCTION: TH16 0x409e50
i32 Stage::on_tick()
{
    if (stage_flags & STAGE_DISABLED)
    {
        return UPDATE_FUNC_CONTINUE;
    }
    if ((stage_flags & STAGE_ENTERING) && fade_timer.current >= 60)
    {
        return UPDATE_FUNC_CONTINUE;
    }
    inner.camera.shake_offset.x = 0.0f;
    inner.camera.shake_offset.y = 0.0f;
    inner.camera.position_delta = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
    D3DXVECTOR3 facing = inner.camera.facing + inner.camera.rocking_vector_2;
    D3DXVec3Normalize(&inner.camera.facing_normalized, &facing);
    inner.anm_color = 0x808080;
    if (!(stage_flags & STAGE_ENTERING) || fade_timer.current < 30)
    {
        update_std_vms();
        inner.run_std();
    }
    g_Supervisor.cameras[3] = inner.camera;
    for (i32 i = 0; i < 8; i++)
    {
        inner.anm_vms[i].run();
    }
    inner.step_fog();
    frame_count++;
    return UPDATE_FUNC_CONTINUE;
}

// FUNCTION: TH16 0x40a7a0
int __fastcall Stage::on_tick_callback(void *arg)
{
    return ((Stage *)arg)->on_tick();
}

// Applies camera 3 and makes it the current camera.
static __forceinline void stage_apply_camera_3()
{
    g_Supervisor.current_camera = &g_Supervisor.cameras[3];
    camera_apply_3d(&g_Supervisor.cameras[3]);
    g_Supervisor.d3d_device->SetViewport(&g_Supervisor.current_camera->viewport);
    g_Supervisor.current_camera_index = 3;
}

__forceinline void Stage::use_camera()
{
    g_AnmManager->flush_sprites();
    inner.camera.shake_offset.x = g_Supervisor.cameras[3].shake_offset.x;
    inner.camera.shake_offset.y = g_Supervisor.cameras[3].shake_offset.y;
    g_Supervisor.cameras[3] = inner.camera;
    stage_apply_camera_3();
}

// Passes a color change on to the ANM manager.
static __forceinline void stage_set_anm_color(u32 color)
{
    g_AnmManager->global_tint_enabled = 1;
    g_AnmManager->global_tint.d3d = color;
}

static __forceinline void stage_set_render_state(D3DRENDERSTATETYPE state, DWORD value)
{
    g_AnmManager->flush_sprites();
    g_Supervisor.d3d_device->SetRenderState(state, value);
}

// Clears camera 3's viewport.
static __forceinline void stage_clear_viewport(D3DCOLOR color)
{
    D3DRECT rect;
    D3DVIEWPORT9 &vp = g_Supervisor.cameras[3].viewport;
    rect.x1 = vp.X;
    rect.y1 = vp.Y;
    rect.x2 = vp.X + vp.Width;
    rect.y2 = vp.Y + vp.Height;
    g_Supervisor.d3d_device->Clear(1, &rect, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, color, 1.0f, 0);
}

// Sets up the camera and fog, clears the background (black during the
// first frames of entering) and draws layers 0-7. Entering, the objects
// appear with a fade-in 30 frames before the end.
// TODO: around the inlined ScreenEffect allocation the original pops operator new's argument together with memset's and spills the effect later.
// FUNCTION: TH16 0x409f90
i32 Stage::on_draw_03()
{
    if (stage_flags & STAGE_DISABLED)
    {
        return UPDATE_FUNC_CONTINUE;
    }
    if (!(stage_flags & STAGE_ENTERING) || fade_timer.current < 60)
    {
        use_camera();
        g_Supervisor.enable_zwrite_inline();
        stage_set_render_state(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        stage_set_render_state(D3DRS_FOGCOLOR, inner.camera.sky.color);
        stage_set_render_state(D3DRS_FOGSTART, inner.camera.sky.begin_distance_bits);
        stage_set_render_state(D3DRS_FOGEND, inner.camera.sky.end_distance_bits);
        if ((stage_flags & STAGE_ENTERING) && frame_count < 34)
        {
            stage_clear_viewport(0);
        }
        else
        {
            stage_clear_viewport(inner.camera.sky.color);
        }
    }
    if (stage_flags & STAGE_ENTERING)
    {
        if (fade_timer.current < 30)
        {
            ScreenEffect::create_inline(SCREEN_EFFECT_FADE_IN, 30, 0, 0, 0, 10);
            stage_flags |= STAGE_VISIBLE;
            fade_timer.set_value(1);
        }
        else
        {
            stage_flags &= ~STAGE_VISIBLE;
            inner.color_changed = 0;
        }
    }
    if (inner.color_changed)
    {
        stage_set_anm_color(inner.anm_color);
        inner.color_changed = 0;
    }
    instances_drawn = 0;
    instances_culled = 0;
    quads_drawn = 0;
    if (stage_flags & STAGE_VISIBLE)
    {
        g_Supervisor.enable_d3d_fog_inline();
        draw_layer(0);
        draw_layer(1);
        draw_layer(2);
        draw_layer(3);
        draw_layer(4);
        draw_layer(5);
        draw_layer(6);
        draw_layer(7);
        g_AnmManager->flush_sprites();
    }
    g_AnmManager->global_tint_enabled = 0;
    g_AnmManager->global_tint.d3d = 0x80808080;
    g_Supervisor.disable_zwrite_inline();
    stage_set_render_state(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    return UPDATE_FUNC_CONTINUE;
}

// Draws layers 32 and 33 of the ANM manager and layers 8-11 of the stage,
// and runs the fade timer.
// FUNCTION: TH16 0x40a410
i32 Stage::on_draw_06()
{
    if (stage_flags & STAGE_DISABLED)
    {
        return UPDATE_FUNC_CONTINUE;
    }
    if (!(stage_flags & STAGE_ENTERING) || fade_timer.current < 60)
    {
        use_camera();
        g_Supervisor.disable_d3d_fog_inline();
        g_Supervisor.disable_zwrite_inline();
        stage_set_render_state(D3DRS_ZFUNC, D3DCMP_ALWAYS);
        g_AnmManager->render_layer(0x20);
        stage_set_render_state(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        g_AnmManager->render_layer(0x21);
        stage_set_render_state(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        stage_set_render_state(D3DRS_FOGCOLOR, inner.camera.sky.color);
        stage_set_render_state(D3DRS_FOGSTART, inner.camera.sky.begin_distance_bits);
        stage_set_render_state(D3DRS_FOGEND, inner.camera.sky.end_distance_bits);
    }
    if ((stage_flags & STAGE_ENTERING) && fade_timer.current >= 30)
    {
        inner.color_changed = 0;
    }
    if (stage_flags & STAGE_VISIBLE)
    {
        g_Supervisor.disable_zwrite_inline();
        g_Supervisor.enable_d3d_fog_inline();
        draw_layer(8);
        draw_layer(9);
        draw_layer(10);
        draw_layer(11);
        g_AnmManager->flush_sprites();
    }
    g_AnmManager->global_tint_enabled = 0;
    g_AnmManager->global_tint.d3d = 0x80808080;
    if (fade_timer.current > 0)
    {
        fade_timer--;
        if (fade_timer.current <= 0)
        {
            inner.color_changed = 0xff;
            if (stage_flags & STAGE_EXITING)
            {
                stage_flags |= STAGE_DISABLED;
            }
            stage_flags &= ~(STAGE_EXITING | STAGE_ENTERING);
            inner.anm_color = 0xffffff;
        }
    }
    g_Supervisor.disable_zwrite_inline();
    stage_set_render_state(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    g_Supervisor.disable_d3d_fog_inline();
    return UPDATE_FUNC_CONTINUE;
}

// 1 when the object placed at pos is farther than the draw distance from the
// camera, or when none of its box corners (and edge midpoints) projects into
// the game area.
// FUNCTION: TH16 0x40a7d0
HARNESS_CALLED i32 StdObject::is_culled(D3DXVECTOR3 *pos, f32 max_distance_sq, Camera *camera)
{
    D3DXVECTOR3 corners[16];
    D3DXVECTOR3 projected[16];
    D3DXMATRIX world;

    D3DXVECTOR3 obj_pos;
    D3DXVec3Add(&obj_pos, &center, pos);
    D3DXVECTOR3 cam_pos;
    D3DXVec3Add(&cam_pos, &camera->position, &camera->rocking_vector_1);
    corners[0] = obj_pos - cam_pos;
    if (D3DXVec3LengthSq(&corners[0]) > max_distance_sq)
    {
        return 1;
    }
    f32 hx = size.x * 0.5f;
    f32 hy = size.y * 0.5f;
    f32 hz = size.z * 0.5f;
    corners[0].x = center.x + hx;
    corners[0].y = center.y + hy;
    corners[0].z = center.z + hz;
    corners[1].x = center.x + hx;
    corners[1].y = center.y + hy;
    corners[1].z = center.z - hz;
    corners[2].x = center.x + hx;
    corners[2].y = center.y - hy;
    corners[2].z = center.z + hz;
    corners[3].x = center.x + hx;
    corners[3].y = center.y - hy;
    corners[3].z = center.z - hz;
    corners[4].x = center.x - hx;
    corners[4].y = center.y + hy;
    corners[4].z = center.z + hz;
    corners[5].x = center.x - hx;
    corners[5].y = center.y + hy;
    corners[5].z = center.z - hz;
    corners[6].x = center.x - hx;
    corners[6].y = center.y - hy;
    corners[6].z = center.z + hz;
    corners[7].x = center.x - hx;
    corners[7].y = center.y - hy;
    corners[7].z = center.z - hz;
    corners[8].x = center.x;
    corners[8].y = center.y - hy;
    corners[8].z = center.z - hz;
    corners[9].x = center.x;
    corners[9].y = center.y + hy;
    corners[9].z = center.z - hz;
    corners[10].x = center.x;
    corners[10].y = center.y - hy;
    corners[10].z = center.z + hz;
    corners[11].x = center.x;
    corners[11].y = center.y + hy;
    corners[11].z = center.z + hz;
    corners[12].x = center.x;
    corners[12].y = center.y - hy;
    corners[12].z = center.z;
    corners[13].x = center.x;
    corners[13].y = center.y + hy;
    corners[13].z = center.z;
    f32 qz = hz * 0.5f;
    corners[14].x = center.x;
    corners[14].y = center.y - hy;
    corners[14].z = center.z - qz;
    corners[15].x = center.x;
    corners[15].y = center.y + hy;
    corners[15].z = center.z + qz;
    D3DXMatrixIdentity(&world);
    D3DXMatrixTranslation(&world, pos->x, pos->y, pos->z);
    D3DXVec3ProjectArray(projected, sizeof(D3DXVECTOR3), corners, sizeof(D3DXVECTOR3), &camera->viewport,
                         &camera->projection_matrix, &camera->view_matrix, &world, 16);
    f32 left = (f32)g_early_arcade_offset_x;
    f32 top = (f32)g_early_arcade_offset_y;
    f32 right = left + 384.0f;
    f32 bottom = top + 448.0f;
    f32 min_x = right + 8.0f;
    f32 min_y = bottom + 8.0f;
    f32 max_x = left - 8.0f;
    f32 max_y = top - 8.0f;
    for (i32 i = 0; i < 16; i++)
    {
        if (projected[i].z >= 0.0f && 1.0f >= projected[i].z)
        {
            min_x = projected[i].x < min_x ? projected[i].x : min_x;
            max_x = projected[i].x > max_x ? projected[i].x : max_x;
            min_y = projected[i].y < min_y ? projected[i].y : min_y;
            max_y = projected[i].y > max_y ? projected[i].y : max_y;
        }
    }
    if (max_x >= (f32)g_early_arcade_offset_x && right >= min_x && max_y >= (f32)g_early_arcade_offset_y &&
        bottom >= min_y)
    {
        return 0;
    }
    return 1;
}

// A quad's size is the byte stride of its variable-length STD record.
static inline StdQuad *next_std_quad(StdQuad *quad)
{
    return reinterpret_cast<StdQuad *>(reinterpret_cast<u8 *>(quad) + quad->size);
}

// STD object and placement flags belong to separate records.
enum StdObjectFlags
{
    STD_OBJECT_RUNNING = 1,
    STD_OBJECT_DRAWN = 2,
};
const u16 STD_INSTANCE_DRAWN = 1;

// Draws the instances of objects on a layer, culling those out of view;
// quads with a 3D render mode are moved to the instance and scaled.
// FUNCTION: TH16 0x40af70
i32 Stage::draw_layer(i32 layer)
{
    StdInstance *instance = instances;
    inner.draw_vms(layer);
    g_AnmManager->flush_sprites();
    g_Supervisor.enable_d3d_fog_inline();
    stage_apply_camera_3();
    g_AnmManager->render_cache_184fbb8 = 1;
    for (; instance->object_id >= 0; instance++)
    {
        StdObject *object = objects[instance->object_id];
        if (object->layer != layer)
        {
            continue;
        }
        D3DXVECTOR3 pos(instance->pos.x, instance->pos.y, instance->pos.z);
        if (object->is_culled(&pos, inner.draw_distance_sq, &g_Supervisor.cameras[3]))
        {
            instances_culled++;
            instance->flags &= ~STD_INSTANCE_DRAWN;
            continue;
        }
        object->flags |= STD_OBJECT_DRAWN;
        for (StdQuad *quad = object->quads; quad->type >= 0; quad = next_std_quad(quad))
        {
            AnmVm *vm = &vms[quad->vm_index];
            if (quad->type != STD_QUAD_SPRITE)
            {
                continue;
            }
            if ((vm->flags_lo & (0x1f << ANM_VM_RENDER_MODE_SHIFT)) >= (ANM_RENDER_BILLBOARD << ANM_VM_RENDER_MODE_SHIFT))
            {
                vm->entity_pos.x = quad->pos.x + instance->pos.x;
                vm->entity_pos.y = quad->pos.y + instance->pos.y;
                vm->entity_pos.z = quad->pos.z + instance->pos.z;
                if (quad->width != 0.0f)
                {
                    vm->scale.x = quad->width /
                                  g_AnmManager->loaded_anms[vm->anm_loaded_index]->sprites[vm->sprite_id].sprite_width;
                    vm->flags_lo |= ANM_VM_SCALE_CHANGED;
                }
                if (quad->height != 0.0f)
                {
                    vm->scale.y = quad->height /
                                  g_AnmManager->loaded_anms[vm->anm_loaded_index]->sprites[vm->sprite_id].sprite_height;
                    vm->flags_lo |= ANM_VM_SCALE_CHANGED;
                }
            }
            u32 mode = vm->flags_lo & (0x1f << ANM_VM_RENDER_MODE_SHIFT);
            if (mode == (ANM_RENDER_3D << ANM_VM_RENDER_MODE_SHIFT) || mode == (ANM_RENDER_TEX_CYLINDER_3D << ANM_VM_RENDER_MODE_SHIFT))
            {
                g_Supervisor.enable_d3d_fog_inline();
            }
            else
            {
                g_Supervisor.disable_d3d_fog_inline();
            }
            if (vm->flags_lo & ANM_VM_Z_WRITE_DISABLE)
            {
                g_Supervisor.disable_zwrite_inline();
            }
            else
            {
                g_Supervisor.enable_zwrite_inline();
            }
            g_AnmManager->draw_vm(vm);
            quads_drawn++;
        }
        instance->flags |= STD_INSTANCE_DRAWN;
        instances_drawn++;
    }
    g_Supervisor.disable_zwrite_inline();
    return 0;
}

// FUNCTION: TH16 0x40c280
void StageInner::draw_vms(i32 layer)
{
    for (i32 i = 0; i < 8; i++)
    {
        AnmVm *vm = &anm_vms[i];
        if (&g_AnmManager->loaded_anms[vm->anm_loaded_index]->sprites[vm->sprite_id] == NULL || anm_vm_layers[i] != layer)
        {
            continue;
        }
        g_Supervisor.current_camera = &g_Supervisor.cameras[3];
        if (g_AnmManager != NULL)
        {
            g_AnmManager->flush_sprites();
        }
        g_Supervisor.d3d_device->SetTransform(D3DTS_VIEW, &g_Supervisor.cameras[3].view_matrix);
        g_Supervisor.d3d_device->SetTransform(D3DTS_PROJECTION, &g_Supervisor.cameras[3].projection_matrix);
        if (g_AnmManager != NULL)
        {
            g_AnmManager->camera_2d_offset.x = g_Supervisor.cameras[3].shake_offset.x;
            g_AnmManager->camera_2d_offset.y = g_Supervisor.cameras[3].shake_offset.y;
        }
        g_Supervisor.d3d_device->SetViewport(&g_Supervisor.current_camera->viewport);
        g_Supervisor.current_camera_index = 3;
        g_Supervisor.disable_d3d_fog_inline();
        g_AnmManager->flush_sprites();
        g_Supervisor.disable_zwrite_inline();
        if (&g_AnmManager->loaded_anms[vm->anm_loaded_index]->sprites[vm->sprite_id] != NULL)
        {
            g_AnmManager->draw_vm(vm);
        }
        g_Supervisor.enable_zwrite_inline();
        stage_apply_camera_3();
    }
}

// TODO: kind 2's register and stack slot allocation differ (the original keeps 255.0f in memory, swaps the radius and radius squared spill slots and sums the squares into x's register).
// Moves the distortion mesh: kind 1 waves the bottom of the screen while no
// spell card is active, kind 2 bulges a disc around the center of the game
// area whose radius shrinks towards distortion_min_radius.
// FUNCTION: TH16 0x40c4a0
void StageInner::step_fog()
{
    if (fog == NULL)
    {
        return;
    }
    // The angles are ZunAngles in ZUN's struct: copied as such.
    ZunAngle angle_a = wave_angle_a;
    ZunAngle angle_b = wave_angle_b;
    D3DXVECTOR3 *point = fog->points;
    D3DXVECTOR3 d;
    if (fog_kind == STAGE_FOG_WAVE)
    {
        if (g_Spellcard != NULL && (g_Spellcard->flag_bits.active))
        {
            goto tick;
        }
        fog->set_rect(-192.0f, 320.0f, 384.0f, 128.0f);
        f32 amplitude;
        if (fog_timer.current_f < 60.0f)
        {
            amplitude = fog_timer.current_f * 6.0f / 60.0f;
        }
        else
        {
            amplitude = 6.0f;
        }
        FogVertex *vertex = fog->vertices;
        for (i32 i = 0; i < fog->strip_count; i++)
        {
            for (i32 j = 0; j < fog->strip_points; j++)
            {
                vertex->color.a = 0x80;
                f32 t = j * amplitude / (fog->strip_points - 1);
                d.x = sinf(angle_a.value) * t;
                d.y = sinf(angle_b.value) * t;
                if (i != 0 && j != 0 && i != fog->strip_count - 1 && j != fog->strip_points - 1)
                {
                    // Through a pointer to the position: pos.y is then loaded
                    // before d.y is added, as in the original.
                    D3DXVECTOR3 *pos = &vertex->pos;
                    pos->x = pos->x + d.x;
                    pos->y = pos->y + d.y;
                    pos->z = 0.0f;
                    point->z = 0.0f;
                }
                angle_a.value = wrap_angle(angle_a.value + 0.66842401f);
                vertex++;
                point++;
            }
            angle_b.value = wrap_angle(angle_b.value - ZUN_PI * 10.0f / 21.0f);
        }
        wave_angle_a.value = wrap_angle(wave_angle_a.value + ZUN_PI / 64);
        wave_angle_b.value = wrap_angle(wave_angle_b.value + ZUN_PI / 80);
    }
    else if (fog_kind == STAGE_FOG_DISC)
    {
        f32 radius = distortion_radius;
        if (radius > distortion_min_radius)
        {
            distortion_radius = radius - 2.0f;
        }
        fog->set_rect(-radius, 224.0f - radius, radius + radius, radius + radius);
        FogVertex *vertex = fog->vertices;
        for (i32 i = 0; i < fog->strip_count; i++)
        {
            for (i32 j = 0; j < fog->strip_points; j++)
            {
                f32 radius_squared = radius * radius;
                d = D3DXVECTOR3(point->x - 224.0f, point->y - 240.0f, point->z - radius_squared);
                f32 t = radius_squared - (d.x * d.x + d.y * d.y);
                if (t >= 0.0f)
                {
                    t /= radius_squared;
                    vertex->diffuse = 0xffffffff;
                    vertex->color.a = 0x60;
                    vertex->color.r = 255.0f - (255 - vertex->color.r) * t;
                    vertex->color.g = 255.0f - (255 - vertex->color.g) * t;
                    vertex->color.b = 255.0f - (255 - vertex->color.b) * t;
                    f32 scale = t * 32.0f;
                    D3DXVec3Normalize(&d, &d);
                    d *= scale;
                    d.x += sinf(angle_a.value) * t * 8.0f;
                    d.y += sinf(angle_b.value) * t * 8.0f;
                    vertex->pos.x += d.x;
                    vertex->pos.y += d.y;
                    vertex->pos.z = 0.0f;
                    point->z = 0.0f;
                }
                else
                {
                    vertex->color.a = 0;
                }
                angle_a.value = wrap_angle(angle_a.value + ZUN_PI / 2);
                angle_b.value = wrap_angle(angle_b.value - ZUN_PI * 2 / 9);
                vertex++;
                point++;
            }
        }
        wave_angle_a.value = wrap_angle(wave_angle_a.value + ZUN_PI / 64);
        // The random number in a local: the sum then adds wave_angle_b.value last.
        f32 r = g_replay_unsafe_rng.randf_0_to_1();
        wave_angle_b.value = wrap_angle(r * ZUN_PI / 40.0f + ZUN_PI / 80 + wave_angle_b.value);
    }
tick:
    fog_timer.tick_split();
}

// FUNCTION: TH16 0x40a7b0
int __fastcall Stage::on_draw_03_callback(void *arg)
{
    return ((Stage *)arg)->on_draw_03();
}

// FUNCTION: TH16 0x40a7c0
int __fastcall Stage::on_draw_06_callback(void *arg)
{
    return ((Stage *)arg)->on_draw_06();
}

// Copies the STD file (reading it unless an earlier stage kept it), loads
// its anm file into slot 3 or 4, turns the offsets into pointers and
// allocates the quads' VMs.
// FUNCTION: TH16 0x40ac30
i32 Stage::load_std(const char *path)
{
    if (std_file == NULL)
    {
        strcpy(g_ecl_path, "");
        strcat(g_ecl_path, path);
        std_file = file_read_all(g_ecl_path, &std_file_size, 0);
        if (std_file == NULL)
        {
            return -1;
        }
    }
    std = (StdHeader *)malloc(std_file_size);
    memcpy(std, std_file, std_file_size);
    stage_anm = AnmManager::preload_anm(ANM_SLOT_STAGE + (stage_num & 1), std->anm_path);
    if (stage_anm == NULL)
    {
        // Stage data was not found; the data is corrupt.
        g_GameErrorContext.log("\x83X\x83" "e\x81[\x83W\x83" "f\x81[\x83^\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8"
                               "\x82\xdc\x82\xb9\x82\xf1\x81" "B\x83" "f\x81[\x83^\x82\xaa\x89\xf3\x82\xea\x82\xc4"
                               "\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    objects = std->objects;
    instances = (StdInstance *)((u8 *)std + std->instances_offset);
    script = (StdInstr *)((u8 *)std + std->script_offset);
    for (i32 i = 0; i < std->num_objects; i++)
    {
        objects[i] = (StdObject *)((u8 *)objects[i] + (u32)std);
    }
    vms = (AnmVm *)malloc(std->num_quads * sizeof(AnmVm));
    memset(vms, 0, std->num_quads * sizeof(AnmVm));
    snapshot_vms = (AnmVm *)malloc(std->num_quads * sizeof(AnmVm));
    memset(snapshot_vms, 0, std->num_quads * sizeof(AnmVm));
    return 0;
}

// Starts a VM for every quad of every object, the update functions and
// the script. Static and reading g_Stage itself: GameThread::begin_stage
// calls it through a function pointer (see start_std_vms_func there).
// FUNCTION: TH16 0x40add0
HARNESS_CALLED void Stage::start_std_vms()
{
    Stage *stage = g_Stage;
    i32 vm_index = 0;
    stage->on_tick_func->flags |= UPDATE_FUNC_ACTIVE;
    stage->on_draw_func->flags |= UPDATE_FUNC_ACTIVE;
    stage->on_draw_func_2->flags |= UPDATE_FUNC_ACTIVE;
    for (i32 i = 0; i < stage->std->num_objects; i++)
    {
        stage->objects[i]->flags = STD_OBJECT_RUNNING;
        for (StdQuad *quad = stage->objects[i]->quads; quad->type >= 0; quad = next_std_quad(quad))
        {
            stage->stage_anm->copy_vm_and_run(&stage->vms[vm_index], quad->script);
            quad->vm_index = vm_index++;
        }
    }
    stage->inner.cur_instr_offset = 0;
}

// Runs the VMs of objects still marked as running; unmarks objects whose
// VMs have all finished.
// FUNCTION: TH16 0x40aed0
HARNESS_CALLED i32 Stage::update_std_vms()
{
    for (i32 i = 0; i < std->num_objects; i++)
    {
        StdObject *object = objects[i];
        if (!(object->flags & STD_OBJECT_RUNNING))
        {
            continue;
        }
        i32 running = 0;
        StdQuad *quad = object->quads;
        while (quad->type >= 0)
        {
            AnmVm *vm = &vms[quad->vm_index];
            vm->run();
            quad = next_std_quad(quad);
            if (vm->instr_offset >= 0)
            {
                running++;
            }
        }
        if (!running)
        {
            object->flags &= ~STD_OBJECT_RUNNING;
        }
    }
    return 0;
}

// Instructions are variable-length records; STD offsets and sizes are bytes.
static __forceinline const StdInstr *std_instruction_at(const StdInstr *base, i32 byte_offset)
{
    return reinterpret_cast<const StdInstr *>(reinterpret_cast<const u8 *>(base) + byte_offset);
}

// Jumps the script to the STD_INTERRUPT_LABEL instruction with this number.
// FUNCTION: TH16 0x40c040
HARNESS_CALLED void Stage::jump_to_label(i32 label)
{
    for (const StdInstr *instr = script; instr->time >= 0; instr = std_instruction_at(instr, instr->size))
    {
        if (instr->opcode == STD_INTERRUPT_LABEL && instr->args[0].i == label)
        {
            inner.cur_instr_offset = reinterpret_cast<const u8 *>(instr) - reinterpret_cast<const u8 *>(script);
            inner.time_in_stage = std_instruction_at(script, inner.cur_instr_offset)->time;
            return;
        }
    }
}

// The previous stage, when the next one starts: the screen fades out over
// 30 frames, then the stage is disabled (and GameThread deletes it).
// FUNCTION: TH16 0x40c0d0
HARNESS_CALLED void Stage::start_exit()
{
    ScreenEffect::create_inline(SCREEN_EFFECT_FADE_OUT, 30, 0, 0, 0, 10);
    fade_timer = 30;
    stage_flags |= STAGE_EXITING;
}

// The next stage: hidden while the previous one fades out, then fading in.
// FUNCTION: TH16 0x40c210
HARNESS_CALLED void Stage::start_enter()
{
    fade_timer = 60;
    stage_flags |= STAGE_ENTERING;
}

// InterpCameraSky::step's methods, written as inline helpers: with the
// bodies in step itself, its registers and return paths come out further
// from the original's. They are __declspec(safebuffers) (as are the
// CameraSky operators they inline) because a __forceinline callee brings its
// own /GS check into step: the CameraSky temporaries gave step a cookie the
// original does not have, and safebuffers on step alone did not remove it.

// Method 7: initial moves by goal every frame.
static __declspec(safebuffers) __forceinline void sky_step_7(InterpCameraSky *s)
{
    CameraSky tmp = s->initial;
    s->initial = tmp.add_inline(s->goal);
    s->current = s->initial;
}
// Method 17: initial moves by bezier_2, which itself moves by goal.
static __declspec(safebuffers) __forceinline void sky_step_17(InterpCameraSky *s)
{
    CameraSky tmp = s->initial;
    s->initial = tmp + s->bezier_2;
    s->bezier_2 = s->bezier_2 + s->goal;
    s->current = s->initial;
}
// Method 8: Hermite curve from initial to goal with tangents bezier_1 and
// bezier_2.
static __declspec(safebuffers) __forceinline void sky_step_8(InterpCameraSky *s)
{
    f32 t = s->time.current_f / (f32)s->end_time;
    f32 c_initial = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
    f32 c_goal = t * t * (3.0f - 2.0f * t);
    f32 c_bezier_1 = (1.0f - t) * (1.0f - t) * t;
    f32 c_bezier_2 = (t - 1.0f) * t * t;
    s->current = s->initial * c_initial + s->goal * c_goal + s->bezier_1 * c_bezier_1 + s->bezier_2 * c_bezier_2;
}
// The other methods: the shared easing curves between initial and goal.
static __declspec(safebuffers) __forceinline void sky_step_other(InterpCameraSky *s)
{
    f32 x = interp_common_methods(s->method, s->time.current_f, (f32)s->end_time);
    CameraSky delta;
    delta.begin_distance = s->goal.begin_distance - s->initial.begin_distance;
    delta.end_distance = s->goal.end_distance - s->initial.end_distance;
    for (i32 i = 0; i < 4; i++)
    {
        delta.color_channel(i) = s->goal.color_components[i] - s->initial.color_components[i];
    }
    delta.color_components[0] = s->goal.color_components[0] - s->initial.color_components[0];
    delta.color_components[1] = s->goal.color_components[1] - s->initial.color_components[1];
    delta.color_components[2] = s->goal.color_components[2] - s->initial.color_components[2];
    delta.color_components[3] = s->goal.color_components[3] - s->initial.color_components[3];
    CameraSky scaled;
    scaled.begin_distance = delta.begin_distance * x;
    scaled.end_distance = delta.end_distance * x;
    f32 component0 = delta.color_components[0] * x;
    scaled.color_channel(0) = component0;
    scaled.color_components[0] = component0;
    f32 component1 = delta.color_components[1] * x;
    scaled.color_channel(1) = component1;
    scaled.color_components[1] = component1;
    f32 component2 = delta.color_components[2] * x;
    scaled.color_channel(2) = component2;
    scaled.color_components[2] = component2;
    f32 component3 = delta.color_components[3] * x;
    scaled.color_channel(3) = component3;
    scaled.color_components[3] = component3;
    s->current = scaled + s->initial;
}

// The finished interpolation's return is shared by the two checks of
// end_time (goto): written out twice, it stayed two copies.
// TODO: the original reloads the return pointer at each return; ours keeps it
// in ebx. Method 8 still differs in color multiply operand order. The general
// easing path now uses scalar products, but its difference loop setup and
// several scalar register choices still differ.
// FUNCTION: TH16 0x40cd10
CameraSky InterpCameraSky::step()
{
    if (end_time > 0)
    {
        time.tick_nested();
        if (time.current >= end_time)
        {
            time.set(end_time);
            end_time = 0;
            goto finished;
        }
    }
    else if (end_time == 0)
    {
    finished:
        if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
        {
            return initial;
        }
        return goal;
    }
    if (method == INTERP_CONSTANT_VELOCITY)
    {
        sky_step_7(this);
    }
    else if (method == INTERP_CONSTANT_ACCEL)
    {
        sky_step_17(this);
    }
    else if (method == INTERP_BEZIER)
    {
        sky_step_8(this);
    }
    else
    {
        sky_step_other(this);
    }
    return current;
}

// The sum of each distance and color component; color follows the sums.
// FUNCTION: TH16 0x40d370
HARNESS_CALLED CameraSky CameraSky::operator+(const CameraSky &other) const
{
    CameraSky result;
    result.begin_distance = begin_distance + other.begin_distance;
    result.end_distance = end_distance + other.end_distance;
    result.color_components[0] = color_components[0] + other.color_components[0];
    result.color_components[1] = color_components[1] + other.color_components[1];
    result.color_components[2] = color_components[2] + other.color_components[2];
    result.color_components[3] = color_components[3] + other.color_components[3];
    for (i32 i = 0; i < 4; i++)
    {
        result.color_channel(i) = result.color_components[i];
    }
    return result;
}

// FUNCTION: TH16 0x40d400
HARNESS_CALLED CameraSky::CameraSky(f32 begin_distance, f32 end_distance, f32 c0, f32 c1, f32 c2, f32 c3)
{
    this->begin_distance = begin_distance;
    this->end_distance = end_distance;
    color_components[0] = c0;
    color_components[1] = c1;
    color_components[2] = c2;
    color_components[3] = c3;
    for (i32 i = 0; i < 4; i++)
    {
        color_channel(i) = color_components[i];
    }
}

// Sends the interrupt to the stage's VMs and runs them.
// FUNCTION: TH16 0x40b2f0
void Stage::interrupt_vms(i32 n)
{
    if (vms != NULL)
    {
        AnmVm *vm = vms;
        for (i32 i = 0; i < std->num_quads; i++, vm++)
        {
            vm->interrupt_and_run(n);
        }
    }
    for (i32 i = 0; i < 8; i++)
    {
        inner.anm_vms[i].interrupt_and_run(n);
    }
}

// The stage script (STD) and the camera rocking patterns. The rocking code
// calls the out-of-line sinf and cosf (0x405510, 0x4054f0), which LTCG
// keeps out of line here (this function has an EH frame).
// safebuffers (on the declaration) drops the /GS cookie ours got for its
// locals; the original only has the EH frame's. The first time check is
// written separately from the loop's (current loaded first, as in the
// original's entry test).
// TODO: a few vector stores are scheduled around unpcklps differently, and
// the final timer tick adds current_f from memory where the original loads it.
// FUNCTION: TH16 0x40b3b0
i32 StageInner::run_std()
{
    const StdInstr *ins = std_instruction_at(stage->script, cur_instr_offset);
    i32 now = time_in_stage.current;
    if (ins->time > now)
    {
        goto ticked;
    }
    do
    {
        switch (ins->opcode)
        {
        case STD_STOP:
            goto stopped;
        case STD_JMP:
            time_in_stage.set_inline(ins->jump_operands().time);
            cur_instr_offset = ins->jump_operands().offset;
            ins = std_instruction_at(stage->script, cur_instr_offset);
            continue;
        // Also keeps how far the camera moved.
        case STD_POS:
            camera.position_delta = camera.position;
            camera.position.x = ins->vector_operands().x;
            camera.position.y = ins->vector_operands().y;
            camera.position.z = ins->vector_operands().z;
            camera.position_delta = camera.position - camera.position_delta;
            break;
        // Time, method, goal.
        case STD_POS_TIME:
        {
            const StdTimedVectorOperands &motion = ins->timed_vector_operands();
            Float3 goal(motion.goal.x, motion.goal.y, motion.goal.z);
            camera_pos_i.end_time = motion.duration;
            camera_pos_i.method = motion.method;
            camera_pos_i.initial = camera.position;
            camera_pos_i.goal = goal;
            camera_pos_i.reset_timer();
            break;
        }
        case STD_FACING:
            camera.facing.x = ins->vector_operands().x;
            camera.facing.y = ins->vector_operands().y;
            camera.facing.z = ins->vector_operands().z;
            break;
        case STD_FACING_TIME:
        {
            const StdTimedVectorOperands &motion = ins->timed_vector_operands();
            Float3 goal(motion.goal.x, motion.goal.y, motion.goal.z);
            camera_facing_i.end_time = motion.duration;
            camera_facing_i.method = motion.method;
            camera_facing_i.initial = camera.facing;
            camera_facing_i.goal = goal;
            camera_facing_i.reset_timer();
            break;
        }
        case STD_UP:
            camera.up.x = ins->vector_operands().x;
            camera.up.y = ins->vector_operands().y;
            camera.up.z = ins->vector_operands().z;
            break;
        case STD_UP_TIME:
        {
            const StdTimedVectorOperands &motion = ins->timed_vector_operands();
            Float3 goal(motion.goal.x, motion.goal.y, motion.goal.z);
            camera_up_i.end_time = motion.duration;
            camera_up_i.method = motion.method;
            camera_up_i.initial = camera.up;
            camera_up_i.goal = goal;
            camera_up_i.reset_timer();
            break;
        }
        case STD_FOV:
            camera.field_of_view = ins->args[0].f;
            break;
        case STD_FOG:
            camera.sky.color = ins->fog_operands().color.d3d;
            camera.sky.color_components[0] = camera.sky.color_channel(0);
            camera.sky.color_components[1] = camera.sky.color_channel(1);
            camera.sky.color_components[2] = camera.sky.color_channel(2);
            camera.sky.color_components[3] = camera.sky.color_channel(3);
            camera.sky.begin_distance = ins->fog_operands().begin_distance;
            camera.sky.end_distance = ins->fog_operands().end_distance;
            break;
        // Time, method, color, begin and end distance.
        case STD_FOG_TIME:
        {
            const StdTimedFogOperands &fog_motion = ins->timed_fog_operands();
            CameraSky goal;
            goal.begin_distance = fog_motion.goal.begin_distance;
            goal.end_distance = fog_motion.goal.end_distance;
            goal.color_components[0] = fog_motion.goal.color.b;
            goal.color_components[1] = fog_motion.goal.color.g;
            goal.color_components[2] = fog_motion.goal.color.r;
            goal.color_components[3] = fog_motion.goal.color.a;
            for (i32 i = 0; i < 4; i++)
            {
                goal.color_channel(i) = goal.color_components[i];
            }
            set_sky_interp(fog_motion.duration, fog_motion.method, goal);
            break;
        }
        // Time, then bezier_1, goal and bezier_2 (from the current value).
        case STD_POS_BEZIER:
        {
            const StdBezierOperands &curve = ins->bezier_operands();
            Float3 bezier_1(curve.bezier_1.x, curve.bezier_1.y, curve.bezier_1.z);
            Float3 goal(curve.goal.x, curve.goal.y, curve.goal.z);
            Float3 bezier_2(curve.bezier_2.x, curve.bezier_2.y, curve.bezier_2.z);
            camera_pos_i.end_time = curve.duration;
            camera_pos_i.initial = camera.position;
            camera_pos_i.bezier_1 = bezier_1;
            camera_pos_i.goal = goal;
            camera_pos_i.method = INTERP_BEZIER;
            camera_pos_i.bezier_2 = bezier_2;
            camera_pos_i.reset_timer();
            break;
        }
        case STD_FACING_BEZIER:
        {
            const StdBezierOperands &curve = ins->bezier_operands();
            Float3 bezier_1(curve.bezier_1.x, curve.bezier_1.y, curve.bezier_1.z);
            Float3 goal(curve.goal.x, curve.goal.y, curve.goal.z);
            Float3 bezier_2(curve.bezier_2.x, curve.bezier_2.y, curve.bezier_2.z);
            camera_facing_i.end_time = curve.duration;
            camera_facing_i.initial = camera.facing;
            camera_facing_i.bezier_1 = bezier_1;
            camera_facing_i.goal = goal;
            camera_facing_i.method = INTERP_BEZIER;
            camera_facing_i.bezier_2 = bezier_2;
            camera_facing_i.reset_timer();
            break;
        }
        case STD_ROCKING_MODE:
            rocking_mode() = static_cast<StageRockingMode>(ins->args[0].bytes[0]);
            if (rocking_mode() == STAGE_ROCK_NONE)
            {
                camera.rocking_vector_1.x = 0.0f;
                camera.rocking_vector_1.y = 0.0f;
                camera.rocking_vector_1.z = 0.0f;
            }
            rocking_timer.reset_inline();
            if (rocking_mode() == STAGE_ROCK_TILT_Z_POSITIVE)
            {
                rocking_timer.set_value(0x200);
            }
            break;
        case STD_BG_COLOR:
            g_Supervisor.background_color = ins->args[0].u;
            break;
        // Slot, script, layer: script -2 hides the slot's VM, -1 also stops
        // its script.
        case STD_SPRITE:
        {
            const StdSpriteOperands &sprite = ins->sprite_operands();
            i32 script = sprite.script;
            if (script >= 0)
            {
                AnmVm *vm = &anm_vms[sprite.slot];
                stage->stage_anm->copy_vm(vm, script);
                vm->parent_vm = NULL;
                vm->root_vm = NULL;
                vm->run();
            }
            // A VM pointer in each branch: the -2 branch then jumps into the
            // -1 branch's shared flag store, as in the original.
            else if (script == -2)
            {
                AnmVm *vm = &anm_vms[sprite.slot];
                vm->flags_lo &= ~1;
            }
            else if (script == -1)
            {
                AnmVm *vm = &anm_vms[sprite.slot];
                vm->instr_offset = script;
                vm->flags_lo &= ~1;
            }
            anm_vm_layers[sprite.slot] = sprite.layer;
            break;
        }
        case STD_DISTORTION:
            if (fog != NULL)
            {
                delete fog;
            }
            fog = NULL;
            distortion_min_radius = 112.0f;
            distortion_radius = 192.0f;
            unk_3320 = -1;
            wave_angle_a.value = 0;
            wave_angle_b.value = 0;
            fog_timer.reset_inline();
            fog_kind = static_cast<StageFogKind>(ins->args[0].i);
            if (distortion_min_radius > 0.0f)
            {
                if (fog_kind == STAGE_FOG_WAVE)
                {
                    fog = new Fog(0, 7, 0);
                }
                else
                {
                    fog = new Fog(0, 0x11, 0);
                }
            }
            break;
        case STD_DRAW_DISTANCE:
            draw_distance_sq = ins->args[0].f * ins->args[0].f;
            break;
        case STD_INTERRUPT:
            stage->interrupt_vms(ins->args[0].i + 7);
            break;
        }
        cur_instr_offset += ins->size;
        ins = std_instruction_at(stage->script, cur_instr_offset);
    } while (ins->time <= time_in_stage.current);
ticked:
    {
        f32 *speed = time_in_stage.speed();
        time_in_stage.previous = time_in_stage.current;
        i32 frame = time_in_stage.current;
        const f32 current_fraction = time_in_stage.current_f;
        f32 fraction;
        if (speed == NULL || (*speed > 0.99f && *speed < 1.01f))
        {
            ++frame;
            fraction = current_fraction + 1.0f;
        }
        else
        {
            fraction = current_fraction + *speed;
            frame = static_cast<i32>(fraction);
        }
        time_in_stage.current = frame;
        time_in_stage.current_f = fraction;
    }
stopped:
    if (camera_facing_i.end_time != 0)
    {
        camera.facing = camera_facing_i.step();
    }
    if (camera_pos_i.end_time != 0)
    {
        camera.position = camera_pos_i.step();
    }
    if (camera_sky_i.end_time != 0)
    {
        camera.sky = camera_sky_i.step();
    }
    if (camera_up_i.end_time != 0)
    {
        camera.up = camera_up_i.step();
    }
    // The rocking patterns sway the camera (rocking vectors) and tilt it
    // (up) over a cycle of rocking_timer.
    if (rocking_mode() != STAGE_ROCK_NONE)
    {
        switch (rocking_mode())
        {
        case STAGE_ROCK_XZ_SWAY:
        {
            f32 angle = normalize_angle(rocking_timer.current_f * ZUN_PI * 2.0f / 512.0f);
            f32 s = sinf(angle);
            f32 x = s * -20.0f;
            camera.rocking_vector_1.x = x;
            f32 z = sinf(normalize_angle(angle * 2.0f)) * -10.0f;
            camera.rocking_vector_1.z = z;
            camera.up.x = s * -0.01f;
            camera.rocking_vector_2.x = x * -0.5f;
            camera.rocking_vector_2.z = z * -0.5f;
            rocking_timer++;
            if (rocking_timer.current >= 0x200)
            {
                rocking_timer.set_value(0);
            }
            break;
        }
        case STAGE_ROCK_TILT_Z_POSITIVE:
        {
            f32 angle = normalize_angle(rocking_timer.current_f * ZUN_PI * 2.0f / 3072.0f);
            camera.up.x = -sinf(angle);
            camera.up.z = cosf(angle);
            rocking_timer++;
            if (rocking_timer.current >= 0xc00)
            {
                rocking_timer.set_value(0);
            }
            break;
        }
        case STAGE_ROCK_XY_SWAY:
        {
            f32 angle = normalize_angle(rocking_timer.current_f * ZUN_PI * 2.0f / 2048.0f);
            f32 s = sinf(angle);
            f32 v = s * 50.0f;
            camera.rocking_vector_1.x = v;
            camera.rocking_vector_1.y = v;
            camera.rocking_vector_1.z = sinf(normalize_angle(angle * 2.0f)) * -100.0f;
            camera.rocking_vector_2.x = -v;
            camera.rocking_vector_2.y = -v;
            camera.up.x = s * -0.05f;
            rocking_timer++;
            if (rocking_timer.current >= 0x800)
            {
                rocking_timer.set_value(0);
            }
            break;
        }
        case STAGE_ROCK_TILT_Z_NEGATIVE:
        {
            f32 angle = normalize_angle(rocking_timer.current_f * ZUN_PI * 2.0f / 3072.0f);
            camera.up.x = -sinf(angle);
            camera.up.z = -cosf(angle);
            rocking_timer++;
            if (rocking_timer.current >= 0xc00)
            {
                rocking_timer.set_value(0);
            }
            break;
        }
        case STAGE_ROCK_SWEEP:
        {
            f32 angle = rocking_timer.current_f * ZUN_PI * 2.0f / 2048.0f - ZUN_PI;
            f32 s = sinf(angle);
            camera.rocking_vector_1.x = s * 70.0f;
            camera.rocking_vector_1.z = sinf(normalize_angle(angle + angle)) * 200.0f;
            camera.up.x = s * -0.1f;
            rocking_timer++;
            if (rocking_timer.current >= 0x800)
            {
                rocking_timer.set_value(0);
            }
            break;
        }
        case STAGE_ROCK_X_SWAY:
        {
            f32 s = sinf(rocking_timer.current_f * ZUN_PI * 2.0f / 1024.0f - ZUN_PI);
            camera.rocking_vector_1.x = s * -50.0f;
            camera.up.x = s * -0.1f;
            rocking_timer++;
            if (rocking_timer.current >= 0x400)
            {
                rocking_timer.set_value(0);
            }
            break;
        }
        case STAGE_ROCK_SMALL_X_SWAY:
        {
            f32 s = sinf(rocking_timer.current_f * ZUN_PI * 2.0f / 512.0f - ZUN_PI);
            f32 x = s * -15.0f;
            f32 up_x = s * -0.01f;
            camera.rocking_vector_1.x = x;
            camera.up.x = up_x;
            rocking_timer++;
            if (rocking_timer.current >= 0x200)
            {
                rocking_timer.set_value(0);
            }
            break;
        }
        }
    }
    return 0;
}
