#pragma once

#include "SingleTap/ISingleTapMediator.h"
#include "Drag/IDragMediator.h"
#include "Pinch/IPinchMediator.h"
#include "LongPress/ILongPressMediator.h"
#include "SingleTap/ISingleTapHandler.h"
#include "Drag/IDragHandler.h"
#include "Pinch/IPinchHandler.h"
#include "LongPress/ILongPressHandler.h"
#include "CoordinateConverter.h"
#include <juce_gui_basics/juce_gui_basics.h>

class GestureMediator : public ISingleTapMediator, public IDragMediator, public IPinchMediator, public ILongPressMediator
{
  public:
    GestureMediator();
    ~GestureMediator();

    static GestureMediator& getInstance();

    // ISingleTapMediator implementation
    bool onSingleTap(float rawX, float rawY,
                     juce::Point<float>& outLocalPt,
                     juce::Point<float>& outGlobalPt,
                     juce::Point<float>& outLocalPixels,
                     juce::Point<float>& outGlobalPixels,
                     ISingleTapHandler*& outTarget) override;

    // IDragMediator implementation
    bool onDragStart(float startRawX, float startRawY, float currentRawX,
                     float currentRawY, float stepDeltaRawX, float stepDeltaRawY,
                     juce::Point<float>& outStartLocalPt,
                     juce::Point<float>& outCurrentLocalPt,
                     juce::Point<float>& outStartGlobalPt,
                     juce::Point<float>& outCurrentGlobalPt,
                     juce::Point<float>& outStartLocalPixels,
                     juce::Point<float>& outCurrentLocalPixels,
                     juce::Point<float>& outStartGlobalPixels,
                     juce::Point<float>& outCurrentGlobalPixels,
                     IDragHandler*& outTarget) override;

    bool onDragMove(float startRawX, float startRawY, float currentRawX,
                    float currentRawY, float stepDeltaRawX, float stepDeltaRawY,
                    juce::Point<float>& outStartLocalPt,
                    juce::Point<float>& outCurrentLocalPt,
                    juce::Point<float>& outDeltaFromLastPt,
                    juce::Point<float>& outStartGlobalPt,
                    juce::Point<float>& outCurrentGlobalPt,
                    juce::Point<float>& outStartLocalPixels,
                    juce::Point<float>& outCurrentLocalPixels,
                    juce::Point<float>& outDeltaFromLastPixels,
                    juce::Point<float>& outStartGlobalPixels,
                    juce::Point<float>& outCurrentGlobalPixels) override;

    bool onDragEnd(float startRawX, float startRawY, float currentRawX,
                   float currentRawY, float stepDeltaRawX, float stepDeltaRawY,
                   juce::Point<float>& outStartLocalPt,
                   juce::Point<float>& outCurrentLocalPt,
                   juce::Point<float>& outDeltaFromLastPt,
                   juce::Point<float>& outStartGlobalPt,
                   juce::Point<float>& outCurrentGlobalPt,
                   juce::Point<float>& outStartLocalPixels,
                   juce::Point<float>& outCurrentLocalPixels,
                   juce::Point<float>& outDeltaFromLastPixels,
                   juce::Point<float>& outStartGlobalPixels,
                   juce::Point<float>& outCurrentGlobalPixels) override;

    // IDragMediator implementation
    IDragHandler* getActiveDragHandler() const override;

    // IPinchMediator implementation
    bool onPinchStart(float focusRawX, float focusRawY, float scaleFactorStep,
                      juce::Point<float>& outFocusLocalPt,
                      juce::Point<float>& outFocusGlobalPt,
                      juce::Point<float>& outFocusLocalPixels,
                      juce::Point<float>& outFocusGlobalPixels,
                      IPinchHandler*& outTarget) override;

    bool onPinchScale(float focusRawX, float focusRawY, float scaleFactorStep,
                      juce::Point<float>& outFocusLocalPt,
                      juce::Point<float>& outFocusGlobalPt,
                      juce::Point<float>& outFocusLocalPixels,
                      juce::Point<float>& outFocusGlobalPixels) override;

    bool onPinchEnd(float focusRawX, float focusRawY, float scaleFactorStep,
                    juce::Point<float>& outFocusLocalPt,
                    juce::Point<float>& outFocusGlobalPt,
                    juce::Point<float>& outFocusLocalPixels,
                    juce::Point<float>& outFocusGlobalPixels) override;

    // IPinchMediator implementation
    IPinchHandler* getActivePinchHandler() const override;

    // ILongPressMediator implementation
    bool onLongPressBegan(float rawX, float rawY,
                          LongPressCoordinates& outCoordinates,
                          ILongPressHandler*& outTarget) override;

    bool onLongPressMoved(float startRawX, float startRawY,
                          float currentRawX, float currentRawY,
                          LongPressCoordinates& outCoordinates) override;

    bool onLongPressEnded(float startRawX, float startRawY,
                          float currentRawX, float currentRawY,
                          LongPressCoordinates& outCoordinates) override;

    bool onLongPressCancelled(float startRawX, float startRawY,
                              float currentRawX, float currentRawY,
                              LongPressCoordinates& outCoordinates) override;

    ILongPressHandler* getActiveLongPressHandler() const override;

  private:
    IDragHandler* activeDragHandler;
    juce::Component* activeDragComponent;
    juce::Point<float> dragStartLocal;
    juce::Point<float> lastLocal;
    juce::Point<float> dragStartGlobal;

    IPinchHandler* activePinchHandler;
    juce::Component* activePinchComponent;

    ILongPressHandler* activeLongPressHandler;
    juce::Component* activeLongPressComponent;
    juce::Point<float> longPressStartLocal;
    juce::Point<float> longPressStartGlobal;

    // 指定座標の最前面コンポーネントがハンドラを持っている場合、そのハンドラを返す
    template <typename HandlerType>
    HandlerType* getHandlerFromTopmostComponent(float rawX, float rawY,
                                                juce::Point<float>& outLocal,
                                                juce::Point<float>& outGlobal);

    void resetDragState();
    void resetPinchState();
    void resetLongPressState();

    // Computes coordinates for the active long press. Returns false if there is no active handler
    // or the raw point cannot be converted.
    bool computeActiveLongPressCoordinates(float currentRawX, float currentRawY,
                                           LongPressCoordinates& outCoordinates) const;
};

template <typename HandlerType>
HandlerType* GestureMediator::getHandlerFromTopmostComponent(float rawX, float rawY,
                                                             juce::Point<float>& outLocal,
                                                             juce::Point<float>& outGlobal)
{
#if JUCE_ANDROID
    // 複数ウィンドウ（addToDesktop()されたダイアログ等）が存在する場合、
    // Desktopのz-order配列の末尾＝最前面のトップレベルComponentを対象にする。
    // 単一ウィンドウ時はgetComponent(0)がgetPeer(0)と同一ピアを指すため、
    // 既存のメイン画面での挙動は変化しない。
    auto& desktop = juce::Desktop::getInstance();
    const int numDesktopComponents = desktop.getNumComponents();
    if (numDesktopComponents <= 0)
    {
        return nullptr;
    }

    auto* topComponent = desktop.getComponent(numDesktopComponents - 1);
    auto* peer = topComponent != nullptr ? juce::ComponentPeer::getPeerFor(topComponent) : nullptr;
    if (peer == nullptr)
    {
        return nullptr;
    }

    auto& peerComp = peer->getComponent();

    if (!CoordinateConverter::rawToLogicalGlobal(rawX, rawY, outGlobal))
    {
        return nullptr;
    }

    juce::Point<float> topLocal = peer->globalToLocal(outGlobal);

    juce::Component* target = peerComp.getComponentAt(topLocal);
    if (target == nullptr)
    {
        return nullptr;
    }

    if (!target->isEnabled())
    {
        return nullptr;
    }

    if (auto* handler = dynamic_cast<HandlerType*>(target))
    {
        outLocal = target->getLocalPoint(&peerComp, topLocal);
        return handler;
    }

    return nullptr;
#else
    return nullptr;
#endif
}
