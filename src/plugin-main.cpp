#include <obs-module.h>
#include "svg-source.hpp"

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("obs-svg-image-source", "en-US")

#ifndef PLUGIN_BUILD_VERSION
#define PLUGIN_BUILD_VERSION "development"
#endif

MODULE_EXPORT const char *obs_module_description(void)
{
    return "Native SVG image source for OBS Studio";
}

bool obs_module_load(void)
{
    svg_source_register();
    obs_register_source(&svg_source_info);
    blog(LOG_INFO, "[SVG Image] Module loaded (build %s)", PLUGIN_BUILD_VERSION);
    return true;
}

void obs_module_unload(void)
{
}
