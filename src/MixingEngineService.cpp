#include "MixingEngineService.h"
#include <iostream>
#include <memory>


/**
 * TODO: Implement MixingEngineService constructor
 */
MixingEngineService::MixingEngineService()
    : decks(), active_deck(1), auto_sync(false), bpm_tolerance(0)
{
    decks[0] = decks[1] = nullptr;
    std::cout << "[MixingEngineService] Initialized with 2 empty decks." << std::endl;
}

/**
 * TODO: Implement MixingEngineService destructor
 */
MixingEngineService::~MixingEngineService() {
        std::cout << "[MixingEngineService] Cleaning up decks..." << std::endl;
        if(decks[0]) delete decks[0];
        if(decks[1]) delete decks[1];
        decks[0] = decks[1] = nullptr;
    }


MixingEngineService::MixingEngineService(const MixingEngineService& other) : 
active_deck(other.active_deck), auto_sync(other.auto_sync), bpm_tolerance(other.bpm_tolerance){
    decks[0] = other.decks[0]->clone().release();
    decks[1] = other.decks[1]->clone().release();
}
MixingEngineService& MixingEngineService::operator=(const MixingEngineService& other){
    delete decks[0];
    delete decks[1];

    decks[0] = other.decks[0];
    decks[1] = other.decks[1];

    active_deck = other.active_deck;
    auto_sync = other.auto_sync;
    bpm_tolerance = other.bpm_tolerance;
    return *this;
}

/**
 * TODO: Implement loadTrackToDeck method
 * @param track: Reference to the track to be loaded
 * @return: Index of the deck where track was loaded, or -1 on failure
 */
int MixingEngineService::loadTrackToDeck(const AudioTrack& track) {
    std::cout << "\n=== Loading Track to Deck ===" << std::endl;
    auto copy = PointerWrapper<AudioTrack>(track.clone());
    if(!copy){
        #ifdef DEBUG
            std::cout << "[ERROR] Track: " << track.get_title() << "failed to clone" << std::endl;
        #endif
        return -1;
    }
    auto target_deck = (1 - active_deck)%2;

    std::cout << "[Deck Switch] Target deck: " << target_deck << std::endl;
    if(decks[target_deck]){
        delete decks[target_deck];
        decks[target_deck] = nullptr;
    }
    copy->load();
    copy->analyze_beatgrid();

    if(auto_sync && !can_mix_tracks(copy)) 
        sync_bpm(copy);


    active_deck = target_deck;

     if(decks[active_deck]){
        #ifdef DEBUG
            std::cout << "[Unload] Unloading previous deck " << active_deck << 
            " (" << decks[active_deck]->get_title() << ")" << std::endl;
        #endif
        delete decks[active_deck];
    }
    decks[active_deck] = copy.release();
    std::cout << "[Load Complete] '" << decks[target_deck]->get_title() << "' is now loaded on deck " << target_deck << std::endl;

    
    std::cout << "[Active Deck] Switched to deck " << active_deck << std::endl;
    return active_deck;
}

/**
 * @brief Display current deck status
 */
void MixingEngineService::displayDeckStatus() const {
    std::cout << "\n=== Deck Status ===\n";
    for (size_t i = 0; i < 2; ++i) {
        if (decks[i])
            std::cout << "Deck " << i << ": " << decks[i]->get_title() << "\n";
        else
            std::cout << "Deck " << i << ": [EMPTY]\n";
    }
    std::cout << "Active Deck: " << active_deck << "\n";
    std::cout << "===================\n";
}

/**
 * TODO: Implement can_mix_tracks method
 * 
 * Check if two tracks can be mixed based on BPM difference.
 * 
 * @param track: Track to check for mixing compatibility
 * @return: true if BPM difference <= tolerance, false otherwise
 */
bool MixingEngineService::can_mix_tracks(const PointerWrapper<AudioTrack>& track) const {
    if(!decks[active_deck] || !track) return false;
    auto diff = decks[active_deck]->get_bpm() - track->get_bpm();
    return -bpm_tolerance <= diff && diff <= bpm_tolerance;
}

/**
 * TODO: Implement sync_bpm method
 * @param track: Track to synchronize with active deck
 */
void MixingEngineService::sync_bpm(const PointerWrapper<AudioTrack>& track) const {
    if(!decks[active_deck]){
        std::cout << "[Sync BPM] Cannot sync - one of the decks is empty." << std::endl;
    }
    else if(track){
        int originalBpm = track->get_bpm();
        int newBpm = (originalBpm + decks[active_deck]->get_bpm()) / 2;
        track->sync_bpm(newBpm);
        std::cout << "[Sync BPM] Syncing BPM from " << originalBpm << " to " << newBpm << std::endl;
    }

}
