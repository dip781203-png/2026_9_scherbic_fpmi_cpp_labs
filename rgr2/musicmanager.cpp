#include "musicmanager.h"
#include <fstream>
#include <algorithm>

MusicManager::MusicManager(size_t historyLimit, size_t saveInterval,
                           const std::string& historyFile)
    : historyLimit(historyLimit),
      saveInterval(saveInterval),
      tracksAddedSinceSave(0),
      historyFileName(historyFile) {}

void MusicManager::addTrackToPlaylist(const Track& track) {
    playlist.push_back(track);
}

void MusicManager::removeTrackFromPlaylist(int id) {
    for (auto it = playlist.begin(); it != playlist.end(); ++it) {
        if (it->id == id) {
            playlist.erase(it);
            return;
        }
    }
}

void MusicManager::playTrackByNumber(size_t n) {
    if (n == 0 || n > playlist.size()) {
        std::cout << "Track number " << n << " not found!" << std::endl;
        return;
    }
    Track& track = playlist[n - 1];
    std::cout << "Now playing: ";
    track.print();
    addToHistory(track);
}

void MusicManager::skipForward(size_t n) {
    std::cout << "Skipping forward by " << n << " track(s)" << std::endl;
}

void MusicManager::skipBackward(size_t n) {
    std::cout << "Skipping backward by " << n << " track(s)" << std::endl;
}

void MusicManager::swapTracks(size_t n1, size_t n2) {
    if (n1 == 0 || n2 == 0 || n1 > playlist.size() || n2 > playlist.size()) {
        std::cout << "Invalid track numbers!" << std::endl;
        return;
    }
    std::swap(playlist[n1 - 1], playlist[n2 - 1]);
    std::cout << "Tracks " << n1 << " and " << n2 << " have been swapped" << std::endl;
}

void MusicManager::printPlaylist() const {
    std::cout << "=== Main Playlist ===" << std::endl;
    for (size_t i = 0; i < playlist.size(); ++i) {
        std::cout << (i + 1) << ". ";
        playlist[i].print();
    }
}

void MusicManager::addToPlayNextFront(const Track& track) {
    playNextQueue.push_front(track);
    std::cout << "Track added to the front of the queue: " << track.title << std::endl;
}

void MusicManager::addToPlayNextBack(const Track& track) {
    playNextQueue.push_back(track);
    std::cout << "Track added to the back of the queue: " << track.title << std::endl;
}

Track MusicManager::playNext() {
    if (playNextQueue.empty()) {
        std::cout << "Queue is empty!" << std::endl;
        return Track();
    }
    Track track = playNextQueue.front();
    playNextQueue.pop_front();
    std::cout << "Playing next: ";
    track.print();
    addToHistory(track);
    return track;
}

void MusicManager::printPlayNextQueue() const {
    std::cout << "=== Play Next Queue ===" << std::endl;
    for (const auto& track : playNextQueue) {
        track.print();
    }
}

void MusicManager::addToHistory(const Track& track) {
    history.push_front(track);
    tracksAddedSinceSave++;

    trimHistory();

    if (tracksAddedSinceSave >= saveInterval) {
        saveHistoryToFile();
        tracksAddedSinceSave = 0;
    }
}

void MusicManager::removeFromHistory(int id) {
    for (auto it = history.begin(); it != history.end(); ++it) {
        if (it->id == id) {
            history.erase(it);
            std::cout << "Track " << id << " removed from history" << std::endl;
            saveHistoryToFile();
            return;
        }
    }
    std::cout << "Track " << id << " not found in history" << std::endl;
}

void MusicManager::printHistory() const {
    std::cout << "=== Listening History ===" << std::endl;
    for (const auto& track : history) {
        track.print();
    }
}

void MusicManager::loadHistoryFromFile() {
    std::ifstream file(historyFileName);
    if (!file.is_open()) {
        std::cout << "History file not found" << std::endl;
        return;
    }

    history.clear();
    int id, duration;
    std::string title, singersStr;

    while (file >> id) {
        file.ignore();
        std::getline(file, title);
        std::getline(file, singersStr);
        file >> duration;
        file.ignore();

        std::vector<std::string> singers;
        size_t pos = 0;
        while ((pos = singersStr.find(',')) != std::string::npos) {
            singers.push_back(singersStr.substr(0, pos));
            singersStr.erase(0, pos + 1);
        }
        if (!singersStr.empty())
            singers.push_back(singersStr);

        history.push_back(Track(id, title, singers, duration));
    }
    file.close();
}

void MusicManager::trimHistory() {
    while (history.size() > historyLimit) {
        history.pop_back();
    }
}

void MusicManager::saveHistoryToFile() {
    std::ofstream file(historyFileName);
    if (!file.is_open()) {
        std::cout << "Error writing to history file!" << std::endl;
        return;
    }

    for (const auto& track : history) {
        file << track.id << std::endl;
        file << track.title << std::endl;

        std::string singersStr;
        for (size_t i = 0; i < track.singers.size(); ++i) {
            singersStr += track.singers[i];
            if (i + 1 < track.singers.size())
                singersStr += ",";
        }
        file << singersStr << std::endl;
        file << track.duration << std::endl;
    }
    file.close();
}
