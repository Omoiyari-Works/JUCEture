#pragma once

#include "ILongPressHandler.h"
#include <juce_gui_basics/juce_gui_basics.h>

// Coordinates of a long press in the active handler's local space and in global space (Pt).
struct LongPressCoordinates
{
    juce::Point<float> startLocalPt;
    juce::Point<float> currentLocalPt;
    juce::Point<float> startGlobalPt;
    juce::Point<float> currentGlobalPt;
};

class ILongPressMediator
{
  public:
    virtual ~ILongPressMediator() = default;

    // Judgment and arbitration of long press begin.
    // Return value: true to notify (a handler was found under the press point)
    virtual bool onLongPressBegan(float rawX, float rawY,
                                  LongPressCoordinates& outCoordinates,
                                  ILongPressHandler*& outTarget) = 0;

    // Judgment of long press movement (uses the handler found at begin)
    // Return value: true to notify
    virtual bool onLongPressMoved(float startRawX, float startRawY,
                                  float currentRawX, float currentRawY,
                                  LongPressCoordinates& outCoordinates) = 0;

    // Judgment of long press end. Clears the active handler after computing coordinates.
    // Return value: true to notify
    virtual bool onLongPressEnded(float startRawX, float startRawY,
                                  float currentRawX, float currentRawY,
                                  LongPressCoordinates& outCoordinates) = 0;

    // Interruption of the long press. Clears the active handler after computing coordinates.
    // Return value: true to notify
    virtual bool onLongPressCancelled(float startRawX, float startRawY,
                                      float currentRawX, float currentRawY,
                                      LongPressCoordinates& outCoordinates) = 0;

    // Get active long press handler (used with moved/ended/cancelled)
    virtual ILongPressHandler* getActiveLongPressHandler() const = 0;
};
