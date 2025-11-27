#include "MixingEngineService.h"
#include <iostream>
#include <memory>


/**
 * TODO: Implement MixingEngineService constructor
 */
MixingEngineService::MixingEngineService()
    : active_deck(0),auto_sync(false), 
      bpm_tolerance(0)
{
decks[0] = nullptr;
decks[1] = nullptr;
std::cout << "[MixingEngineService] Initialized with 2 empty decks." << std::endl;
}
MixingEngineService::MixingEngineService(const MixingEngineService& other) = delete;
/**
 * TODO: Implement MixingEngineService destructor
 */
MixingEngineService::~MixingEngineService() {
std::cout << "[MixingEngineService] Cleaning up decks.... " << std::endl;
if (decks[0] != nullptr) {
        delete decks[0];
    }
decks[0] = nullptr;
if (decks[1] != nullptr) {
        delete decks[1];
    }
decks[1] = nullptr;
}



/**
 * TODO: Implement loadTrackToDeck method
 * @param track: Reference to the track to be loaded
 * @return: Index of the deck where track was loaded, or -1 on failure
 */
int MixingEngineService::loadTrackToDeck(const AudioTrack& track) {
    const std::string title = track.get_title();
    int previous_active_deck = active_deck; 
    int target_deck = -1;
    if (decks[0] == nullptr) { 
        target_deck = 0;
    } else if (decks[1] == nullptr) { 
        target_deck = 1;
    } else {
        target_deck = 1 - active_deck; 
    }
    if (target_deck == -1) {
        std::cerr << "[ERROR] Cannot determine target deck for track: " << title << std::endl;
        return -1;
    }

    std::cout << "\n=== Loading Track to Deck ===" << std::endl;
    
    PointerWrapper<AudioTrack> clone_wrapper = track.clone();
    
    if (!clone_wrapper) {
        std::cerr << "[ERROR] Track: \"" << title << "\" failed to clone." << std::endl;
        return -1; 
    }

    std::cout << "[Deck Switch] Target deck: " << target_deck << std::endl;
    
    if (decks[target_deck] != nullptr) {
        delete decks[target_deck];
        decks[target_deck] = nullptr;
    }

    clone_wrapper->load(); 
    clone_wrapper->analyze_beatgrid(); 
    
    if (decks[previous_active_deck] != nullptr && auto_sync) {
        if (!can_mix_tracks(clone_wrapper)) { 
            sync_bpm(clone_wrapper); 
        }
    }

    decks[target_deck] = clone_wrapper.release();
   std::cout << "[Load Complete] '" << title << "' is now loaded on deck " << target_deck << std::endl;

    if (decks[previous_active_deck] != nullptr) {
        std::cout << "[Unload] Unloading previous deck " << previous_active_deck << std::endl;
        delete decks[previous_active_deck];
        decks[previous_active_deck] = nullptr;
    }   

    active_deck = target_deck;
    std::cout << "[Active Deck] Switched to deck " << active_deck << std::endl;

    return target_deck;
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
    if(decks[active_deck]==nullptr){
        return false;
    }
    if(!track){
        return false;
    }
    int bpm1 = decks[active_deck]->get_bpm();
    int bpm2 = track->get_bpm();
    if(bpm1>=bpm2){
      return bpm_tolerance>=(bpm1-bpm2);
    }
    else{
      return bpm_tolerance>=(bpm2-bpm1);
    }
}

/**
 * TODO: Implement sync_bpm method
 * @param track: Track to synchronize with active deck
 */
void MixingEngineService::sync_bpm(const PointerWrapper<AudioTrack>& track) const {
    if (decks[active_deck] == nullptr || !track) {
        return; 
    }
    int bpm1 = decks[active_deck]->get_bpm();
    int bpm2 = track->get_bpm();
    double avg_calc = (bpm1 + bpm2) / 2.0;
    int average_bpm = (int)(avg_calc + 0.5);
    track->set_bpm(average_bpm);
    std::cout << "[Sync BPM] Syncing BPM from " << bpm2
              << " to " << average_bpm << std::endl;
}
