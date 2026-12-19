#pragma once

#include "ILongPressHandler.h"
#include "ILongPressMediator.h"
#include <juce_gui_basics/juce_gui_basics.h>

class LongPressDetector
{
  public:
    LongPressDetector();
    explicit LongPressDetector(ILongPressMediator& mediator);
    ~LongPressDetector();

    // Returns true if an ILongPressHandler was found and notified of the long press begin.
    bool onLongPressBeganRaw(float rawX, float rawY);
    void onLongPressMovedRaw(float startRawX, float startRawY,
                             float currentRawX, float currentRawY);
    void onLongPressEndedRaw(float startRawX, float startRawY,
                             float currentRawX, float currentRawY);
    void onLongPressCancelledRaw(float startRawX, float startRawY,
                                 float currentRawX, float currentRawY);

  private:
    // Phase of a long press that is notified to the handler after it has begun
    enum class Phase
    {
        Moved,
        Ended,
        Cancelled
    };

    void notifyActive(Phase phase, float startRawX, float startRawY,
                      float currentRawX, float currentRawY);

    ILongPressMediator& mediator;
};
