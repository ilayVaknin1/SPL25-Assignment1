#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>


DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist), library() {}

DJLibraryService::~DJLibraryService(){
    for(AudioTrack* t: library){
        delete t;
    }
}

/**
 * @brief Load a playlist from track indices referencing the library
 * @param library_tracks Vector of track info from config
 */
void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) {
    for(auto track : library_tracks){
        
        std::vector<std::string> artists = std::vector<std::string>();
        for(auto artist : track.artists){
            artists.push_back(" ");
        }
        
        AudioTrack* newTrack;
        if(track.type == "MP3"){
            newTrack = new MP3Track(track.title, artists, track.duration_seconds, track.bpm, track.extra_param1, track.extra_param2);
            library.push_back(newTrack);
            #ifdef DEBUG
                std::cout << "- MP3: MP3Track created: " << track.extra_param1 << " kbps" << std::endl;
            #endif
        }
        else if (track.type == "WAV"){
            newTrack = new WAVTrack(track.title, artists, track.duration_seconds, track.bpm, track.extra_param1, track.extra_param2);
            library.push_back(newTrack);
            #ifdef DEBUG
                std::cout << "- WAV: WAVTrack created: " << track.extra_param1 << "Hz/" << track.extra_param2 << "bit" << std::endl;
            #endif
        }
    }
    std::cout << "[INFO] Track library built: "<< library_tracks.size() << " tracks loaded\n";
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
    int count = 0;
    playlist = Playlist(playlist_name);
    for(size_t index : track_indices){
        if(index >= library.size() || index <= 0){
            #ifdef DEBUG
                std::cout << "[WARNING] Invalid track index: " << index << std::endl;
            #endif
        }

        AudioTrack* track = library[index - 1];
        auto copy = track->clone();
        if(!copy){
            #ifdef DEBUG
                std::cout << "[Warning] track "<< track->get_title() << " failed to clone. skipping" << std::endl;
            #endif
        }
        else{
            copy->load();
            copy->analyze_beatgrid();
            playlist.add_track(copy.release());
            count++;
            //std::cout << "Added " << track-> get_title() << " to playlist " << playlist_name << std::endl; double print
        }
    }

    std::cout << "[INFO] Playlist loaded: " << playlist_name << " (" << count << " tracks)" << std::endl;
}
/**
 * TODO: Implement getTrackTitles method
 * @return Vector of track titles in the playlist
 */
std::vector<std::string> DJLibraryService::getTrackTitles() const {
    std::vector<std::string> titles = {};
    std::vector<AudioTrack*> tracks = playlist.getTracks();
    for(AudioTrack* audioTrack : tracks)
        titles.push_back(audioTrack->get_title());

    return titles;
}
