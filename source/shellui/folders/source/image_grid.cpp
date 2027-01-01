/*
Copyright (C) 2027 N30RYU

This program is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#include "log.h"
#include "system_includes.h"

#include "folders.h"
#include "toolbox_internal.h"
#include "utilities.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <strings.h>

namespace {
constexpr size_t kVisibleImages = 6;
constexpr float kPanelY = 350.0f;
constexpr float kPanelHeight = 700.0f;
constexpr float kImageSize = 250.0f;
constexpr float kColumnCenters[] = {320.0f, 960.0f, 1600.0f};
constexpr float kRowTops[] = {12.0f, 370.0f};

uint32_t grid_scene_handle;
uint32_t grid_container_handle;
uint32_t grid_highlights[kVisibleImages];
uint32_t grid_images[kVisibleImages];
uint32_t grid_labels[kVisibleImages];
std::vector<std::string> grid_paths;
size_t grid_first = SIZE_MAX;

void release_grid() {
  for (size_t i = 0; i < kVisibleImages; ++i) {
    remove_widget(&grid_labels[i]);
    remove_widget(&grid_images[i]);
    remove_widget(&grid_highlights[i]);
  }

  remove_widget(&grid_container_handle);
  release_handle(&grid_scene_handle);
  grid_paths.clear();
  grid_first = SIZE_MAX;
}

bool png_dimensions(const std::string &path, uint32_t &width,
                    uint32_t &height) {
  width = height = 0;
  int fd = open(path.c_str(), O_RDONLY);

  if (fd < 0)
    return false;

  uint8_t header[24] = {};
  const ssize_t got = read(fd, header, sizeof(header));
  close(fd);

  if (got != (ssize_t)sizeof(header) ||
      memcmp(header, "\x89PNG\r\n\x1a\n", 8))
    return false;

  width = (uint32_t(header[16]) << 24) |
          (uint32_t(header[17]) << 16) |
          (uint32_t(header[18]) << 8) | header[19];
  height = (uint32_t(header[20]) << 24) |
           (uint32_t(header[21]) << 16) |
           (uint32_t(header[22]) << 8) | header[23];

  return width && height;
}

std::string image_name(const std::string &path) {
  const size_t slash = path.find_last_of('/');
  std::string name =
      slash == std::string::npos ? path : path.substr(slash + 1);

  if (name.size() > 4 &&
      !strcasecmp(name.c_str() + name.size() - 4, ".png"))
    name.resize(name.size() - 4);

  return name;
}

bool build_grid(MonoObject *scene, MonoObject *root,
                const std::vector<std::string> &paths, size_t first) {
  release_grid();

  MonoRoot panel(create_panel("pfm_folder_image_grid", 0.0f, kPanelY,
                              1920.0f, kPanelHeight, 0.025f, 0.025f, 0.03f,
                              1.0f));

  if (!panel.get()) {
    hen_log(WARN, "[Folders] Image grid panel could not be created");
    return false;
  }

  Set_Property(mono_object_get_class(panel.get()), panel.get(), "Visible", true);

  if (!widget_append_child(root, panel.get())) {
    hen_log(WARN, "[Folders] Image grid panel could not be attached");
    return false;
  }

  grid_container_handle = mono_gchandle_new(panel.get(), 0);
  grid_scene_handle = mono_gchandle_new_weakref(scene, 0);
  grid_paths = paths;
  grid_first = first;

  if (paths.empty()) {
    MonoRoot font(create_ui_font(28, 0, 0));
    MonoRoot label(create_label_ui3(
        "pfm_folder_image_empty", 500.0f, 300.0f,
        folder_text("no_images").c_str(), font.get(), 1.0f, 1.0f, 1.0f,
        1.0f));

    if (label.get() && widget_append_child(panel.get(), label.get()))
      grid_labels[0] = mono_gchandle_new(label.get(), 0);

    return true;
  }

  for (size_t slot = 0; slot < kVisibleImages; ++slot) {
    const size_t index = first + slot;

    if (index >= paths.size())
      break;

    const float center = kColumnCenters[slot % 3];
    const float top = kRowTops[slot / 3];
    const float frame_x = center - 150.0f;
    const float image_x = center - kImageSize / 2.0f;
    float image_y = top;
    float image_width = kImageSize;
    float image_height = kImageSize;

    uint32_t source_width = 0, source_height = 0;
    if (png_dimensions(paths[index], source_width, source_height)) {
      const float scale =
          std::min(kImageSize / (float)source_width,
                   kImageSize / (float)source_height);
      image_width = source_width * scale;
      image_height = source_height * scale;
      image_y += (kImageSize - image_height) / 2.0f;
    }

    MonoRoot highlight(create_panel(
        ("pfm_folder_image_highlight_" + std::to_string(slot)).c_str(),
        frame_x, top - 8.0f, 300.0f, 330.0f, 0.12f, 0.42f, 0.9f, 1.0f));

    if (highlight.get()) {
      Set_Property(mono_object_get_class(highlight.get()), highlight.get(),
                   "Visible", false);
      if (widget_append_child(panel.get(), highlight.get()))
        grid_highlights[slot] = mono_gchandle_new(highlight.get(), 0);
    }

    const std::string uri = doubled_slashes(paths[index]);
    MonoRoot image(create_image(
        ("pfm_folder_image_" + std::to_string(index)).c_str(), image_x,
        image_y, image_width, image_height, uri.c_str()));

    if (image.get() && widget_append_child(panel.get(), image.get()))
      grid_images[slot] = mono_gchandle_new(image.get(), 0);
    else
      hen_log(WARN, "[Folders] Image grid could not load %s",
              paths[index].c_str());

    MonoRoot font(create_ui_font(24, 0, 0));
    const std::string name = image_name(paths[index]);
    MonoRoot label(create_label_ui3(
        ("pfm_folder_image_name_" + std::to_string(index)).c_str(),
        center - 190.0f, top + 270.0f, name.c_str(), font.get(), 1.0f, 1.0f,
        1.0f, 1.0f));

    if (label.get()) {
      MonoClass *klass = mono_object_get_class(label.get());
      Set_Property(klass, label.get(), "FitWidthToText", false);
      Set_Property(klass, label.get(), "FitHeightToText", false);
      Set_Property(klass, label.get(), "Width", 380.0f);
      Set_Property(klass, label.get(), "Height", 48.0f);
      Set_Property(klass, label.get(), "HorizontalAlignment", 1);

      if (widget_append_child(panel.get(), label.get()))
        grid_labels[slot] = mono_gchandle_new(label.get(), 0);
    }
  }

  hen_log(DEBUG, "[Folders] Image grid shows entries %lu-%lu of %lu",
          (unsigned long)(first + 1),
          (unsigned long)std::min(first + kVisibleImages, paths.size()),
          (unsigned long)paths.size());

  return true;
}
}

void sync_folder_image_grid() {
  MonoRoot manager(app_singleton("Sce.Vsh.ShellUI.Settings.Core", "UIManager"));

  if (!manager.get()) {
    release_grid();
    return;
  }

  MonoRoot scene(get_property_object(mono_object_get_class(manager.get()),
                                     manager.get(), "CurrentScene"));

  if (!scene.get() || get_property_value(scene.get(), "Id") != "id_folder_image") {
    release_grid();
    return;
  }

  MonoRoot root(get_property_object(mono_object_get_class(scene.get()),
                                    scene.get(), "RootWidget"));

  if (!root.get()) {
    release_grid();
    return;
  }

  const std::vector<std::string> paths = folder_image_files();
  size_t selected = SIZE_MAX;

  MonoRoot focused(call_method(manager.get(), "GetFocusedMenuItem", 0));
  const std::string id =
      focused.get() ? get_property_value(focused.get(), "Id") : std::string();

  constexpr char prefix[] = "id_folder_image_file_";
  if (id.starts_with(prefix)) {
    const std::string digits = id.substr(sizeof(prefix) - 1);
    char *end = nullptr;
    const unsigned long parsed = std::strtoul(digits.c_str(), &end, 10);

    if (end && *end == '\0' && parsed < paths.size())
      selected = (size_t)parsed;
  }

  size_t first = grid_first == SIZE_MAX ? 0 : grid_first;
  if (selected != SIZE_MAX)
    first = (selected / kVisibleImages) * kVisibleImages;
  else if (paths != grid_paths)
    first = 0;

  if (paths.empty())
    first = 0;
  else if (first >= paths.size())
    first = ((paths.size() - 1) / kVisibleImages) * kVisibleImages;

  const bool rebuild =
      !grid_container_handle || handle_target(grid_container_handle) == nullptr ||
      handle_target(grid_scene_handle) != scene.get() || paths != grid_paths ||
      first != grid_first;

  if (rebuild && !build_grid(scene.get(), root.get(), paths, first))
    return;

  for (size_t slot = 0; slot < kVisibleImages; ++slot) {
    MonoRoot highlight(handle_target(grid_highlights[slot]));

    if (highlight.get())
      Set_Property(mono_object_get_class(highlight.get()), highlight.get(),
                   "Visible", selected != SIZE_MAX &&
                                  selected == grid_first + slot);
  }
}
