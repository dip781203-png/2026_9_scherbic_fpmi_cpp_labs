#ifndef TRACK_H
#define TRACK_H

#include <string>
#include <vector>
#include <iostream>

class Track {
public:
    int id;
    std::string title;
    std::vector<std::string> singers;
    int duration; 

    Track();
    Track(int id, const std::string& title,
          const std::vector<std::string>& singers, int duration);

    bool operator==(const Track& other) const;
    bool operator!=(const Track& other) const;

    void print() const;
};

#endif
