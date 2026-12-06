#include "svg-source.hpp"

#include <graphics/graphics.h>
#include <lunasvg.h>

#include <cstdint>
#include <memory>
#include <string>

struct SvgSource {
    obs_source_t *source = nullptr;
    gs_texture_t *texture = nullptr;
    uint32_t width = 0;
    uint32_t height = 0;
    std::string file;
};

static const char *svg_source_get_name(void *)
{
    return "SVG Image";
}

static void svg_source_release_texture(SvgSource *data)
{
    if (!data || !data->texture)
        return;

    

    obs_enter_graphics();
    gs_texture_destroy(data->texture);
    obs_leave_graphics();

    data->texture = nullptr;
    data->width = 0;
    data->height = 0;
}

static void svg_source_load(SvgSource *data, const char *file)
{
    if (!data) {
        
        return;
    }

    const std::string requested_file = file ? file : "";
    

    svg_source_release_texture(data);
    data->file = requested_file;

    if (data->file.empty()) {
        
        return;
    }

    std::unique_ptr<lunasvg::Document> document =
        lunasvg::Document::loadFromFile(data->file);

    if (!document) {
        
        return;
    }

    const double doc_width = document->width();
    const double doc_height = document->height();

    

    if (doc_width <= 0.0 || doc_height <= 0.0 ||
        doc_width > 16384.0 || doc_height > 16384.0) {
        
        return;
    }

    lunasvg::Bitmap bitmap = document->renderToBitmap(
        static_cast<uint32_t>(doc_width),
        static_cast<uint32_t>(doc_height));

    if (!bitmap.valid() || !bitmap.data()) {
        
        return;
    }

    data->width = bitmap.width();
    data->height = bitmap.height();

    const uint8_t *pixels = bitmap.data();

    

    obs_enter_graphics();
    data->texture = gs_texture_create(
        data->width, data->height, GS_BGRA, 1, &pixels, 0);
    obs_leave_graphics();

    if (!data->texture) {
        
        data->width = 0;
        data->height = 0;
        return;
    }

    
}

static void *svg_source_create(obs_data_t *settings, obs_source_t *source)
{
    auto *data = new SvgSource;
    data->source = source;

    const char *file = obs_data_get_string(settings, "file");
    

    svg_source_load(data, file);
    return data;
}

static void svg_source_destroy(void *opaque)
{
    auto *data = static_cast<SvgSource *>(opaque);
    if (!data)
        return;

    

    svg_source_release_texture(data);
    delete data;
}

static void svg_source_update(void *opaque, obs_data_t *settings)
{
    auto *data = static_cast<SvgSource *>(opaque);
    if (!data) {
        
        return;
    }

    const char *file = obs_data_get_string(settings, "file");
    const std::string requested_file = file ? file : "";

    

    if (data->file != requested_file)
        svg_source_load(data, file);
    else
        
}

static uint32_t svg_source_get_width(void *opaque)
{
    const auto *data = static_cast<const SvgSource *>(opaque);
    const uint32_t width = data ? data->width : 0;
    
    return width;
}

static uint32_t svg_source_get_height(void *opaque)
{
    const auto *data = static_cast<const SvgSource *>(opaque);
    const uint32_t height = data ? data->height : 0;
    
    return height;
}

static void svg_source_render(void *opaque, gs_effect_t *effect)
{
    auto *data = static_cast<SvgSource *>(opaque);
    if (!data || !data->texture || !effect)
        return;

    gs_eparam_t *image = gs_effect_get_param_by_name(effect, "image");
    if (!image)
        return;

    gs_effect_set_texture(image, data->texture);
    // OBS passes the active default effect to video_render(); draw directly.
    gs_draw_sprite(data->texture, 0, data->width, data->height);
}

static obs_properties_t *svg_source_properties(void *)
{
    
    obs_properties_t *props = obs_properties_create();
    obs_properties_add_path(props, "file", "SVG File",
                            OBS_PATH_FILE,
                            "SVG files (*.svg);;All files (*.*)", nullptr);
    return props;
}

static void svg_source_defaults(obs_data_t *settings)
{
    
    obs_data_set_default_string(settings, "file", "");
}

struct obs_source_info svg_source_info = {};

void svg_source_register()
{
    

    svg_source_info.id = "obs_svg_image_source";
    svg_source_info.type = OBS_SOURCE_TYPE_INPUT;
    svg_source_info.output_flags = OBS_SOURCE_VIDEO;
    svg_source_info.get_name = svg_source_get_name;
    svg_source_info.create = svg_source_create;
    svg_source_info.destroy = svg_source_destroy;
    svg_source_info.get_width = svg_source_get_width;
    svg_source_info.get_height = svg_source_get_height;
    svg_source_info.get_defaults = svg_source_defaults;
    svg_source_info.get_properties = svg_source_properties;
    svg_source_info.update = svg_source_update;
    svg_source_info.video_render = svg_source_render;
    svg_source_info.icon_type = OBS_ICON_TYPE_IMAGE;

    
}
