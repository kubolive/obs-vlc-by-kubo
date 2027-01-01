#ifdef _WIN32
#include <windows.h>
#endif

#include <util/platform.h>
#include "vlc-video-plugin.h"

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("vlc-video", "en-US")
MODULE_EXPORT const char *obs_module_description(void)
{
	return "VLC playlist source";
}

/* libvlc core */
LIBVLC_NEW libvlc_new_;
LIBVLC_RELEASE libvlc_release_;
LIBVLC_FREE libvlc_free_;
LIBVLC_GET_VERSION libvlc_get_version_;
LIBVLC_CLOCK libvlc_clock_;
LIBVLC_EVENT_ATTACH libvlc_event_attach_;

/* libvlc media */
LIBVLC_MEDIA_NEW_PATH libvlc_media_new_path_;
LIBVLC_MEDIA_NEW_LOCATION libvlc_media_new_location_;
LIBVLC_MEDIA_ADD_OPTION libvlc_media_add_option_;
LIBVLC_MEDIA_RELEASE libvlc_media_release_;
LIBVLC_MEDIA_RETAIN libvlc_media_retain_;
LIBVLC_MEDIA_GET_META libvlc_media_get_meta_;
LIBVLC_MEDIA_TRACKS_GET libvlc_media_tracks_get_;
LIBVLC_MEDIA_TRACKS_RELEASE libvlc_media_tracks_release_;

/* libvlc media player */
LIBVLC_MEDIA_PLAYER_NEW libvlc_media_player_new_;
LIBVLC_MEDIA_PLAYER_NEW_FROM_MEDIA libvlc_media_player_new_from_media_;
LIBVLC_MEDIA_PLAYER_RELEASE libvlc_media_player_release_;
LIBVLC_VIDEO_SET_CALLBACKS libvlc_video_set_callbacks_;
LIBVLC_VIDEO_SET_FORMAT_CALLBACKS libvlc_video_set_format_callbacks_;
LIBVLC_AUDIO_SET_CALLBACKS libvlc_audio_set_callbacks_;
LIBVLC_AUDIO_SET_FORMAT_CALLBACKS libvlc_audio_set_format_callbacks_;
LIBVLC_MEDIA_PLAYER_PLAY libvlc_media_player_play_;
LIBVLC_MEDIA_PLAYER_STOP libvlc_media_player_stop_;
LIBVLC_MEDIA_PLAYER_GET_TIME libvlc_media_player_get_time_;
LIBVLC_MEDIA_PLAYER_SET_TIME libvlc_media_player_set_time_;
LIBVLC_VIDEO_GET_SIZE libvlc_video_get_size_;
LIBVLC_MEDIA_PLAYER_EVENT_MANAGER libvlc_media_player_event_manager_;
LIBVLC_MEDIA_PLAYER_GET_STATE libvlc_media_player_get_state_;
LIBVLC_MEDIA_PLAYER_GET_LENGTH libvlc_media_player_get_length_;
LIBVLC_MEDIA_PLAYER_GET_MEDIA libvlc_media_player_get_media_;

/* libvlc media list */
LIBVLC_MEDIA_LIST_NEW libvlc_media_list_new_;
LIBVLC_MEDIA_LIST_RELEASE libvlc_media_list_release_;
LIBVLC_MEDIA_LIST_ADD_MEDIA libvlc_media_list_add_media_;
LIBVLC_MEDIA_LIST_LOCK libvlc_media_list_lock_;
LIBVLC_MEDIA_LIST_UNLOCK libvlc_media_list_unlock_;
LIBVLC_MEDIA_LIST_EVENT_MANAGER libvlc_media_list_event_manager_;

/* libvlc media list player */
LIBVLC_MEDIA_LIST_PLAYER_NEW libvlc_media_list_player_new_;
LIBVLC_MEDIA_LIST_PLAYER_RELEASE libvlc_media_list_player_release_;
LIBVLC_MEDIA_LIST_PLAYER_PLAY libvlc_media_list_player_play_;
LIBVLC_MEDIA_LIST_PLAYER_PAUSE libvlc_media_list_player_pause_;
LIBVLC_MEDIA_LIST_PLAYER_STOP libvlc_media_list_player_stop_;
LIBVLC_MEDIA_LIST_PLAYER_SET_MEDIA_PLAYER
libvlc_media_list_player_set_media_player_;
LIBVLC_MEDIA_LIST_PLAYER_SET_MEDIA_LIST libvlc_media_list_player_set_media_list_;
LIBVLC_MEDIA_LIST_PLAYER_EVENT_MANAGER libvlc_media_list_player_event_manager_;
LIBVLC_MEDIA_LIST_PLAYER_SET_PLAYBACK_MODE
libvlc_media_list_player_set_playback_mode_;
LIBVLC_MEDIA_LIST_PLAYER_NEXT libvlc_media_list_player_next_;
LIBVLC_MEDIA_LIST_PLAYER_PREVIOUS libvlc_media_list_player_previous_;

/* dynamic track management */
LIBVLC_AUDIO_GET_TRACK_DESCRIPTION libvlc_audio_get_track_description_;
LIBVLC_AUDIO_SET_TRACK libvlc_audio_set_track_;
LIBVLC_AUDIO_GET_TRACK libvlc_audio_get_track_;
LIBVLC_AUDIO_GET_TRACK_COUNT libvlc_audio_get_track_count_;
LIBVLC_VIDEO_GET_SPU_DESCRIPTION libvlc_video_get_spu_description_;
LIBVLC_VIDEO_SET_SPU libvlc_video_set_spu_;
LIBVLC_VIDEO_GET_SPU libvlc_video_get_spu_;
LIBVLC_VIDEO_GET_SPU_COUNT libvlc_video_get_spu_count_;
LIBVLC_TRACK_DESCRIPTION_LIST_RELEASE libvlc_track_description_list_release_;

/* media list operations */
LIBVLC_MEDIA_LIST_INSERT_MEDIA libvlc_media_list_insert_media_;
LIBVLC_MEDIA_LIST_REMOVE_INDEX libvlc_media_list_remove_index_;
LIBVLC_MEDIA_LIST_COUNT libvlc_media_list_count_;
LIBVLC_MEDIA_LIST_ITEM_AT_INDEX libvlc_media_list_item_at_index_;
LIBVLC_MEDIA_LIST_INDEX_OF_ITEM libvlc_media_list_index_of_item_;

/* media MRL */
LIBVLC_MEDIA_GET_MRL libvlc_media_get_mrl_;

void *libvlc_module = NULL;
void *libvlc_core_module = NULL;

CONFIG_PUT_PSZ config_PutPsz_ = NULL;
CONFIG_PUT_INT config_PutInt_ = NULL;
CONFIG_PUT_FLOAT config_PutFloat_ = NULL;

libvlc_instance_t *libvlc = NULL;
uint64_t time_start = 0;

static bool load_vlc_funcs(void)
{
#define LOAD_VLC_FUNC(func)                                     \
	do {                                                    \
		func##_ = os_dlsym(libvlc_module, #func);       \
		if (!func##_) {                                 \
			blog(LOG_WARNING,                       \
			     "[vlc-video]: Could not func VLC " \
			     "function %s, VLC loading failed", \
			     #func);                            \
			return false;                           \
		}                                               \
	} while (false)

#define LOAD_VLC_FUNC_OPT(func)                                         \
	do {                                                            \
		func##_ = os_dlsym(libvlc_module, #func);               \
		if (!func##_) {                                         \
			blog(LOG_INFO,                                  \
			     "[vlc-video]: Optional VLC function %s "   \
			     "not found, related feature disabled",     \
			     #func);                                    \
		}                                                       \
	} while (false)

	/* libvlc core */
	LOAD_VLC_FUNC(libvlc_new);
	LOAD_VLC_FUNC(libvlc_release);
	LOAD_VLC_FUNC_OPT(libvlc_free);
	LOAD_VLC_FUNC(libvlc_get_version);
	LOAD_VLC_FUNC(libvlc_clock);
	LOAD_VLC_FUNC(libvlc_event_attach);

	/* libvlc media */
	LOAD_VLC_FUNC(libvlc_media_new_path);
	LOAD_VLC_FUNC(libvlc_media_new_location);
	LOAD_VLC_FUNC(libvlc_media_add_option);
	LOAD_VLC_FUNC(libvlc_media_release);
	LOAD_VLC_FUNC(libvlc_media_retain);
	LOAD_VLC_FUNC(libvlc_media_get_meta);
	LOAD_VLC_FUNC(libvlc_media_tracks_get);
	LOAD_VLC_FUNC(libvlc_media_tracks_release);

	/* libvlc media player */
	LOAD_VLC_FUNC(libvlc_media_player_new);
	LOAD_VLC_FUNC(libvlc_media_player_new_from_media);
	LOAD_VLC_FUNC(libvlc_media_player_release);
	LOAD_VLC_FUNC(libvlc_video_set_callbacks);
	LOAD_VLC_FUNC(libvlc_video_set_format_callbacks);
	LOAD_VLC_FUNC(libvlc_audio_set_callbacks);
	LOAD_VLC_FUNC(libvlc_audio_set_format_callbacks);
	LOAD_VLC_FUNC(libvlc_media_player_play);
	LOAD_VLC_FUNC(libvlc_media_player_stop);
	LOAD_VLC_FUNC(libvlc_media_player_get_time);
	LOAD_VLC_FUNC(libvlc_media_player_set_time);
	LOAD_VLC_FUNC(libvlc_video_get_size);
	LOAD_VLC_FUNC(libvlc_media_player_event_manager);
	LOAD_VLC_FUNC(libvlc_media_player_get_state);
	LOAD_VLC_FUNC(libvlc_media_player_get_length);
	LOAD_VLC_FUNC(libvlc_media_player_get_media);

	/* libvlc media list */
	LOAD_VLC_FUNC(libvlc_media_list_new);
	LOAD_VLC_FUNC(libvlc_media_list_release);
	LOAD_VLC_FUNC(libvlc_media_list_add_media);
	LOAD_VLC_FUNC(libvlc_media_list_lock);
	LOAD_VLC_FUNC(libvlc_media_list_unlock);
	LOAD_VLC_FUNC(libvlc_media_list_event_manager);

	/* libvlc media list player */
	LOAD_VLC_FUNC(libvlc_media_list_player_new);
	LOAD_VLC_FUNC(libvlc_media_list_player_release);
	LOAD_VLC_FUNC(libvlc_media_list_player_play);
	LOAD_VLC_FUNC(libvlc_media_list_player_pause);
	LOAD_VLC_FUNC(libvlc_media_list_player_stop);
	LOAD_VLC_FUNC(libvlc_media_list_player_set_media_player);
	LOAD_VLC_FUNC(libvlc_media_list_player_set_media_list);
	LOAD_VLC_FUNC(libvlc_media_list_player_event_manager);
	LOAD_VLC_FUNC(libvlc_media_list_player_set_playback_mode);
	LOAD_VLC_FUNC(libvlc_media_list_player_next);
	LOAD_VLC_FUNC(libvlc_media_list_player_previous);

	/* dynamic track management (optional for older VLC compatibility) */
	LOAD_VLC_FUNC_OPT(libvlc_audio_get_track_description);
	LOAD_VLC_FUNC_OPT(libvlc_audio_set_track);
	LOAD_VLC_FUNC_OPT(libvlc_audio_get_track);
	LOAD_VLC_FUNC_OPT(libvlc_audio_get_track_count);
	LOAD_VLC_FUNC_OPT(libvlc_video_get_spu_description);
	LOAD_VLC_FUNC_OPT(libvlc_video_set_spu);
	LOAD_VLC_FUNC_OPT(libvlc_video_get_spu);
	LOAD_VLC_FUNC_OPT(libvlc_video_get_spu_count);
	LOAD_VLC_FUNC_OPT(libvlc_track_description_list_release);

	/* media list operations (optional for older VLC compatibility) */
	LOAD_VLC_FUNC_OPT(libvlc_media_list_insert_media);
	LOAD_VLC_FUNC_OPT(libvlc_media_list_remove_index);
	LOAD_VLC_FUNC_OPT(libvlc_media_list_count);
	LOAD_VLC_FUNC_OPT(libvlc_media_list_item_at_index);
	LOAD_VLC_FUNC_OPT(libvlc_media_list_index_of_item);

	/* media MRL */
	LOAD_VLC_FUNC_OPT(libvlc_media_get_mrl);

#undef LOAD_VLC_FUNC_OPT

#ifdef _WIN32
	libvlc_core_module = (void *)GetModuleHandleA("libvlccore.dll");
	if (!libvlc_core_module)
		libvlc_core_module = os_dlopen("libvlccore.dll");
#elif !defined(__APPLE__)
	libvlc_core_module = os_dlopen("libvlccore.so.9");
	if (!libvlc_core_module)
		libvlc_core_module = os_dlopen("libvlccore.so");
#endif
	/* On macOS, libvlc_core_module was already opened in load_libvlc_module() */

	if (libvlc_core_module) {
		config_PutPsz_ = os_dlsym(libvlc_core_module, "config_PutPsz");
		config_PutInt_ = os_dlsym(libvlc_core_module, "config_PutInt");
		config_PutFloat_ = os_dlsym(libvlc_core_module, "config_PutFloat");
	}

	return true;
}

static bool load_libvlc_module(void)
{
#ifdef _WIN32
	char *path_utf8 = NULL;
	wchar_t path[1024];
	LSTATUS status;
	DWORD size;
	HKEY key;

	memset(path, 0, 1024 * sizeof(wchar_t));

	status = RegOpenKeyW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\VideoLAN\\VLC", &key);
	if (status != ERROR_SUCCESS)
		return false;

	size = (DWORD)(sizeof(path) - sizeof(L"\\libvlc.dll"));
	status = RegQueryValueExW(key, L"InstallDir", NULL, NULL, (LPBYTE)path, &size);
	if (status == ERROR_SUCCESS) {
		size_t max_chars = sizeof(path) / sizeof(path[0]);
		path[max_chars - 1] = L'\0';
		const wchar_t *suffix = L"\\libvlc.dll";
		size_t cur_len = wcslen(path);
		size_t suf_len = wcslen(suffix);
		if (cur_len + suf_len < max_chars) {
			wcscat(path, suffix);
			os_wcs_to_utf8_ptr(path, 0, &path_utf8);
			libvlc_module = os_dlopen(path_utf8);
			bfree(path_utf8);
		}
	}

	RegCloseKey(key);
#else

/* According to otoolo -L, this is what libvlc.dylib wants. */
#ifdef __APPLE__
#define LIBVLC_DIR "/Applications/VLC.app/Contents/MacOS/"
#define LIBVLC_CORE_FILE LIBVLC_DIR "lib/libvlccore.dylib"
#define LIBVLC_FILE LIBVLC_DIR "lib/libvlc.5.dylib"
	setenv("VLC_PLUGIN_PATH", LIBVLC_DIR "plugins", false);
	libvlc_core_module = os_dlopen(LIBVLC_CORE_FILE);

	if (!libvlc_core_module)
		return false;
#else
#define LIBVLC_FILE "libvlc.so.5"
#endif
	libvlc_module = os_dlopen(LIBVLC_FILE);
#ifdef __APPLE__
	if (!libvlc_module && libvlc_core_module) {
		os_dlclose(libvlc_core_module);
		libvlc_core_module = NULL;
	}
#endif

#endif

	return libvlc_module != NULL;
}

extern struct obs_source_info vlc_source_info;

bool load_libvlc(void)
{
	if (libvlc)
		return true;

	const char *argv[] = {
		"--avcodec-hw=any",
		"--deinterlace=0",
		"--no-metadata-network-access",
		"--no-video-title-show",
		"--no-stats",
		"--file-caching=100",
		"--sout-mux-caching=50",
	};
	libvlc = libvlc_new_(sizeof(argv) / sizeof(argv[0]), argv);
	if (!libvlc) {
		blog(LOG_INFO, "[vlc-video]: Couldn't create libvlc instance");
		return false;
	}

	time_start = (uint64_t)libvlc_clock_() * 1000ULL;
	return true;
}

bool obs_module_load(void)
{
	if (!load_libvlc_module()) {
		blog(LOG_INFO, "[vlc-video]: Couldn't find VLC installation, "
			       "VLC video source disabled");
		return true;
	}

	if (!load_vlc_funcs())
		return true;

	blog(LOG_INFO, "[vlc-video]: VLC %s found, VLC video source enabled", libvlc_get_version_());

	obs_register_source(&vlc_source_info);
	return true;
}

void obs_module_unload(void)
{
	if (libvlc)
		libvlc_release_(libvlc);
#ifdef __APPLE__
	if (libvlc_core_module)
		os_dlclose(libvlc_core_module);
#endif
	if (libvlc_module)
		os_dlclose(libvlc_module);
}
