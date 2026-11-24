
#pragma once

typedef enum {
	SHORTCUT_TYPE_STARTED,
	SHORTCUT_TYPE_REPEAT,
	SHORTCUT_TYPE_DOWN,
	SHORTCUT_TYPE_RELEASED,
} shortcut_type_t;

typedef enum {
	BORDER_SIDE_LEFT   = 0,
	BORDER_SIDE_RIGHT  = 1,
	BORDER_SIDE_TOP    = 2,
	BORDER_SIDE_BOTTOm = 3,
} border_side_t;

typedef enum {
	BAKE_TYPE_INIT          = -1,
	BAKE_TYPE_CURVATURE     = 0,
	BAKE_TYPE_NORMAL        = 1,
	BAKE_TYPE_NORMAL_OBJECT = 2,
	BAKE_TYPE_HEIGHT        = 3,
	BAKE_TYPE_DERIVATIVE    = 4,
	BAKE_TYPE_POSITION      = 5,
	BAKE_TYPE_TEXCOORD      = 6,
	BAKE_TYPE_MATERIALID    = 7,
	BAKE_TYPE_OBJECTID      = 8,
	BAKE_TYPE_VERTEX_COLOR  = 9,
	BAKE_TYPE_OCCLUSION     = 10,
	BAKE_TYPE_LIGHTMAP      = 11,
	BAKE_TYPE_BENT_NORMAL   = 12,
	BAKE_TYPE_THICKNESS     = 13,
} bake_type_t;

typedef enum {
	SPLIT_TYPE_OBJECT   = 0,
	SPLIT_TYPE_MATERIAL = 1,
	SPLIT_TYPE_UDIM     = 2,
} split_type_t;

typedef enum {
	BAKE_AXIS_XYZ = 0,
	BAKE_AXIS_X   = 1,
	BAKE_AXIS_Y   = 2,
	BAKE_AXIS_Z   = 3,
	BAKE_AXIS_MX  = 4,
	BAKE_AXIS_MY  = 5,
	BAKE_AXIS_MZ  = 6,
} bake_axis_t;

typedef enum {
	BAKE_UP_AXIS_Z = 0,
	BAKE_UP_AXIS_Y = 1,
	BAKE_UP_AXIS_X = 2,
} bake_up_axis_t;

typedef enum {
	VIEWPORT_MODE_NONE          = -1,
	VIEWPORT_MODE_LIT           = 0,
	VIEWPORT_MODE_BASE_COLOR    = 1,
	VIEWPORT_MODE_NORMAL_MAP    = 2,
	VIEWPORT_MODE_OCCLUSION     = 3,
	VIEWPORT_MODE_ROUGHNESS     = 4,
	VIEWPORT_MODE_METALLIC      = 5,
	VIEWPORT_MODE_OPACITY       = 6,
	VIEWPORT_MODE_HEIGHT        = 7,
	VIEWPORT_MODE_EMISSION      = 8,
	VIEWPORT_MODE_SUBSURFACE    = 9,
	VIEWPORT_MODE_TEXCOORD      = 10,
	VIEWPORT_MODE_OBJECT_NORMAL = 11,
	VIEWPORT_MODE_WORLD_NORMAL  = 12,
	VIEWPORT_MODE_MATERIAL_ID   = 13,
	VIEWPORT_MODE_OBJECT_ID     = 14,
	VIEWPORT_MODE_MASK          = 15,
	VIEWPORT_MODE_PATH_TRACE    = 16,
	VIEWPORT_MODE_PLUGIN        = 17,
} viewport_mode_t;

typedef enum {
	RENDER_PASS_LIGHT,
	RENDER_PASS_POST,
} render_pass_stage_t;

// Layouts to reset the docked tabs to
typedef enum {
	WORKSPACE_PRESET_NONE    = -1, // Saved layout
	WORKSPACE_PRESET_VIEW_3D = 0,
	WORKSPACE_PRESET_VIEW_2D = 1,
	WORKSPACE_PRESET_NODES   = 2,
} workspace_preset_t;

typedef enum {
	PLATFORM_WINDOWS = 0,
	PLATFORM_LINUX   = 1,
	PLATFORM_MACOS   = 2,
	PLATFORM_IOS     = 3,
	PLATFORM_ANDROID = 4,
	PLATFORM_WASM    = 5,
} platform_t;

typedef enum {
	EXPORT_MODE_VISIBLE       = 0,
	EXPORT_MODE_SELECTED      = 1,
	EXPORT_MODE_PER_OBJECT    = 2,
	EXPORT_MODE_PER_UDIM_TILE = 3,
} export_mode_t;

typedef enum {
	EXPORT_DESTINATION_DISK              = 0,
	EXPORT_DESTINATION_PACK_INTO_PROJECT = 1,
} export_destination_t;

typedef enum {
	PATHTRACE_MODE_FAST = 0,
	PATHTRACE_MODE_FULL = 1,
} pathtrace_mode_t;

typedef enum {
	FILL_TYPE_OBJECT    = 0,
	FILL_TYPE_FACE      = 1,
	FILL_TYPE_ANGLE     = 2,
	FILL_TYPE_UV_ISLAND = 3,
	FILL_TYPE_MESH      = 4,
	FILL_TYPE_SUBMESH   = 5,
} fill_type_t;

typedef enum {
	UV_TYPE_UVMAP     = 0,
	UV_TYPE_TRIPLANAR = 1,
	UV_TYPE_PROJECT   = 2,
} uv_type_t;

// Fill layers (util/util_fill.c): how a fill maps its sources onto the surface
typedef enum {
	FILL_PROJECTION_UV        = 0, // The layer's uv map
	FILL_PROJECTION_TRIPLANAR = 1, // Three planes along the world axes, blended by the normal (hardness)
	FILL_PROJECTION_DECAL     = 2, // Projected from the decal box (slot_layer_t.decal_mat) once, nothing outside it
	FILL_PROJECTION_PLANAR    = 3, // Projected along the decal box's axis, repeating over the whole surface
	FILL_PROJECTION_COUNT     = 4,
} fill_projection_t;

// The channels of a fill layer, each with its own source. A fill mask uses FILL_CHANNEL_BASE (as gray).
typedef enum {
	FILL_CHANNEL_BASE      = 0, // Color
	FILL_CHANNEL_OPACITY   = 1,
	FILL_CHANNEL_NORMAL    = 2, // Tangent space normal, a color
	FILL_CHANNEL_ROUGHNESS = 3,
	FILL_CHANNEL_METALLIC  = 4,
	FILL_CHANNEL_HEIGHT    = 5,
	FILL_CHANNEL_OCCLUSION = 6,
	FILL_CHANNEL_EMISSION  = 7, // Above 0 the surface emits its base color
	FILL_CHANNEL_COUNT     = 8,
} fill_channel_t;

typedef enum {
	FILL_SOURCE_COLOR      = 0, // A uniform color or value
	FILL_SOURCE_TEXTURE    = 1, // A project image
	FILL_SOURCE_PROCEDURAL = 2, // A pattern (nodes_material/pattern_nodes.c), from one color or value to another
	FILL_SOURCE_MATERIAL   = 3, // That channel of a material, rendered once into tileable textures
	FILL_SOURCE_COUNT      = 4,
} fill_source_kind_t;

// The fill parameters texture (util_fill.c): RGBA32F, a row per fill layer (its id), FILL_TEXELS texels:
// 0 scale.xy offset.xy, 1 cos sin triplanar-exponent 0, 2..4 world to decal box rows, 5 unused,
// then per channel value, value2, pattern t (scale, stretch, angle, seed), d (distort, distort scale, contrast), a, b
#define FILL_TEXELS_HEAD    6
#define FILL_TEXELS_CHANNEL 6
#define FILL_TEXELS         (FILL_TEXELS_HEAD + FILL_CHANNEL_COUNT * FILL_TEXELS_CHANNEL)

// fill_encode: floats of a fill (util_fill.c)
#define FILL_ENCODE_HEAD   8
#define FILL_ENCODE_SOURCE (1 + 4 + 4 + 1 + 1 + 1 + FILL_PATTERN_PARAMS + 1)
#define FILL_ENCODE_LENGTH (FILL_ENCODE_HEAD + FILL_CHANNEL_COUNT * FILL_ENCODE_SOURCE)
#define FILL_ENCODE_IMAGE    9 // Within a source: the image, the material last
#define FILL_ENCODE_MATERIAL (FILL_ENCODE_SOURCE - 1)

typedef enum {
	BLEND_TYPE_MIX          = 0,
	BLEND_TYPE_DARKEN       = 1,
	BLEND_TYPE_MULTIPLY     = 2,
	BLEND_TYPE_BURN         = 3,
	BLEND_TYPE_LIGHTEN      = 4,
	BLEND_TYPE_SCREEN       = 5,
	BLEND_TYPE_DODGE        = 6,
	BLEND_TYPE_ADD          = 7,
	BLEND_TYPE_OVERLAY      = 8,
	BLEND_TYPE_SOFT_LIGHT   = 9,
	BLEND_TYPE_LINEAR_LIGHT = 10,
	BLEND_TYPE_DIFFERENCE   = 11,
	BLEND_TYPE_SUBTRACT     = 12,
	BLEND_TYPE_DIVIDE       = 13,
	BLEND_TYPE_HUE          = 14,
	BLEND_TYPE_SATURATION   = 15,
	BLEND_TYPE_COLOR        = 16,
	BLEND_TYPE_VALUE        = 17,
	BLEND_TYPE_COUNT,
} blend_type_t;

typedef enum {
	CAMERA_CONTROLS_NONE   = -1,
	CAMERA_CONTROLS_ORBIT  = 0,
	CAMERA_CONTROLS_ROTATE = 1,
	CAMERA_CONTROLS_FLY    = 2,
} camera_controls_t;

typedef enum {
	CAMERA_PIVOT_CURSOR = 0,
	CAMERA_PIVOT_CENTER = 1,
} camera_pivot_t;

typedef enum {
	CAMERA_TYPE_PERSPECTIVE  = 0,
	CAMERA_TYPE_ORTHOGRAPHIC = 1,
} camera_type_t;

typedef enum {
	TEXTURE_BITS_BITS8  = 0,
	TEXTURE_BITS_BITS16 = 1,
	TEXTURE_BITS_BITS32 = 2,
} texture_bits_t;

typedef enum {
	TEXTURE_LDR_FORMAT_PNG = 0,
	TEXTURE_LDR_FORMAT_JPG = 1,
} texture_ldr_format_t;

typedef enum {
	MESH_FORMAT_OBJ = 0,
	MESH_FORMAT_ARM = 1,
	MESH_FORMAT_GLB = 2,
} mesh_format_t;

typedef enum {
	CANVAS_TYPE_MATERIAL = 0,
	CANVAS_TYPE_BRUSH    = 1,
	CANVAS_TYPE_MESH     = 2,
} canvas_type_t;

typedef enum {
	MESH_BOOLEAN_UNION      = 0,
	MESH_BOOLEAN_DIFFERENCE = 1,
	MESH_BOOLEAN_INTERSECT  = 2,
} mesh_boolean_t;

typedef enum {
	VIEW_2D_TYPE_ASSET = 0,
	VIEW_2D_TYPE_NODE  = 1,
	VIEW_2D_TYPE_FONT  = 2,
	VIEW_2D_TYPE_LAYER = 3,
} view_2d_type_t;

typedef enum {
	VIEW_2D_LAYER_MODE_VISIBLE  = 0,
	VIEW_2D_LAYER_MODE_SELECTED = 1,
} view_2d_layer_mode_t;

typedef enum {
	PAINT_TEX_BASE      = 0,
	PAINT_TEX_OPACITY   = 1,
	PAINT_TEX_NORMAL    = 2,
	PAINT_TEX_OCCLUSION = 3,
	PAINT_TEX_ROUGHNESS = 4,
	PAINT_TEX_METALLIC  = 5,
	PAINT_TEX_HEIGHT    = 6,
} paint_tex_t;

typedef enum {
	ZOOM_DIRECTION_VERTICAL                     = 0,
	ZOOM_DIRECTION_VERTICAL_INVERTED            = 1,
	ZOOM_DIRECTION_HORIZONTAL                   = 2,
	ZOOM_DIRECTION_HORIZONTAL_INVERTED          = 3,
	ZOOM_DIRECTION_VERTICAL_HORIZONTAL          = 4,
	ZOOM_DIRECTION_VERTICAL_HORIZONTAL_INVERTED = 5,
} zoom_direction_t;

typedef enum {
	LAYER_SLOT_TYPE_LAYER = 0,
	LAYER_SLOT_TYPE_MASK  = 1,
	LAYER_SLOT_TYPE_GROUP = 2,
} layer_slot_type_t;

// Baked maps of the paint meshes registered with the project (util_mesh_maps.c), read by mask generators.
// Saved by index in project_t.mesh_maps: append only.
typedef enum {
	MESH_MAP_AO           = 0,
	MESH_MAP_CURVATURE    = 1,
	MESH_MAP_CAVITY       = 2,
	MESH_MAP_THICKNESS    = 3,
	MESH_MAP_POSITION     = 4,
	MESH_MAP_WORLD_NORMAL = 5,
	MESH_MAP_NORMAL       = 6,
	MESH_MAP_COUNT,
} mesh_map_t;

// Effects of a mask stack (util_mask_stack.c), evaluated bottom to top from black.
// Sources (paint, fill, later generators) blend their value over the result below, filters (levels, invert) transform it.
// Saved by value in layer_data_t.mask_effects: append only.
typedef enum {
	MASK_EFFECT_PAINT  = 0, // The mask's own texpaint, exactly one per stack
	MASK_EFFECT_FILL   = 1, // params[0]: value, [1] source (mask_fill_source_t), the rest MASK_FILL_*
	MASK_EFFECT_LEVELS = 2, // params: in low, in high, gamma, out low, out high
	MASK_EFFECT_INVERT = 3,
	// Generators (util_mask_generators.c): sources computed from the mesh, params[12..15] are their noise
	MASK_EFFECT_EDGE_WEAR   = 4, // amount, sharpness
	MASK_EFFECT_DIRT        = 5, // amount, sharpness, ao weight
	MASK_EFFECT_POSITION    = 6, // axis (0 x, 1 y, 2 z), start, end
	MASK_EFFECT_DIRECTIONAL = 7, // axis (0 +y, 1 -y, 2 +x, 3 -x, 4 +z, 5 -z), spread, sharpness
	MASK_EFFECT_ID_SELECTION = 8,  // Parts of the ID map: params[0] count, params[1..15] their rgb (0xrrggbb as a float)
	MASK_EFFECT_NOISE        = 9,  // Generator: pattern, coverage, sharpness; [12..15] scale, distortion, seed, detail
	MASK_EFFECT_LIGHT        = 10, // Generator: azimuth, elevation, softness, ao weight
	MASK_EFFECT_THICKNESS    = 11, // Generator: side (0 thin, 1 thick), amount, sharpness
	MASK_EFFECT_HISTOGRAM    = 12, // Filter: position, contrast
	MASK_EFFECT_BLUR         = 13, // Filter: radius (seam aware)
	MASK_EFFECT_ANCHOR       = 14, // Another layer: params[0] its id (saved as its index in the file), [1] channel (mask_anchor_channel_t)
	MASK_EFFECT_MASK_BUILDER = 15, // Generator: curvature, cavity, AO, world normal and position combined, of the model and
	                               // optionally a layer's material, MASK_BUILDER_*
	MASK_EFFECT_AO           = 16, // Generator: side (0 occluded, 1 open), amount, sharpness
	MASK_EFFECT_HEIGHT_BLEND = 17, // Filter: the edge of the result below moves with its layer's height, MASK_HB_*
	MASK_EFFECT_EDGE_BREAKUP = 18, // Filter: the edge of the result below frays with noise: width, amount, softness; the noise block
	MASK_EFFECT_GROW         = 19, // Filter: the result below grown or shrunk along the surface: distance, mode, corners
	MASK_EFFECT_COUNT,
} mask_effect_type_t;

// Shared noise block of the generators
#define MASK_EFFECT_NOISE_SCALE  12
#define MASK_EFFECT_NOISE_AMOUNT 13
#define MASK_EFFECT_NOISE_SEED   14
#define MASK_EFFECT_NOISE_DETAIL 15

#define MASK_ID_SELECTION_MAX 15 // Parts one ID selection holds

// Fill: a value, or an image or grunge projected on the mesh (then rendered like a generator)
typedef enum {
	MASK_FILL_VALUE  = 0,
	MASK_FILL_IMAGE  = 1,
	MASK_FILL_GRUNGE = 2,
} mask_fill_source_t;

#define MASK_FILL_SOURCE     1
#define MASK_FILL_IMAGE_REF  2  // Index in the project's assets, -1 none
#define MASK_FILL_PATTERN    3  // Grunge pattern
#define MASK_FILL_PROJECTION 4  // 0 uv, 1 triplanar
#define MASK_FILL_SCALE      5  // Repeats over the uvs, or over the mesh's largest extent
#define MASK_FILL_ROTATION   6  // Degrees
#define MASK_FILL_BALANCE    7
#define MASK_FILL_CONTRAST   8
#define MASK_FILL_INVERT     9
#define MASK_FILL_SEED       10 // Grunge

typedef enum {
	MASK_ANCHOR_MASK     = 0,
	MASK_ANCHOR_HEIGHT   = 1,
	MASK_ANCHOR_OPACITY  = 2,
	MASK_ANCHOR_OCCLUDED = 3, // 1 - occlusion: white in the layer's crevices
} mask_anchor_channel_t;

// Height Blend settings: the result below gains where the mask's layer is higher than what it is compared with (fur strands
// reaching past a painted edge)
#define MASK_HB_INFLUENCE 0 // How far the height moves the edge
#define MASK_HB_SHARPNESS 1
#define MASK_HB_OFFSET    2
#define MASK_HB_REACH     3 // Edge widened first (seam aware blur, texels of a 1024 mask), strands reach that far
#define MASK_HB_COMPARE   4 // mask_hb_compare_t
#define MASK_HB_LAYER     5 // MASK_HB_LAYER compare: a layer id, saved as its index

typedef enum {
	MASK_HB_COMPARE_FLAT  = 0, // A level of 0.5
	MASK_HB_COMPARE_BELOW = 1, // The layers below, composited
	MASK_HB_COMPARE_LAYER = 2, // One layer's height
} mask_hb_compare_t;

// Mask Builder settings
#define MASK_BUILDER_BALANCE       0
#define MASK_BUILDER_CONTRAST      1
#define MASK_BUILDER_EDGES         2  // Weight of the convex curvature
#define MASK_BUILDER_CAVITY        3  // Of the concave curvature
#define MASK_BUILDER_AO            4  // Of the occlusion
#define MASK_BUILDER_NORMAL        5  // Of the faces turned to MASK_BUILDER_NORMAL_DIR
#define MASK_BUILDER_NORMAL_DIR    6  // +Y, -Y, +X, -X, +Z, -Z
#define MASK_BUILDER_POSITION      7  // Of the gradient toward MASK_BUILDER_POSITION_DIR
#define MASK_BUILDER_POSITION_DIR  8
#define MASK_BUILDER_DETAIL        9  // Strength of the detail of the layer, or of the normal map, in the curvature and world normal
#define MASK_BUILDER_INVERT        10
#define MASK_BUILDER_LAYER         11 // Layer whose material counts too (its height, normal, occlusion): its id, saved as its
                                      // index, -1 none (the model only, the normal map its detail)

// Kinds of mask_effect_param_t
typedef enum {
	MASK_PARAM_SLIDER = 0,
	MASK_PARAM_CHOICE = 1, // Whole values 0..count-1 of the comma separated options
	MASK_PARAM_SEED   = 2, // A Shuffle button
	MASK_PARAM_LAYER  = 3, // A layer id of the project, -1 for none (options: the name of none, "None" without)
	MASK_PARAM_IMAGE  = 4, // An index in the project's assets, -1 for none (fill)
} mask_param_kind_t;

typedef enum {
	MASK_BLEND_NORMAL   = 0,
	MASK_BLEND_MULTIPLY = 1,
	MASK_BLEND_ADD      = 2,
	MASK_BLEND_SUBTRACT = 3,
	MASK_BLEND_MAX      = 4,
	MASK_BLEND_MIN      = 5,
	MASK_BLEND_OVERLAY  = 6,
	MASK_BLEND_COUNT,
} mask_blend_t;

#define MASK_EFFECT_PARAMS 16
// Floats per effect in slot_layer_t.mask_effects: type, visible, opacity, blending, params[MASK_EFFECT_PARAMS]
#define MASK_EFFECT_STRIDE (4 + MASK_EFFECT_PARAMS)

typedef enum {
	TOOL_TYPE_BRUSH     = 0,
	TOOL_TYPE_ERASER    = 1,
	TOOL_TYPE_FILL      = 2,
	TOOL_TYPE_DECAL     = 3,
	TOOL_TYPE_TEXT      = 4,
	TOOL_TYPE_CLONE     = 5,
	TOOL_TYPE_BLUR      = 6,
	TOOL_TYPE_PARTICLE  = 7,
	TOOL_TYPE_COLORID   = 8,
	TOOL_TYPE_PICKER    = 9,
	TOOL_TYPE_MATERIAL  = 10,
	TOOL_TYPE_CURSOR    = 11,
	TOOL_TYPE_SELECT    = 12,
	TOOL_TYPE_EMPTY     = 13, // Object tools only, see util_tool_is_object_tool
	TOOL_TYPE_PLANE     = 14,
	TOOL_TYPE_CUBE      = 15,
	TOOL_TYPE_SPHERE    = 16,
	TOOL_TYPE_CONE      = 17,
	TOOL_TYPE_CYLINDER  = 18,
	TOOL_TYPE_CAPSULE   = 19,
	TOOL_TYPE_TORUS     = 20,
	TOOL_TYPE_TEXT_MESH = 21,
	TOOL_TYPE_PATH      = 22,
	TOOL_TYPE_CURVE     = 23,
	TOOL_TYPE_BAKE      = 24, // Hidden, used by Bake Texture node
} tool_type_t;

typedef enum {
	BLUR_TYPE_BLUR   = 0,
	BLUR_TYPE_SMUDGE = 1,
} blur_type_t;

typedef enum {
	CLONE_LAYERS_SELECTED = 0,
	CLONE_LAYERS_VISIBLE  = 1,
} clone_layers_t;

// Views sharing the window, see ui_dock.c
#define LAYERS_POSITION_TOP -2 // layers_create_fill_layer: on top of the stack

typedef enum {
	DOCK_VIEW_3D    = 0,
	DOCK_VIEW_2D    = 1,
	DOCK_VIEW_NODES = 2,
	DOCK_VIEW_COUNT = 3,
} dock_view_t;

typedef enum {
	TEXTURE_RES_RES2048  = 0,
	TEXTURE_RES_RES4096  = 1,
	TEXTURE_RES_RES8192  = 2,
	TEXTURE_RES_RES16384 = 3,
	TEXTURE_RES_CUSTOM   = 4,
} texture_res_t;

// Largest working resolution, either side (layers_resolution_valid). iOS: 4K, an 8K layer and its targets take most
// of an 8 GB iPad's memory (layers_can_allocate)
#ifdef IRON_IOS
#define LAYERS_RESOLUTION_MAX 4096
#else
#define LAYERS_RESOLUTION_MAX 16384
#endif

typedef enum {
	ICON18_EYE_ON  = 0,
	ICON18_EYE_OFF = 1,
} icon18_t;

typedef enum {
	ICON_NONE             = -1,
	ICON_BRUSH            = 0,
	ICON_ERASER           = 1,
	ICON_FILL             = 2,
	ICON_DECAL            = 3,
	ICON_TEXT             = 4,
	ICON_CLONE            = 5,
	ICON_BLUR             = 6,
	ICON_PARTICLE         = 7,
	ICON_COLOR_ID         = 8,
	ICON_PICKER           = 9,
	ICON_MATERIAL         = 10,
	ICON_CURSOR           = 11,
	ICON_DROP             = 12,
	ICON_MATERIAL_PREVIEW = 13,
	ICON_FOLDER_FULL      = 14,
	ICON_FILE             = 15,
	ICON_CHECKER          = 16,
	ICON_BRUSH_PREVIEW    = 17,
	ICON_TEXT_PREVIEW     = 18,
	ICON_PROPERTIES       = 19,
	ICON_FOLDER_OPEN      = 20,
	ICON_BAKE             = 21,
	ICON_SMUDGE           = 22,
	ICON_SELECT           = 23,
	ICON_MENU             = 24,
	ICON_FILE_NEW         = 25,
	ICON_FOLDER           = 26,
	ICON_SAVE             = 27,
	ICON_IMPORT           = 28,
	ICON_EXPORT           = 29,
	ICON_UNDO             = 30,
	ICON_REDO             = 31,
	ICON_IMAGE            = 32,
	ICON_SUN              = 33,
	ICON_CAMERA           = 34,
	ICON_HELP             = 35,
	ICON_PROJECTS         = 36,
	ICON_DELETE           = 37,
	ICON_SEARCH           = 38,
	ICON_HOME             = 39,
	ICON_CLOSE            = 40,
	ICON_COG              = 41,
	ICON_HASH             = 42,
	ICON_PLUS             = 43,
	ICON_CHEVRON_LEFT     = 44,
	ICON_CHEVRON_RIGHT    = 45,
	ICON_ARROW_LEFT       = 46,
	ICON_ARROW_RIGHT      = 47,
	ICON_ARROW_UP         = 48,
	ICON_ARROW_DOWN       = 49,
	ICON_DOWN             = 50,
	ICON_UP               = 51,
	ICON_CHECK            = 52,
	ICON_REFRESH          = 53,
	ICON_MINUS            = 54,
	ICON_NEW              = 55,
	ICON_CLEAR            = 56,
	ICON_RESIZE           = 57,
	ICON_FULLSCREEN       = 58,
	ICON_DUPLICATE        = 59,
	ICON_CHEVRON_UP       = 60,
	ICON_CHEVRON_DOWN     = 61,
	ICON_LEFT             = 62,
	ICON_RIGHT            = 63,
	ICON_MOVE             = 64,
	ICON_FILE_OPEN        = 65,
	ICON_FOLDER_NEW       = 66,
	ICON_DOWNLOADING      = 67,
	ICON_PUBLISH          = 68,
	ICON_ZOOM_OUT         = 69,
	ICON_ZOOM_IN          = 70,
	ICON_DRAFT            = 71,
	ICON_STAR             = 72,
	ICON_CUBE             = 73,
	ICON_PAINT            = 74,
	ICON_PALETTE          = 75,
	ICON_LAYER            = 76,
	ICON_LAYER_NEW        = 77,
	ICON_WINDOW           = 78,
	ICON_GESTURE          = 79,
	ICON_NODES            = 80,
	ICON_CURVE            = 81,
	ICON_PATH             = 82,
	ICON_ACCOUNT          = 83,
	ICON_ARROW_UP_LEFT    = 84,
	ICON_GIZMO            = 85,
	ICON_BLOCK            = 86,
	ICON_LANDSCAPE        = 87,
	ICON_CHAT             = 88,
	ICON_EGG              = 89,
	ICON_CLOUD            = 90,
	ICON_PICKER2          = 91,
	ICON_COPY             = 92,
	ICON_CUT              = 93,
	ICON_PASTE            = 94,
	ICON_CROP             = 95,
	ICON_EDIT             = 96,
	ICON_EXIT             = 97,
	ICON_FILTER           = 98,
	ICON_PLUGIN           = 99,
	ICON_ERASE            = 100,
	ICON_FILE_SAVE        = 101,
	ICON_FONT             = 102,
	ICON_HISTORY          = 103,
	ICON_SPHERE           = 104,
	ICON_INFO             = 105,
	ICON_SYNC             = 106,
	ICON_INVERT           = 107,
	ICON_LAYERS           = 108,
	ICON_LINK             = 109,
	ICON_LOCK             = 110,
	ICON_STICKER          = 111,
	ICON_MASK             = 112,
	ICON_DISPLAY          = 113,
	ICON_MOVIE            = 114,
	ICON_MUSIC            = 115,
	ICON_NEW2             = 116,
	ICON_OPACITY          = 117,
	ICON_MASK_WHITE       = 118,
	ICON_PAUSE            = 119,
	ICON_PHOTO            = 120,
	ICON_PLAY             = 121,
	ICON_REPLAY           = 122,
	ICON_SAVE_AS          = 123,
	ICON_TIMER            = 124,
	ICON_MASK_FILL        = 125,
	ICON_RULER            = 126,
	ICON_STOP             = 127,
	ICON_STORAGE          = 128,
	ICON_TERMINAL         = 129,
	ICON_TRANSLATE        = 130,
	ICON_UPLOAD           = 131,
	ICON_EMPTY            = 132,
	ICON_CAPSULE          = 133,
	ICON_TEXT3D           = 134,
	ICON_SCAN             = 135,
	ICON_FULLSCREEN_EXIT  = 136,
	ICON_WORKSPACE        = 137,
	ICON_UVSPHERE         = 138,
	ICON_PLANE            = 139,
	ICON_TORUS            = 140,
	ICON_CYLINDER         = 141,
	ICON_CONE             = 142,
	ICON_BOX              = 143,
	ICON_SCULPT_DRAW      = 144,
	ICON_SCULPT_GRAB      = 145,
	ICON_SCULPT_INFLATE   = 146,
	ICON_SCULPT_FLATTEN   = 147,
	ICON_SCULPT_CLAY      = 148,
	ICON_SCULPT_PINCH     = 149,
	ICON_SCULPT_CREASE    = 150,
	ICON_SCULPT_CLOTH     = 151,
	ICON_SCULPT_TWIST     = 152,
	ICON_SCULPT_STRETCH   = 153,
	ICON_SCULPT_TRIM      = 154,
	ICON_SCULPT_PLATEAU   = 155,
	ICON_RESERVED5        = 156, // icon18 strip at the bottom edge
} icon_t;

typedef enum {
	SWATCH_DISPLAY_2D,
	SWATCH_DISPLAY_3D,
} swatch_display_t;

typedef enum {
	COLOR_SPACE_AUTO, // sRGB for base color, otherwise linear
	COLOR_SPACE_LINEAR,
	COLOR_SPACE_SRGB,
	COLOR_SPACE_DIRECTX_NORMAL_MAP,
} color_space_t;

typedef enum {
	HISTORY_ACTION_PAINT,
	HISTORY_ACTION_EDIT_NODES,
	HISTORY_ACTION_NEW_LAYER,
	HISTORY_ACTION_NEW_BLACK_MASK,
	HISTORY_ACTION_NEW_WHITE_MASK,
	HISTORY_ACTION_NEW_FILL_MASK, // Fill masks are no longer made: steps saved before still undo
	HISTORY_ACTION_NEW_GROUP,
	HISTORY_ACTION_DELETE_LAYER,
	HISTORY_ACTION_CLEAR_LAYER,
	HISTORY_ACTION_DUPLICATE_LAYER,
	HISTORY_ACTION_ORDER_LAYERS,
	HISTORY_ACTION_MERGE_LAYERS,
	HISTORY_ACTION_APPLY_MASK,
	HISTORY_ACTION_INVERT_MASK,
	HISTORY_ACTION_TO_FILL_LAYER,
	HISTORY_ACTION_TO_FILL_MASK, // As NEW_FILL_MASK
	HISTORY_ACTION_TO_PAINT_LAYER,
	HISTORY_ACTION_TO_PAINT_MASK,
	HISTORY_ACTION_LAYER_OPACITY,
	HISTORY_ACTION_LAYER_BLENDING,
	HISTORY_ACTION_DELETE_NODE_GROUP,
	HISTORY_ACTION_NEW_MATERIAL,
	HISTORY_ACTION_DELETE_MATERIAL,
	HISTORY_ACTION_DUPLICATE_MATERIAL,
	HISTORY_ACTION_LAYER_VISIBLE,
	HISTORY_ACTION_LAYER_NAME,
	HISTORY_ACTION_LAYER_OBJECT,
	HISTORY_ACTION_LAYER_FILL, // Sources or projection of a fill layer or fill mask
	HISTORY_ACTION_SMART_MATERIAL,
	HISTORY_ACTION_NEW_BRUSH,
	HISTORY_ACTION_DELETE_BRUSH,
	HISTORY_ACTION_DUPLICATE_BRUSH,
	HISTORY_ACTION_NEW_SWATCH,
	HISTORY_ACTION_DELETE_SWATCH,
	HISTORY_ACTION_DUPLICATE_SWATCH,
	HISTORY_ACTION_REPLACE_SWATCHES,
	HISTORY_ACTION_EDIT_SWATCH,
	HISTORY_ACTION_MASK_STACK, // Effects of a mask stack added, removed, moved or edited
	HISTORY_ACTION_RESOLUTION, // Working resolution changed, layers kept (util/util_layer_resolution.c)
	HISTORY_ACTION_PATH,       // Points of a path layer added, removed or moved (util/util_path.c)
	HISTORY_ACTION_CLEAR_PAINT, // A mask's paint to black
	HISTORY_ACTION_FILL_PAINT,  // A mask's paint to white
	HISTORY_ACTION_LAYER_RAISE, // A layer's height raise (slot_layer_t.height_raise)
} history_action_t;

// Rounded corners of floating panels
typedef enum {
	UI_BASE_CORNER_TL = 1,
	UI_BASE_CORNER_TR = 2,
	UI_BASE_CORNER_BR = 4,
	UI_BASE_CORNER_BL = 8,
} ui_base_corner_t;

#define IMPORT_FOLDER_MAPS 7 // Base color, opacity, occlusion, roughness, metallic, normal, height

// What a pencil double tap or squeeze does
typedef enum {
	PENCIL_ACTION_SYSTEM,        // As set in the iPadOS settings
	PENCIL_ACTION_TOGGLE_ERASER, // Eraser, and back to the tool before
	PENCIL_ACTION_PREVIOUS_TOOL,
	PENCIL_ACTION_UNDO,
	PENCIL_ACTION_QUICK_MENU,
	PENCIL_ACTION_COLOR_PICKER, // Picker, and back to the tool before
	PENCIL_ACTION_OFF,
} pencil_action_t;

// Items of the quick menu
typedef enum {
	QUICK_MENU_NONE,
	QUICK_MENU_BRUSH,
	QUICK_MENU_ERASER,
	QUICK_MENU_PICKER,
	QUICK_MENU_FILL,
	QUICK_MENU_UNDO,
	QUICK_MENU_REDO,
	QUICK_MENU_SIZE,    // Drag to change the brush radius
	QUICK_MENU_OPACITY, // Drag to change the brush opacity
	QUICK_MENU_RECENT_BRUSH_1,
	QUICK_MENU_RECENT_BRUSH_2,
	QUICK_MENU_RECENT_BRUSH_3,
	QUICK_MENU_CLONE,
	QUICK_MENU_BLUR,
	QUICK_MENU_COUNT,
} quick_menu_item_t;

#define QUICK_MENU_SLOTS 8

// How a brush tip turns: at its fixed angle, with the stroke, or with where the pen points
typedef enum {
	BRUSH_ROTATION_FIXED,
	BRUSH_ROTATION_FOLLOW,
	BRUSH_ROTATION_AZIMUTH,
} brush_rotation_t;

// Brush tip shapes: round, generated in code (builtin_brushes.c), or an image from the library folder
typedef enum {
	TIP_NONE,
	TIP_CHALK,
	TIP_BRISTLE,
	TIP_DRY,
	TIP_SPLATTER,
	TIP_SPECKLE,
	TIP_STAR,
	TIP_STRANDS,
	TIP_SCALE,
	TIP_SQUARE,
	TIP_COUNT,
	TIP_IMAGE = 100,
} brush_tip_t;

// Material Studio: what a node of a studio material is for, kept in the high bits of its flags (studio_graph.c)
typedef enum {
	STUDIO_ROLE_NONE,
	STUDIO_ROLE_PATTERN, // Pattern node, absent for a plain layer
	STUDIO_ROLE_CELLVAR, // Mix Color of the pattern height and its cell value, feeds the ramp
	STUDIO_ROLE_RAMP,    // Color Ramp, the layer color
	STUDIO_ROLE_ROUGH,   // Map Range, the layer roughness
	STUDIO_ROLE_HEIGHT,  // Math multiply, the layer height
	STUDIO_ROLE_MASK,    // Curvature Mask, Direction Mask or Map Range of the pattern, where the layer shows
	STUDIO_ROLE_MIX,     // Material Mix over the layers below
	STUDIO_ROLE_METAL,   // Map Range, the layer metallic
	STUDIO_ROLE_OCC,     // Map Range, the layer occlusion, darker in the recesses with cavity
	STUDIO_ROLE_ALPHA,   // Map Range, the layer opacity, holes where the pattern is low with cutout
	STUDIO_ROLE_COUNT,
} studio_role_t;

typedef enum {
	STUDIO_MASK_FULL,
	STUDIO_MASK_EDGES,
	STUDIO_MASK_CAVITIES,
	STUDIO_MASK_UP,
	STUDIO_MASK_PATTERN,
	STUDIO_MASK_COUNT,
} studio_mask_t;

// Values of a studio layer made of one or more node inputs
typedef enum {
	STUDIO_VALUE_ROUGHNESS,
	STUDIO_VALUE_ROUGH_VAR,
	STUDIO_VALUE_METALLIC,
	STUDIO_VALUE_DEPTH,
	STUDIO_VALUE_CELL_VAR,
	STUDIO_VALUE_OPACITY,
	STUDIO_VALUE_MASK_AMOUNT,
	STUDIO_VALUE_MASK_SOFT,
	STUDIO_VALUE_MASK_BREAKUP,
	STUDIO_VALUE_MASK_INVERT,
	STUDIO_VALUE_METAL_VAR,
	STUDIO_VALUE_CAVITY,
	STUDIO_VALUE_EMISSION,
	STUDIO_VALUE_SUBSURFACE,
	STUDIO_VALUE_MASK_SCALE,
	STUDIO_VALUE_CUTOUT,
	STUDIO_VALUE_CELL_COLORS, // 1: the colors follow the cell value alone, a random color of the ramp each
	STUDIO_VALUE_COUNT,
} studio_value_t;

typedef struct studio_graph studio_graph_t; // types.h
