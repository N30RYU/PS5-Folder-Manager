/*
Copyright (C) 2027 PS5 Folder Manager contributors

This program is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.
*/

#ifdef __PROSPERO__

#include "defs.h"
#include "globals.h"
#include "log.h"
#include "system_includes.h"

#include "funcs.h"
#include "utilities.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <string>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <vector>

namespace {

constexpr char kVideoDirectory[] = SYS_TMP "pfm-video/";
constexpr char kLiveShellMarker[] = "/system_tmp/liveshell/injected";

uint32_t g_video_view_handle = 0;
uint32_t g_video_player_handle = 0;
MonoClass *g_video_view_class = nullptr;
MonoClass *g_video_player_class = nullptr;
std::string g_video_path;
std::string g_video_failed_path;
off_t g_video_failed_size = -1;
time_t g_video_failed_mtime = 0;
unsigned g_video_frames = 0;
unsigned g_video_retry_at = 0;
bool g_video_inner_loop_set = false;
unsigned g_video_at_end_frames = 0;
unsigned g_video_started_at = 0;
bool g_video_opened = false;
bool g_video_live_shell_conflict_logged = false;
bool g_video_initial_wait_started = false;
bool g_video_initial_wait_complete = false;
struct timespec g_video_initial_wait_time {};

bool is_mp4(const char *name) {
  const size_t length = name ? std::strlen(name) : 0;

  return length > 4 &&
         std::tolower(static_cast<unsigned char>(name[length - 4])) == '.' &&
         std::tolower(static_cast<unsigned char>(name[length - 3])) == 'm' &&
         std::tolower(static_cast<unsigned char>(name[length - 2])) == 'p' &&
         std::tolower(static_cast<unsigned char>(name[length - 1])) == '4';
}

bool live_shell_is_injected() {
  FILE *file = std::fopen(kLiveShellMarker, "r");

  if (!file)
    return false;

  long pid = -1;
  const int read = std::fscanf(file, "%ld", &pid);
  std::fclose(file);

  return read == 1 && pid == static_cast<long>(getpid());
}

bool find_video(std::string &path) {
  hen_log(INFO, "[PFM Video] scan 1: opening video directory");
  DIR *directory = opendir(kVideoDirectory);
  hen_log(INFO, "[PFM Video] scan 2: opendir result=%p", (void *)directory);

  if (!directory)
    return false;

  hen_log(INFO, "[PFM Video] scan 3: allocating candidate list");
  std::vector<std::string> candidates;

  while (true) {
    dirent *entry = readdir(directory);
    if (!entry) {
      hen_log(INFO, "[PFM Video] scan 4: readdir complete");
      break;
    }

    if (entry->d_name[0] == '.' || !is_mp4(entry->d_name))
      continue;

    hen_log(INFO, "[PFM Video] scan 5: MP4 entry=%s", entry->d_name);
    const std::string candidate =
        std::string(kVideoDirectory) + entry->d_name;
    struct stat info {};
    const int stat_result = stat(candidate.c_str(), &info);
    hen_log(INFO, "[PFM Video] scan 6: stat result=%d mode=0%o size=%lld",
            stat_result, stat_result == 0 ? (unsigned)info.st_mode : 0,
            stat_result == 0 ? (long long)info.st_size : 0LL);

    if (stat_result == 0 && S_ISREG(info.st_mode)) {
      hen_log(INFO, "[PFM Video] scan 7: adding MP4 candidate");
      candidates.push_back(candidate);
    }
  }

  hen_log(INFO, "[PFM Video] scan 8: closing directory");
  closedir(directory);
  hen_log(INFO, "[PFM Video] scan 9: directory closed; candidates=%zu",
          candidates.size());

  if (candidates.empty())
    return false;

  hen_log(INFO, "[PFM Video] scan 10: sorting candidates");
  std::sort(candidates.begin(), candidates.end());
  hen_log(INFO, "[PFM Video] scan 11: selecting first candidate");
  path = candidates.front();

  if (candidates.size() > 1)
    hen_log(WARN, "[PFM Video] More than one MP4 found; using %s",
            path.c_str());

  hen_log(INFO, "[PFM Video] scan 12: selected %s", path.c_str());
  return true;
}

bool invoke_method(MonoClass *klass, MonoObject *instance,
                   const char *name, int argc, void **args = nullptr) {
  MonoMethod *method = klass ? find_method(klass, name, argc) : nullptr;
  int ok = 0;

  if (!method)
    return false;

  invoke_managed(method, instance, args, &ok);
  return ok != 0;
}

MonoMethod *find_method_by_desc(MonoClass *klass, const char *description) {
  if (!klass || !description)
    return nullptr;

  MonoMethodDesc *desc = mono_method_desc_new(description, 1);
  if (!desc)
    return nullptr;

  MonoMethod *method = mono_method_desc_search_in_class(desc, klass);
  mono_method_desc_free(desc);
  return method;
}

uint32_t construct_pinned_method(const char *label, MonoClass *klass,
                                 MonoMethod *constructor, int argc,
                                 void **args) {
  hen_log(INFO, "[PFM Video] %s: constructor method=%p argc=%d", label,
          (void *)constructor, argc);

  if (!constructor || !klass || !Root_Domain) {
    hen_log(WARN, "[PFM Video] %s: constructor=%p class=%p Root_Domain=%p",
            label, (void *)constructor, (void *)klass, (void *)Root_Domain);
    return 0;
  }

  hen_log(INFO, "[PFM Video] %s: before mono_object_new", label);
  MonoObject *object = mono_object_new(Root_Domain, klass);
  hen_log(INFO, "[PFM Video] %s: after mono_object_new object=%p", label,
          (void *)object);
  if (!object)
    return 0;

  hen_log(INFO, "[PFM Video] %s: before mono_gchandle_new", label);
  const uint32_t handle = mono_gchandle_new(object, 1);
  hen_log(INFO, "[PFM Video] %s: after mono_gchandle_new handle=0x%x", label,
          handle);
  if (!handle)
    return 0;

  hen_log(INFO, "[PFM Video] %s: before mono_gchandle_get_target", label);
  MonoObject *pinned = mono_gchandle_get_target(handle);
  hen_log(INFO, "[PFM Video] %s: after mono_gchandle_get_target object=%p",
          label, (void *)pinned);

  int ok = 0;
  hen_log(INFO, "[PFM Video] %s: before invoke_managed .ctor", label);
  invoke_managed(constructor, pinned, args, &ok);
  hen_log(INFO, "[PFM Video] %s: after invoke_managed .ctor ok=%d", label,
          ok);

  if (!ok) {
    hen_log(INFO, "[PFM Video] %s: before freeing failed handle", label);
    mono_gchandle_free(handle);
    hen_log(INFO, "[PFM Video] %s: failed handle freed", label);
    return 0;
  }
  return handle;
}

uint32_t construct_pinned(const char *label, MonoClass *klass, int argc,
                          void **args) {
  hen_log(INFO, "[PFM Video] %s: resolving .ctor(%d)", label, argc);
  MonoMethod *constructor =
      klass ? find_method(klass, ".ctor", argc) : nullptr;
  return construct_pinned_method(label, klass, constructor, argc, args);
}
struct PinnedHandle {
  uint32_t value;

  explicit PinnedHandle(uint32_t handle) : value(handle) {}
  ~PinnedHandle() {
    if (value)
      mono_gchandle_free(value);
  }

  PinnedHandle(const PinnedHandle &) = delete;
  PinnedHandle &operator=(const PinnedHandle &) = delete;

  MonoObject *get() const {
    return value ? mono_gchandle_get_target(value) : nullptr;
  }

  uint32_t release() {
    const uint32_t handle = value;
    value = 0;
    return handle;
  }
};

bool start_video(const std::string &path) {
  MonoImage *pui =
      get_dll_image("/system_ex/common_ex/lib/Sce.PlayStation.PUI.dll");
  MonoImage *video =
      get_dll_image("/system_ex/common_ex/lib/Sce.Vsh.VideoPlayer.dll");
  MonoImage *background =
      get_dll_image("/system_ex/common_ex/lib/Sce.Vsh.ShellUI.BGLayer.dll");

  if (!pui || !video || !background) {
    hen_log(WARN, "[PFM Video] Sony PUI/Video/BGLayer assembly unavailable");
    return false;
  }

  MonoClass *view_class =
      mono_class_from_name(pui, "Sce.PlayStation.PUI.UI3", "VideoView");
  MonoClass *option_class =
      mono_class_from_name(pui, "Sce.PlayStation.PUI.UI3",
                           "VideoView/PlayOptionParam");
  MonoClass *widget_class =
      mono_class_from_name(pui, "Sce.PlayStation.PUI.UI3", "Widget");
  MonoClass *scene_class =
      mono_class_from_name(pui, "Sce.PlayStation.PUI.UI3", "Scene");
  MonoClass *player_class =
      mono_class_from_name(video, "Sce.Vsh.Video", "VideoPlayer");
  MonoClass *create_class =
      mono_class_from_name(video, "Sce.Vsh.Video",
                           "VideoPlayer/CreateOptionParam");
  MonoClass *plugin_class =
      mono_class_from_name(background, "Sce.Vsh.ShellUI.BGLayer",
                           "BGLayerPlugin");

  if (!view_class || !option_class || !widget_class || !scene_class ||
      !player_class || !create_class || !plugin_class) {
    hen_log(WARN, "[PFM Video] Required Sony video classes unavailable");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 1: resolving BGLayer instance");
  MonoRoot plugin(get_instance(plugin_class, "Instance"));
  MonoRoot root(plugin.get()
                    ? get_property_object(scene_class, plugin.get(),
                                          "RootWidget")
                    : nullptr);

  if (!plugin.get() || !root.get()) {
    hen_log(WARN, "[PFM Video] BGLayerPlugin root is not ready");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 2: BGLayer root ready; creating managed arguments");
  MonoRoot uri((MonoObject *)mono_string_new(Root_Domain, path.c_str()));
  MonoRoot content_type(
      (MonoObject *)mono_string_new(Root_Domain, "video/mp4"));
  MonoRoot user_agent((MonoObject *)mono_string_new(Root_Domain, ""));

  int core_type = 1;
  int create_mode = 1;
  int frame_size = 1;
  int render_buffer = 0;
  int core_resource = 3;
  int on_active = 4;
  int on_inactive = 2;
  int handler_mode = 0;
  uint32_t device_id = 0;

  void *create_args[12] = {
      uri.get(),          &core_type,     &create_mode,
      &frame_size,        &render_buffer, &core_resource,
      content_type.get(), &on_active,     &on_inactive,
      &handler_mode,      user_agent.get(), &device_id};
  hen_log(INFO, "[PFM Video] stage 3: constructing CreateOptionParam");
  PinnedHandle create_option(construct_pinned("CreateOptionParam", create_class, 12,
                                                    create_args));

  if (!create_option.get()) {
    hen_log(WARN, "[PFM Video] VideoPlayer options could not be created");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 4: CreateOptionParam ready; constructing VideoPlayer");
  MonoMethod *player_constructor = find_method_by_desc(
      player_class,
      ":.ctor(Sce.Vsh.Video.VideoPlayer/CreateOptionParam)");
  hen_log(INFO, "[PFM Video] VideoPlayer: exact constructor lookup=%p",
          (void *)player_constructor);
  void *player_args[1] = {create_option.get()};
  PinnedHandle player(construct_pinned_method(
      "VideoPlayer", player_class, player_constructor, 1, player_args));

  if (!player.get()) {
    hen_log(WARN, "[PFM Video] VideoPlayer creation failed");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 5: VideoPlayer ready; constructing VideoView");
  PinnedHandle play_option(construct_pinned("PlayOptionParam", option_class, 0, nullptr));
  void *view_args[1] = {play_option.get()};
  MonoMethod *view_constructor = find_method_by_desc(
      view_class,
      ":.ctor(Sce.PlayStation.PUI.UI3.VideoView/PlayOptionParam)");
  hen_log(INFO, "[PFM Video] VideoView: exact constructor lookup=%p",
          (void *)view_constructor);
  PinnedHandle view(play_option.get()
                        ? construct_pinned_method("VideoView", view_class,
                                                  view_constructor, 1,
                                                  view_args)
                        : 0);

  if (!view.get()) {
    hen_log(WARN, "[PFM Video] VideoView creation failed");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 6: VideoView constructed; configuring geometry and player");
  float x = 0.0f;
  float y = 0.0f;
  float width = 1920.0f;
  float height = 1080.0f;
  float opacity = 1.0f;
  uint8_t overwrite_blend = 3;

  const bool sized =
      set_property_value(view.get(), "X", &x) &&
      set_property_value(view.get(), "Y", &y) &&
      set_property_value(view.get(), "Width", &width) &&
      set_property_value(view.get(), "Height", &height) &&
      set_property_value(view.get(), "BlendMode", &overwrite_blend) &&
      set_property_value(view.get(), "Opacity", &opacity);

  bool update_player = true;
  void *set_player_args[2] = {player.get(), &update_player};

  if (!sized ||
      !invoke_method(view_class, view.get(), "SetPlayer", 2,
                     set_player_args)) {
    hen_log(WARN, "[PFM Video] VideoView configuration failed");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 7: VideoView configured; applying audio settings");
  bool muted = true;
  bool load = true;
  bool loop = true;
  void *one_bool[1] = {&muted};

  if (!invoke_method(player_class, player.get(),
                     "SetBGMSuppressionDisabled", 1, one_bool)) {
    invoke_method(widget_class, view.get(), "RemoveFromParent", 0);
    hen_log(WARN,
            "[PFM Video] Could not disable Sony BGM suppression; "
            "refusing to start video to protect game audio");
    return false;
  }

  if (!invoke_method(player_class, player.get(), "SetIsMuted", 1,
                     one_bool)) {
    invoke_method(widget_class, view.get(), "RemoveFromParent", 0);
    hen_log(WARN, "[PFM Video] VideoPlayer mute method unavailable");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 8: audio settings applied; attaching VideoView to RootWidget");
  void *append_args[1] = {view.get()};

  if (!invoke_method(widget_class, root.get(), "AppendChild", 1,
                     append_args)) {
    hen_log(WARN, "[PFM Video] Could not attach VideoView to BGLayer");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 9: VideoView attached; calling Init");
  one_bool[0] = &muted;
  invoke_method(player_class, player.get(),
                "SetBGMSuppressionDisabled", 1, one_bool);
  one_bool[0] = &load;

  if (!invoke_method(player_class, player.get(), "Init", 1, one_bool) ||
      !invoke_method(view_class, view.get(), "Play", 0)) {
    invoke_method(widget_class, view.get(), "RemoveFromParent", 0);
    hen_log(WARN, "[PFM Video] Video playback could not start");
    return false;
  }

  hen_log(INFO, "[PFM Video] stage 10: Init and Play returned; enabling loop and final audio state");
  one_bool[0] = &loop;
  invoke_method(player_class, player.get(), "SetLoop", 1, one_bool);
  one_bool[0] = &muted;
  invoke_method(player_class, player.get(), "SetIsMuted", 1, one_bool);
  invoke_method(player_class, player.get(),
                "SetBGMSuppressionDisabled", 1, one_bool);

  // The PinnedHandle instances already own pinned GC handles. Transfer those
  // handles to the persistent player state instead of allocating duplicates.
  hen_log(INFO, "[PFM Video] stage 11: player started; retaining managed handles");
  g_video_view_handle = view.release();
  g_video_player_handle = player.release();
  g_video_view_class = view_class;
  g_video_player_class = player_class;
  g_video_path = path;
  g_video_inner_loop_set = false;
  g_video_at_end_frames = 0;
  g_video_started_at = g_video_frames;
  g_video_opened = false;

  hen_log(INFO, "[PFM Video] Playing %s in a permanent BGLayer loop",
          g_video_path.c_str());
  return true;
}

} // namespace

void pfm_video_tick() {
  ++g_video_frames;

  // Let nexHEN/ShellUI finish startup before touching Sony's video pipeline.
  if (!g_video_initial_wait_complete) {
    struct timespec now {};
    if (!g_video_initial_wait_started) {
      if (clock_gettime(CLOCK_MONOTONIC, &g_video_initial_wait_time) != 0) {
        hen_log(WARN, "[PFM Video] Monotonic clock unavailable; delaying by frames");
        g_video_initial_wait_started = true;
        g_video_initial_wait_time.tv_sec = 0;
        g_video_initial_wait_time.tv_nsec = 0;
      } else {
        g_video_initial_wait_started = true;
      }
      return;
    }

    if (g_video_initial_wait_time.tv_sec == 0 &&
        g_video_initial_wait_time.tv_nsec == 0) {
      if (g_video_frames < 900)
        return;
    } else {
      if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return;
      const time_t elapsed_seconds =
          now.tv_sec - g_video_initial_wait_time.tv_sec;
      const long elapsed_nanoseconds =
          now.tv_nsec - g_video_initial_wait_time.tv_nsec;
      const int64_t elapsed_ms =
          static_cast<int64_t>(elapsed_seconds) * 1000 +
          elapsed_nanoseconds / 1000000;
      if (elapsed_ms < 15000)
        return;
    }

    g_video_initial_wait_complete = true;
    hen_log(INFO, "[PFM Video] Startup delay completed; checking for MP4");
  }

  if (g_video_view_handle) {
    if (g_video_frames % 15 == 0) {
      MonoRoot player(handle_target(g_video_player_handle));
      MonoRoot view(handle_target(g_video_view_handle));
      MonoRoot inner(view.get()
                         ? get_property_object(g_video_view_class, view.get(),
                                               "VideoPlayer")
                         : nullptr);

      if (!g_video_inner_loop_set && player.get() && inner.get()) {
        hen_log(INFO, "[PFM Video] periodic stage A: configuring inner VideoPlayer loop/audio");
        bool loop = true;
        void *args[1] = {&loop};

        const bool player_loop =
            invoke_method(g_video_player_class, player.get(), "SetLoop", 1,
                          args);
        const bool view_loop =
            invoke_method(g_video_player_class, inner.get(), "SetLoop", 1,
                          args);
        bool muted = true;
        args[0] = &muted;
        const bool view_muted =
            invoke_method(g_video_player_class, inner.get(), "SetIsMuted", 1,
                          args);
        const bool view_bgm =
            invoke_method(g_video_player_class, inner.get(),
                          "SetBGMSuppressionDisabled", 1, args);
        g_video_inner_loop_set =
            player_loop && view_loop && view_muted && view_bgm;
      }

      if (view.get()) {
        hen_log(DEBUG, "[PFM Video] periodic stage B: reading Position and Duration");
        MonoRoot position(
            get_property_object(g_video_view_class, view.get(), "Position"));
        MonoRoot duration(
            get_property_object(g_video_view_class, view.get(), "Duration"));
        const uint64_t pos = MonoResult<uint64_t>(position.get());
        const uint64_t length = MonoResult<uint64_t>(duration.get());

        if (length || pos)
          g_video_opened = true;

        if (!g_video_opened &&
            g_video_frames - g_video_started_at >= 300) {
          hen_log(WARN,
                  "[PFM Video] MP4 did not open; restoring Sony background");
          struct stat failed_info {};
          if (stat(g_video_path.c_str(), &failed_info) == 0) {
            g_video_failed_path = g_video_path;
            g_video_failed_size = failed_info.st_size;
            g_video_failed_mtime = failed_info.st_mtime;
          }
          invoke_method(g_video_view_class, view.get(), "Stop", 0);
          remove_widget(&g_video_view_handle);
          release_handle(&g_video_player_handle);
          g_video_view_class = nullptr;
          g_video_player_class = nullptr;
          g_video_inner_loop_set = false;
          g_video_at_end_frames = 0;
          g_video_retry_at = g_video_frames + 300;
          return;
        }

        if (g_video_opened && length && pos >= length)
          ++g_video_at_end_frames;
        else
          g_video_at_end_frames = 0;

        if (g_video_at_end_frames >= 3) {
          uint64_t zero = 0;
          void *args[1] = {&zero};
          int ok = 0;

          invoke_by_desc(g_video_view_class, ":Play(ulong)", view.get(), args,
                         &ok);
          if (ok)
            hen_log(WARN,
                    "[PFM Video] Rewound the MP4 after its loop stalled");
          else
            hen_log(WARN,
                    "[PFM Video] The Play(ulong) fallback is unavailable");
          g_video_at_end_frames = 0;
        }
      }
    }

    return;
  }

  if (g_video_frames < g_video_retry_at ||
      (g_video_frames != 1 && g_video_frames % 300 != 0))
    return;

  if (live_shell_is_injected()) {
    if (!g_video_live_shell_conflict_logged) {
      g_video_live_shell_conflict_logged = true;
      hen_log(WARN,
              "[PFM Video] Original LiveShell is active in this ShellUI; "
              "PFM video player skipped to avoid two VideoViews");
    }
    return;
  }

  std::string path;
  hen_log(INFO, "[PFM Video] scan: calling find_video");
  const bool found_video = find_video(path);
  hen_log(INFO, "[PFM Video] scan: find_video returned=%d path=%s",
          found_video ? 1 : 0, found_video ? path.c_str() : "(none)");
  if (!found_video)
    return;

  if (path == g_video_failed_path) {
    struct stat current_info {};
    if (stat(path.c_str(), &current_info) == 0 &&
        current_info.st_size == g_video_failed_size &&
        current_info.st_mtime == g_video_failed_mtime)
      return;

    g_video_failed_path.clear();
    g_video_failed_size = -1;
    g_video_failed_mtime = 0;
  }

  hen_log(INFO, "[PFM Video] scan: entering start_video");
  if (!start_video(path)) {
    g_video_retry_at = g_video_frames + 300;
    return;
  }

  g_video_retry_at = 0;
}

#endif
