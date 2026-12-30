/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (c) Enlightenment Development Team
 */

#include "equation_theme.h"
#include "equation_intl.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

const Equation_Theme_Info equation_theme_catalog[5]
  = { { "observatory", N_("Observatory"), N_("Midnight instruments / cyan starlight") },
       { "atelier", N_("Atelier"), N_("Warm paper / a study in numbers") },
       { "crazy_lab", N_("Crazy Lab"), N_("Glass cathodes / high voltage arithmetic") },
       { "midnight", N_("Midnight"), N_("Elaro blues / rocking waveform") },
       { "clarity", N_("Clarity"), N_("Follows your desktop palette") } };

static bool
equation_theme_valid(const char *path)
{
   return path && edje_file_group_exists(path, "equation/frame")
          && edje_file_group_exists(path, "equation/display")
          && edje_file_group_exists(path, "equation/result-row")
          && edje_file_group_exists(path, "equation/icon/copy")
          && edje_file_group_exists(path, "elm/button/base/default");
}

bool
equation_theme_resolve(const char *name, char *path, size_t capacity)
{
   if (!name) return false;
   bool known = false;
   for (unsigned i = 0; i < EINA_C_ARRAY_LENGTH(equation_theme_catalog); ++i)
     if (!strcmp(name, equation_theme_catalog[i].name)) known = true;
   if (!known) return false;
   char executable[PATH_MAX];
   ssize_t length = readlink("/proc/self/exe", executable, sizeof(executable) - 1);
   bool development = false;
   if (length > 0)
     {
        executable[length] = 0;
        size_t root_length = strlen(EQUATION_BUILD_ROOT);
        development
          = !strncmp(executable, EQUATION_BUILD_ROOT, root_length) && executable[root_length] == '/';
     }
   int count;
   if (development)
     count = snprintf(path, capacity, "%s/%s/equation_%s.edj", EQUATION_THEME_BUILD_DIR, name, name);
   else
     count = snprintf(path, capacity, "%s/equation_%s.edj", EQUATION_THEME_INSTALL_DIR, name);
   return count >= 0 && (size_t)count < capacity && equation_theme_valid(path);
}

void
equation_theme_display_set(Evas_Object *display, const char *value)
{
   size_t length = strlen(value);
   bool digits = length > 0 && length <= 14;
   for (size_t i = 0; i < length; ++i)
     if (!strchr("0123456789.-+eE", value[i])) digits = false;
   elm_object_part_text_set(display, "equation.value", value);
   for (size_t i = 0; i < 14; ++i)
     {
        char part[40], digit[2] = { 0 };
        snprintf(part, sizeof(part), "equation.digit.%zu", i);
        if (digits && i + length >= 14) digit[0] = value[i + length - 14];
        if (edje_object_part_exists(elm_layout_edje_get(display), part))
          elm_object_part_text_set(display, part, digit);
     }
   elm_layout_signal_emit(display, digits ? "equation,digits" : "equation,compact", "equation");
}

/* A theme asks for native window decorations with the data item
 * "equation.theme.native" = "1" (Clarity does; the others draw their own). */
bool
equation_theme_native(const char *path)
{
   const char *value = path ? edje_file_data_get(path, "equation.theme.native") : NULL;
   return value && !strcmp(value, "1");
}

/* Colour classes used by the Clarity theme. They are copied from the system
 * Elementary theme so the calculator follows its light/dark palette. */
static const char *const equation_theme_color_classes[] = {
   ":bg", ":fg", ":selected", "/bg/normal/frame", "/bg/normal/entry", "/bg/normal/button",
   "/bg/pressed/button", "/fg/disabled/button", "/bg/selected/list/item",
   "/fg/normal/frame/separator" /* EQ-OVERLAY */
};
static Evas_Object *equation_theme_color_window;
static Ecore_Event_Handler *equation_theme_color_handler;

static void
equation_theme_colors_sync(void)
{
   if (!equation_theme_color_window) return;
   /* Probe a separate theme: the application theme is an overlay on the
    * default one and would hide the system's own button. */
   Elm_Theme *probe = elm_theme_new();
   elm_theme_set(probe, elm_theme_get(NULL));
   Evas_Object *layout = elm_layout_add(equation_theme_color_window);
   elm_object_theme_set(layout, probe);
   for (unsigned i = 0; i < EINA_C_ARRAY_LENGTH(equation_theme_color_classes); ++i)
     edje_color_class_del(equation_theme_color_classes[i]);
   if (elm_layout_theme_set(layout, "button", "base", "default"))
     {
        Evas_Object *edje = elm_layout_edje_get(layout);
        for (unsigned i = 0; i < EINA_C_ARRAY_LENGTH(equation_theme_color_classes); ++i)
          {
             int c[12];
             if (edje_object_color_class_get(edje, equation_theme_color_classes[i], &c[0], &c[1],
                                             &c[2], &c[3], &c[4], &c[5], &c[6], &c[7], &c[8], &c[9],
                                             &c[10], &c[11]))
               edje_color_class_set(equation_theme_color_classes[i], c[0], c[1], c[2], c[3], c[4],
                                    c[5], c[6], c[7], c[8], c[9], c[10], c[11]);
          }
     }
   /* EQ-OVERLAY: los overlays de Elementary (palette_editor) ganan al valor del tema */
   {
      const Eina_List *ol;
      const Elm_Color_Overlay *ov;

      EINA_LIST_FOREACH(elm_config_color_overlay_list_get(), ol, ov)
        edje_color_class_set(ov->color_class,
                             ov->color.r, ov->color.g, ov->color.b, ov->color.a,
                             ov->outline.r, ov->outline.g, ov->outline.b, ov->outline.a,
                             ov->shadow.r, ov->shadow.g, ov->shadow.b, ov->shadow.a);
   }
   evas_object_del(layout);
   elm_theme_free(probe);
}

static Eina_Bool
equation_theme_colors_changed(void *data EINA_UNUSED, int type EINA_UNUSED, void *event EINA_UNUSED)
{
   equation_theme_colors_sync();
   return ECORE_CALLBACK_PASS_ON;
}

static void
equation_theme_colors_window_deleted(void *data EINA_UNUSED, Evas *canvas EINA_UNUSED,
                                     Evas_Object *object EINA_UNUSED, void *event EINA_UNUSED)
{
   equation_theme_color_window = NULL;
   if (equation_theme_color_handler) ecore_event_handler_del(equation_theme_color_handler);
   equation_theme_color_handler = NULL;
}

void
equation_theme_colors_watch(Evas_Object *window)
{
   equation_theme_color_window = window;
   evas_object_event_callback_add(window, EVAS_CALLBACK_DEL, equation_theme_colors_window_deleted,
                                  NULL);
   if (!equation_theme_color_handler)
     equation_theme_color_handler
       = ecore_event_handler_add(ELM_EVENT_CONFIG_ALL_CHANGED, equation_theme_colors_changed, NULL);
   equation_theme_colors_sync();
}

/* "equation.theme.simple_wide" = "1": in Simple mode the keypad uses the full
 * width instead of sitting between two decorative side panels. */
bool
equation_theme_simple_wide(const char *path)
{
   const char *value = path ? edje_file_data_get(path, "equation.theme.simple_wide") : NULL;
   return value && !strcmp(value, "1");
}

/* "equation.theme.ambient" = "0": the theme has no ambient animations, so the
 * settings menu does not offer the switch. Themes without the item keep it. */
bool
equation_theme_ambient(const char *path)
{
   const char *value = path ? edje_file_data_get(path, "equation.theme.ambient") : NULL;
   return !(value && !strcmp(value, "0"));
}
