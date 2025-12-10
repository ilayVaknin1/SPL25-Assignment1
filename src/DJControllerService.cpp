#include "DJControllerService.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>

DJControllerService::DJControllerService(size_t cache_size)
    : cache(cache_size) {}
/**
 * TODO: Implement loadTrackToCache method
 */
int DJControllerService::loadTrackToCache(AudioTrack& track) {
    if(cache.contains(track.get_title())){
        cache.get(track.get_title());
        return 1;
    }
    auto copy = track.clone().release();
    if(!copy){
        #ifdef DEBUG
            std::cout << "[ERROR] Track: " << track.get_title() << "failed to clone" << std::endl;
        #endif
        return 0;
    }
    #ifdef DEBUG
        std::cout << "Loading Track " << copy->get_title() << " to cache..." << std::endl;
    #endif
    copy->load();
    copy->analyze_beatgrid();
    bool put_result = cache.put(PointerWrapper<AudioTrack>(copy));
    if(put_result) return -1;
    else return 0;
}

void DJControllerService::set_cache_size(size_t new_size) {
    cache.set_capacity(new_size);
}
//implemented
void DJControllerService::displayCacheStatus() const {
    std::cout << "\n=== Cache Status ===\n";
    cache.displayStatus();
    std::cout << "====================\n";
}

/**
 * TODO: Implement getTrackFromCache method
 */
AudioTrack* DJControllerService::getTrackFromCache(const std::string& track_title) {
    AudioTrack* res = cache.get(track_title);
    if(!res) std::cout << "[Warning] Track " << track_title << " does not exist in cache" << std::endl;
    return res;
}
