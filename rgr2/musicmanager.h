#ifndef MUSIC_MANAGER_H
#define MUSIC_MANAGER_H

#include <string>
#include <vector>
#include <deque>
#include <list>
#include "track.h"

class MusicManager {
private:
    std::vector<Track> playlist;     
    std::deque<Track> playNextQueue;   
    std::list<Track> history;        

    size_t historyLimit;               
    size_t saveInterval;               
    size_t tracksAddedSinceSave;      

    std::string historyFileName;

    void trimHistory();
    void saveHistoryToFile();

public:
    MusicManager(size_t historyLimit = 50, size_t saveInterval = 5,
                 const std::string& historyFile = "history.txt");

    void addTrackToPlaylist(const Track& track);
    void removeTrackFromPlaylist(int id);
    void playTrackByNumber(size_t n);
    void skipForward(size_t n);
    void skipBackward(size_t n);
    void swapTracks(size_t n1, size_t n2);
    void printPlaylist() const;

    void addToPlayNextFront(const Track& track);
    void addToPlayNextBack(const Track& track);
    Track playNext();
    void printPlayNextQueue() const;

    void addToHistory(const Track& track);
    void removeFromHistory(int id);
    void printHistory() const;
    void loadHistoryFromFile();
};

#endif
