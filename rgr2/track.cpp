#include "track.h"

Track::Track() : id(0), title(""), duration(0) {}

Track::Track(int id, const std::string& title,
             const std::vector<std::string>& singers, int duration)
    : id(id), title(title), singers(singers), duration(duration) {}

bool Track::operator==(const Track& other) const {
    return id == other.id;
}

bool Track::operator!=(const Track& other) const {
    return !(*this == other);
}

void Track::print() const {
    std::cout << "[" << id << "] " << title << " - ";
    for (size_t i = 0; i < singers.size(); ++i) {
        std::cout << singers[i];
        if (i + 1 < singers.size())
            std::cout << ", ";
    }
    std::cout << " (" << duration / 60 << ":"
              << (duration % 60 < 10 ? "0" : "")
              << duration % 60 << ")" << std::endl;
}
