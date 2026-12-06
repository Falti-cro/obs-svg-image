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
    uint64_t render_calls = 0;
};

static const char *svg_source_get_name(void *)
{
    return "SVG Image";
}

static void svg_source_release_texture(SvgSource *data)
{
    if (!data || !data->texture)
        return;

    blog(LOG_INFO,
         "[obs-svg-image] Releasing texture %p (%ux%u) for source '%s'",
         static_cast<void *>(data->texture), data->width, data->height,
         data->source ? obs_source_get_name(data->source) : "(unknown)");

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
        blog(LOG_ERROR, "[obs-svg-image] Load requested with null source data");
        return;
    }

    const std::string requested_file = file ? file : "";
    blog(LOG_INFO, "[obs-svg-image] Loading SVG '%s' (source='%s')",
         requested_file.c_str(),
         data->source ? obs_source_get_name(data->source) : "(unknown)");

    svg_source_release_texture(data);
    data->file = requested_file;
    data->render_calls = 0;

    if (data->file.empty()) {
        blog(LOG_WARNING, "[obs-svg-image] No SVG file selected");
        return;
    }

    std::unique_ptr<lunasvg::Document> document =
        lunasvg::Document::loadFromFile(data->file);

    if (!document) {
        blog(LOG_ERROR, "[obs-svg-image] LunaSVG failed to load file: '%s'",
             data->file.c_str());
        return;
    }

    const double doc_width = document->width();
    const double doc_height = document->height();

    blog(LOG_INFO,
         "[obs-svg-image] SVG document loaded: document size=%.2fx%.2f",
         doc_width, doc_height);

    if (doc_width <= 0.0 || doc_height <= 0.0 ||
        doc_width > 16384.0 || doc_height > 16384.0) {
        blog(LOG_ERROR,
             "[obs-svg-image] Invalid SVG dimensions %.2fx%.2f in '%s'",
             doc_width, doc_height, data->file.c_str());
        return;
    }

    lunasvg::Bitmap bitmap = document->renderToBitmap(
        static_cast<uint32_t>(doc_width),
        static_cast<uint32_t>(doc_height));

    if (!bitmap.valid() || !bitmap.data()) {
        blog(LOG_ERROR,
             "[obs-svg-image] LunaSVG bitmap render failed "
             "(valid=%s, data=%p) for '%s'",
             bitmap.valid() ? "true" : "false",
             static_cast<const void *>(bitmap.data()), data->file.c_str());
        return;
    }

    data->width = bitmap.width();
    data->height = bitmap.height();

    const uint8_t *pixels = bitmap.data();

    blog(LOG_INFO,
         "[obs-svg-image] Bitmap ready: %ux%u, stride=%u, pixels=%p; "
         "uploading as GS_BGRA",
         data->width, data->height, bitmap.stride(),
         static_cast<const void *>(pixels));

    obs_enter_graphics();
    data->texture = gs_texture_create(
        data->width, data->height, GS_BGRA, 1, &pixels, 0);
    obs_leave_graphics();

    if (!data->texture) {
        blog(LOG_ERROR,
             "[obs-svg-image] OBS texture creation FAILED "
             "(%ux%u, format=GS_BGRA) for '%s'",
             data->width, data->height, data->file.c_str());
        data->width = 0;
        data->height = 0;
        return;
    }

    blog(LOG_INFO,
         "[obs-svg-image] OBS texture created successfully: %p (%ux%u)",
         static_cast<void *>(data->texture), data->width, data->height);
}

static void *svg_source_create(obs_data_t *settings, obs_source_t *source)
{
    auto *data = new SvgSource;
    data->source = source;

    const char *file = obs_data_get_string(settings, "file");
    blog(LOG_INFO, "[obs-svg-image] Source create: source='%s', file='%s'",
         source ? obs_source_get_name(source) : "(unknown)",
         file ? file : "");

    svg_source_load(data, file);
    return data;
}

static void svg_source_destroy(void *opaque)
{
    auto *data = static_cast<SvgSource *>(opaque);
    if (!data)
        return;

    blog(LOG_INFO,
         "[obs-svg-image] Source destroy: source='%s', render calls=%llu",
         data->source ? obs_source_get_name(data->source) : "(unknown)",
         static_cast<unsigned long long>(data->render_calls));

    svg_source_release_texture(data);
    delete data;
}

static void svg_source_update(void *opaque, obs_data_t *settings)
{
    auto *data = static_cast<SvgSource *>(opaque);
    if (!data) {
        blog(LOG_ERROR, "[obs-svg-image] Update called with null source data");
        return;
    }

    const char *file = obs_data_get_string(settings, "file");
    const std::string requested_file = file ? file : "";

    blog(LOG_INFO, "[obs-svg-image] Source update: current='%s', requested='%s'",
         data->file.c_str(), requested_file.c_str());

    if (data->file != requested_file)
        svg_source_load(data, file);
    else
        blog(LOG_INFO, "[obs-svg-image] Source update: file unchanged; no reload");
}

static uint32_t svg_source_get_width(void *opaque)
{
    const auto *data = static_cast<const SvgSource *>(opaque);
    const uint32_t width = data ? data->width : 0;
    blog(LOG_DEBUG, "[obs-svg-image] get_width -> %u", width);
    return width;
}

static uint32_t svg_source_get_height(void *opaque)
{
    const auto *data = static_cast<const SvgSource *>(opaque);
    const uint32_t height = data ? data->height : 0;
    blog(LOG_DEBUG, "[obs-svg-image] get_height -> %u", height);
    return height;
}

static void svg_source_render(void *opaque, gs_effect_t *effect)
{
    auto *data = static_cast<SvgSource *>(opaque);
    if (!data) {
        blog(LOG_ERROR, "[obs-svg-image] Render called with null source data");
        return;
    }

    ++data->render_calls;
    if (data->render_calls <= 5 || data->render_calls % 300 == 0) {
        blog(LOG_INFO,
             "[obs-svg-image] Render #%llu: texture=%p, size=%ux%u, effect=%p",
             static_cast<unsigned long long>(data->render_calls),
             static_cast<void *>(data->texture), data->width, data->height,
             static_cast<void *>(effect));
    }

    if (!data->texture) {
        if (data->render_calls == 1)
            blog(LOG_WARNING,
                 "[obs-svg-image] Render skipped: no texture (file='%s')",
                 data->file.c_str());
        return;
    }

    if (!effect) {
        if (data->render_calls == 1)
            blog(LOG_ERROR, "[obs-svg-image] Render skipped: effect is null");
        return;
    }

    gs_eparam_t *image = gs_effect_get_param_by_name(effect, "image");
    if (!image) {
        if (data->render_calls == 1)
            blog(LOG_ERROR,
                 "[obs-svg-image] Render skipped: effect has no 'image' parameter");
        return;
    }

    gs_effect_set_texture(image, data->texture);

    // OBS passes the active default effect to video_render(). Do not start
    // another gs_effect_loop() here; draw directly like OBS's native image source.
    gs_draw_sprite(data->texture, 0, data->width, data->height);

    if (data->render_calls <= 5)
        blog(LOG_INFO, "[obs-svg-image] Render #%llu: gs_draw_sprite completed",
             static_cast<unsigned long long>(data->render_calls));
}

static obs_properties_t *svg_source_properties(void *)
{
    blog(LOG_INFO, "[obs-svg-image] Properties requested");
    obs_properties_t *props = obs_properties_create();
    obs_properties_add_path(props, "file", "SVG File",
                            OBS_PATH_FILE,
                            "SVG files (*.svg);;All files (*.*)", nullptr);
    return props;
}

static void svg_source_defaults(obs_data_t *settings)
{
    blog(LOG_INFO, "[obs-svg-image] Applying source defaults");
    obs_data_set_default_string(settings, "file", "");
}

struct obs_source_info svg_source_info = {};

void svg_source_register()
{
    blog(LOG_INFO, "[obs-svg-image] Registering source definition");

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

    blog(LOG_INFO, "[obs-svg-image] Source definition initialized (id='%s')",
         svg_source_info.id);
}
