#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>


DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist) {}
/**
 * @brief Load a playlist from track indices referencing the library
 * @param library_tracks Vector of track info from config
 */
DJLibraryService::~DJLibraryService() {
    std::cout << "[DJLibraryService] Cleaning up library and canonical tracks." << std::endl; 
    for (AudioTrack* track : library) {
        delete track;
    }
    library.clear(); 
}
void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) {
    for (const auto& info : library_tracks) {
        AudioTrack* new_track = nullptr;
        if (info.type == "MP3") {
            new_track = new MP3Track(info.title, info.artists, info.duration_seconds, info.bpm, 
                                     info.extra_param1, info.extra_param2);
            std::cout << "MP3: MP3Track created: " << info.extra_param1 << " kbps" << std::endl; 
        } else if (info.type == "WAV") {
            new_track = new WAVTrack(info.title, info.artists, info.duration_seconds, info.bpm, 
                                      info.extra_param1, info.extra_param2);
            std::cout << "WAV: WAVTrack created: " << info.extra_param1 << "Hz/" << info.extra_param2 << "bit" << std::endl; 
        }
        if (new_track) {
            library.push_back(new_track); 
        } else {
            std::cerr << "[ERROR] Unknown track type encountered: " << info.type << std::endl;
        }
    }
    std::cout << "[INFO] Track library built: " << library.size() << " tracks loaded." << std::endl;
}

/**
 * @brief Display the current state of the DJ library playlist
 * 
 */
void DJLibraryService::displayLibrary() const {
    std::cout << "=== DJ Library Playlist: " 
              << playlist.get_name() << " ===" << std::endl;

    if (playlist.is_empty()) {
        std::cout << "[INFO] Playlist is empty.\n";
        return;
    }

    // Let Playlist handle printing all track info
    playlist.display();

    std::cout << "Total duration: " << playlist.get_total_duration() << " seconds" << std::endl;
}

/**
 * @brief Get a reference to the current playlist
 * 
 * @return Playlist& 
 */
Playlist& DJLibraryService::getPlaylist() {
    // Your implementation here
    return playlist;
}

/**
 * TODO: Implement findTrack method
 * 
 * HINT: Leverage Playlist's find_track method
 */
AudioTrack* DJLibraryService::findTrack(const std::string& track_title) {
    return playlist.find_track(track_title);
}

void DJLibraryService::loadPlaylistFromIndices(const std::string& playlist_name, 
                                               const std::vector<int>& track_indices) {
      std::cout << "[INFO] Loading playlist: " << playlist_name << std::endl; 
      for (int ind : track_indices) {
        if (ind < 1 || ind > static_cast<int>(library.size())) {
        std::cout << "[WARNING] Invalid track index: " << ind << std::endl;
        continue;
        }
        AudioTrack* track = library[ind-1];
        PointerWrapper<AudioTrack> clone_wrapper =  track->clone();
        AudioTrack* cloned_track = clone_wrapper.release();
        if(!clone_wrapper){
            std::cerr << "[ERROR] Track: \"" << track->get_title() << "\" failed to clone." << std::endl;
            continue;
        }
        cloned_track->load();
        cloned_track->analyze_beatgrid();
        playlist.add_track(cloned_track);
        std::cout << "Added '" << cloned_track->get_title() << "' to playlist '" << playlist_name << "'" << std::endl;
    }
   std::cout << "[INFO] Playlist loaded: " << playlist_name << " (" << playlist.getTracks().size() << " tracks)" << std::endl;
}
/**
 * TODO: Implement getTrackTitles method
 * @return Vector of track titles in the playlist
 */
std::vector<std::string> DJLibraryService::getTrackTitles() const {
    std::vector<std::string> titles;
    std::vector<AudioTrack*> tracks = playlist.getTracks();
    for (const auto& track : tracks) {
        if (track) { 
            titles.push_back(track->get_title());
        }
    }
    return titles;
}
