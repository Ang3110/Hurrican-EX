#pragma once

#include <algorithm>
#include <cstdint>

enum class LoadFrame { Item, Finished };

class LoadProgress {
  public:
    void start(int items) {
        total = items;
        loaded = 0;
        complete = false;
        lastDraw = 0;
    }

    bool advance(LoadFrame frame, std::uint64_t now) {
        if (frame == LoadFrame::Finished) {
            if (complete)
                return false;
            complete = true;
        } else {
            if (complete)
                return false;
            ++loaded;
            if (loaded != 1 && now - lastDraw < 33)
                return false;
        }
        lastDraw = now;
        return true;
    }

    int itemsLoaded() const { return loaded; }
    int width() const {
        if (complete) return 318;
        return total > 0 ? static_cast<int>(318.0f * std::min(total, loaded) / total) : 0;
    }

  private:
    int total = 0;
    int loaded = 0;
    std::uint64_t lastDraw = 0;
    bool complete = false;
};
