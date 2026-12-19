#include "LongPressEvent.h"

LongPressEvent::LongPressEvent(const juce::Point<float>& startLocalPt,
                               const juce::Point<float>& currentLocalPt,
                               const juce::Point<float>& startGlobalPt,
                               const juce::Point<float>& currentGlobalPt,
                               float rawStartGlobalX, float rawStartGlobalY,
                               float rawCurrentGlobalX, float rawCurrentGlobalY)
    : GestureEvent(), startLocalPt(startLocalPt), currentLocalPt(currentLocalPt),
      startGlobalPt(startGlobalPt), currentGlobalPt(currentGlobalPt),
      rawStartGlobalX(rawStartGlobalX), rawStartGlobalY(rawStartGlobalY),
      rawCurrentGlobalX(rawCurrentGlobalX), rawCurrentGlobalY(rawCurrentGlobalY)
{
}

LongPressEvent::~LongPressEvent()
{
}

CoordinateAccessor LongPressEvent::getStartLocal() const
{
    return CoordinateAccessor(startLocalPt);
}

CoordinateAccessor LongPressEvent::getCurrentLocal() const
{
    return CoordinateAccessor(currentLocalPt);
}

CoordinateAccessor LongPressEvent::getStartGlobal() const
{
    return CoordinateAccessor(startGlobalPt, rawStartGlobalX, rawStartGlobalY);
}

CoordinateAccessor LongPressEvent::getCurrentGlobal() const
{
    return CoordinateAccessor(currentGlobalPt, rawCurrentGlobalX, rawCurrentGlobalY);
}
