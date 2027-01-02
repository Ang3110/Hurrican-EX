#include "LoadProgress.hpp"
#include "bosses/MetalHeadJaw.hpp"
#include <iostream>

#define CHECK(expr) do { if (!(expr)) { \
    std::cerr << "Check failed at line " << __LINE__ << ": " #expr << "\n"; \
    return 1; \
} } while (false)

int main() {
    LoadProgress progress;
    progress.start(200);
    int frames = 0;
    for (int i = 0; i < 100; ++i)
        frames += progress.advance(LoadFrame::Item, 10);
    CHECK(frames == 1 && progress.itemsLoaded() == 100 && progress.width() == 159);
    CHECK(!progress.advance(LoadFrame::Item, 42));
    CHECK(progress.advance(LoadFrame::Item, 43));
    CHECK(progress.advance(LoadFrame::Finished, 43) && progress.width() == 318);
    CHECK(!progress.advance(LoadFrame::Finished, 44));
    progress.start(0);
    CHECK(progress.advance(LoadFrame::Item, 44) && progress.width() == 0);
    CHECK(progress.advance(LoadFrame::Finished, 45) && progress.width() == 318);

    MetalHeadJaw jaw;
    using Phase = MetalHeadJaw::Phase;
    for (int volley = 0; volley < 3; ++volley) {
        CHECK(jaw.phase() == Phase::Opening && jaw.amount() == 0.0f);
        CHECK(!jaw.open(0.2f) && jaw.amount() > 0.0f);
        CHECK(jaw.open(2.0f) && jaw.phase() == Phase::Firing);
        CHECK(jaw.amount() > 0.9999f && jaw.amount() <= 1.0f);
        jaw.finishVolley();
        CHECK(!jaw.close(0.2f) && jaw.phase() == Phase::Closing);
        CHECK(jaw.close(2.0f));
    }
    // Recovery after an interrupted volley must open the jaw again.
    CHECK(jaw.open(2.0f));
    jaw.reset();
    CHECK(jaw.phase() == Phase::Opening && jaw.amount() == 0.0f);
    return 0;
}
