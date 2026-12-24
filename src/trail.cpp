#include <project/trail.h>

void update_trail(std::vector<Vertex> &trail, Vertex vertex) {
    // Add the new coordinate to the queue
    trail.insert(trail.begin(), vertex);

    if (trail.size() >= trail_length) {
        trail.pop_back();
    }
}