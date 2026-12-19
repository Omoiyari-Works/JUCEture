#include "LongPressDetector.h"
#include "LongPressEvent.h"
#include "../GestureMediator.h"

LongPressDetector::LongPressDetector()
    : mediator(GestureMediator::getInstance())
{
}

LongPressDetector::LongPressDetector(ILongPressMediator& mediator)
    : mediator(mediator)
{
}

LongPressDetector::~LongPressDetector()
{
}

bool LongPressDetector::onLongPressBeganRaw(float rawX, float rawY)
{
#if JUCE_ANDROID
    LongPressCoordinates coords;
    ILongPressHandler* target = nullptr;

    if (mediator.onLongPressBegan(rawX, rawY, coords, target) && target != nullptr)
    {
        LongPressEvent event(coords.startLocalPt, coords.currentLocalPt,
                             coords.startGlobalPt, coords.currentGlobalPt,
                             rawX, rawY, rawX, rawY);
        target->onLongPressBegan(event);
        return true;
    }
    return false;
#else
    juce::ignoreUnused(rawX, rawY);
    return false;
#endif
}

void LongPressDetector::onLongPressMovedRaw(float startRawX, float startRawY,
                                            float currentRawX, float currentRawY)
{
    notifyActive(Phase::Moved, startRawX, startRawY, currentRawX, currentRawY);
}

void LongPressDetector::onLongPressEndedRaw(float startRawX, float startRawY,
                                            float currentRawX, float currentRawY)
{
    notifyActive(Phase::Ended, startRawX, startRawY, currentRawX, currentRawY);
}

void LongPressDetector::onLongPressCancelledRaw(float startRawX, float startRawY,
                                                float currentRawX, float currentRawY)
{
    notifyActive(Phase::Cancelled, startRawX, startRawY, currentRawX, currentRawY);
}

void LongPressDetector::notifyActive(Phase phase, float startRawX, float startRawY,
                                     float currentRawX, float currentRawY)
{
#if JUCE_ANDROID
    // The mediator clears the active handler on ended/cancelled, so fetch it first.
    ILongPressHandler* target = mediator.getActiveLongPressHandler();

    LongPressCoordinates coords;
    bool shouldNotify = false;
    switch (phase)
    {
        case Phase::Moved:
            shouldNotify = mediator.onLongPressMoved(startRawX, startRawY, currentRawX,
                                                     currentRawY, coords);
            break;
        case Phase::Ended:
            shouldNotify = mediator.onLongPressEnded(startRawX, startRawY, currentRawX,
                                                     currentRawY, coords);
            break;
        case Phase::Cancelled:
            shouldNotify = mediator.onLongPressCancelled(startRawX, startRawY, currentRawX,
                                                         currentRawY, coords);
            break;
    }

    if (!shouldNotify || target == nullptr)
    {
        return;
    }

    LongPressEvent event(coords.startLocalPt, coords.currentLocalPt, coords.startGlobalPt,
                         coords.currentGlobalPt, startRawX, startRawY, currentRawX, currentRawY);
    switch (phase)
    {
        case Phase::Moved:
            target->onLongPressMoved(event);
            break;
        case Phase::Ended:
            target->onLongPressEnded(event);
            break;
        case Phase::Cancelled:
            target->onLongPressCancelled(event);
            break;
    }
#else
    juce::ignoreUnused(phase, startRawX, startRawY, currentRawX, currentRawY);
#endif
}
