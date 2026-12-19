#pragma once

#include "LongPressEvent.h"

// Receives the whole lifecycle of a long press: it begins when the finger has been held down
// long enough, moves while the finger stays down, and finishes when the finger is lifted or
// the gesture is interrupted. While a long press is active, normal drag notifications
// (IDragHandler) are suppressed for the same touch sequence.
class ILongPressHandler
{
  public:
    virtual ~ILongPressHandler() = default;

    // The finger has been held down long enough. The start point is the position of the press.
    virtual void onLongPressBegan(const LongPressEvent& event) = 0;

    // The finger moved while still pressed.
    virtual void onLongPressMoved(const LongPressEvent& event) = 0;

    // The finger was lifted. The current point is the position where it was lifted.
    virtual void onLongPressEnded(const LongPressEvent& event) = 0;

    // The long press was interrupted (for example by the start of a pinch or by a system cancel).
    virtual void onLongPressCancelled(const LongPressEvent& event) = 0;
};
