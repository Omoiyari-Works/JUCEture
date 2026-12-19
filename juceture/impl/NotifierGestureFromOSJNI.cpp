#include "SingleTap/SingleTapDetector.h"
#include "Drag/DragDetector.h"
#include "Pinch/PinchDetector.h"
#include "LongPress/LongPressDetector.h"
#include "GestureMediator.h"
#include "GesturePeerWatcher.h"
#include <juce_gui_basics/juce_gui_basics.h>
#if JUCE_ANDROID
#include <jni.h>
#include <juce_core/native/juce_JNIHelpers_android.h>
#include <mutex>
#include <memory>

// Detectorインスタンス（デフォルトでGestureMediator::getInstance()を使用）
static std::unique_ptr<SingleTapDetector> gSingleTapDetector;
static std::unique_ptr<DragDetector> gDragDetector;
static std::unique_ptr<PinchDetector> gPinchDetector;
static std::unique_ptr<LongPressDetector> gLongPressDetector;

// Detector初期化状態管理
static bool gDetectorsInitialized = false;
static std::mutex gDetectorInitMutex;

// 初期化処理：現在のピア（メインウィンドウ）にgesture listenerをアタッチし、
// 以降addToDesktop()される別ウィンドウにも追従してアタッチし続けるよう
// GesturePeerWatcherの定期監視を開始する
bool attachGestureListenerOnce()
{
    auto& watcher = GesturePeerWatcher::getInstance();
    const bool attached = watcher.reconcile();
    watcher.startWatching();
    return attached;
}

void initializeDetectors()
{
    std::lock_guard<std::mutex> lock(gDetectorInitMutex);
    if (gDetectorsInitialized)
        return;

    // デフォルト引数（nullptr）により、GestureMediator::getInstance()が使用される
    gSingleTapDetector = std::make_unique<SingleTapDetector>();
    gDragDetector = std::make_unique<DragDetector>();
    gPinchDetector = std::make_unique<PinchDetector>();
    gLongPressDetector = std::make_unique<LongPressDetector>();
    gDetectorsInitialized = true;
}

extern "C"
{
    JNIEXPORT jboolean JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onSingleTap(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat rawX, jfloat rawY,
        jfloat density)
    {
        juce::ignoreUnused(density);
        if (gSingleTapDetector != nullptr)
        {
            bool result = gSingleTapDetector->onRawInput(rawX, rawY);
            return result ? JNI_TRUE : JNI_FALSE;
        }
        return JNI_FALSE;
    }

    // Returns JNI_TRUE only if an IDragHandler was found for this drag.
    JNIEXPORT jboolean JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onDragStart(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat startRawX, jfloat startRawY,
        jfloat currentRawX, jfloat currentRawY, jfloat deltaX, jfloat deltaY,
        jfloat density, jlong /*ownerPtrLong*/)
    {
        juce::ignoreUnused(density);

        if (gDragDetector != nullptr)
        {
            const bool handled = gDragDetector->onDragStartRaw(
                startRawX, startRawY, currentRawX, currentRawY, deltaX, deltaY);
            return handled ? JNI_TRUE : JNI_FALSE;
        }
        return JNI_FALSE;
    }

    JNIEXPORT void JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onDragMove(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat startRawX, jfloat startRawY,
        jfloat currentRawX, jfloat currentRawY, jfloat deltaX, jfloat deltaY,
        jfloat density, jlong /*ownerPtrLong*/)
    {
        juce::ignoreUnused(density);

        if (gDragDetector != nullptr)
        {
            gDragDetector->onDragMoveRaw(startRawX, startRawY, currentRawX,
                                         currentRawY, deltaX, deltaY);
        }
    }

    JNIEXPORT void JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onDragEnd(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat startRawX, jfloat startRawY,
        jfloat currentRawX, jfloat currentRawY, jfloat deltaX, jfloat deltaY,
        jfloat density, jlong /*ownerPtrLong*/)
    {
        juce::ignoreUnused(density);

        if (gDragDetector != nullptr)
        {
            gDragDetector->onDragEndRaw(startRawX, startRawY, currentRawX,
                                        currentRawY, deltaX, deltaY);
        }
    }

    // Returns JNI_TRUE only if an IPinchHandler was found for this pinch.
    JNIEXPORT jboolean JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onPinchStart(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat focusXInView,
        jfloat focusYInView, jfloat scaleFactorStep,
        jfloat scaleFactorStepX, jfloat scaleFactorStepY,
        jfloat density,
        jlong /*ownerPtrLong*/)
    {
        juce::ignoreUnused(density);

        if (gPinchDetector != nullptr)
        {
            const bool handled = gPinchDetector->onPinchStartRaw(
                focusXInView, focusYInView, scaleFactorStep, scaleFactorStepX, scaleFactorStepY);
            return handled ? JNI_TRUE : JNI_FALSE;
        }
        return JNI_FALSE;
    }

    JNIEXPORT void JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onPinchScale(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat focusXInView,
        jfloat focusYInView, jfloat scaleFactorStep,
        jfloat scaleFactorStepX, jfloat scaleFactorStepY,
        jfloat density,
        jlong /*ownerPtrLong*/)
    {
        juce::ignoreUnused(density);

        if (gPinchDetector != nullptr)
        {
            gPinchDetector->onPinchScaleRaw(focusXInView, focusYInView, scaleFactorStep, scaleFactorStepX, scaleFactorStepY);
        }
    }

    JNIEXPORT void JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onPinchEnd(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat focusXInView,
        jfloat focusYInView, jfloat scaleFactorStep,
        jfloat scaleFactorStepX, jfloat scaleFactorStepY,
        jfloat density,
        jlong /*ownerPtrLong*/)
    {
        juce::ignoreUnused(density);

        if (gPinchDetector != nullptr)
        {
            gPinchDetector->onPinchEndRaw(focusXInView, focusYInView, scaleFactorStep, scaleFactorStepX, scaleFactorStepY);
        }
    }

    // Returns JNI_TRUE only if an ILongPressHandler was found for this long press.
    JNIEXPORT jboolean JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onLongPressBegan(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat rawX, jfloat rawY,
        jfloat density)
    {
        juce::ignoreUnused(density);
        if (gLongPressDetector != nullptr)
        {
            return gLongPressDetector->onLongPressBeganRaw(rawX, rawY) ? JNI_TRUE : JNI_FALSE;
        }
        return JNI_FALSE;
    }

    JNIEXPORT void JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onLongPressMoved(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat startRawX, jfloat startRawY,
        jfloat currentRawX, jfloat currentRawY, jfloat density)
    {
        juce::ignoreUnused(density);
        if (gLongPressDetector != nullptr)
        {
            gLongPressDetector->onLongPressMovedRaw(startRawX, startRawY, currentRawX, currentRawY);
        }
    }

    JNIEXPORT void JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onLongPressEnded(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat startRawX, jfloat startRawY,
        jfloat currentRawX, jfloat currentRawY, jfloat density)
    {
        juce::ignoreUnused(density);
        if (gLongPressDetector != nullptr)
        {
            gLongPressDetector->onLongPressEndedRaw(startRawX, startRawY, currentRawX, currentRawY);
        }
    }

    JNIEXPORT void JNICALL
    Java_com_juceture_android_NotifierGestureFromAndroid_onLongPressCancelled(
        JNIEnv* /*env*/, jclass /*clazz*/, jfloat startRawX, jfloat startRawY,
        jfloat currentRawX, jfloat currentRawY, jfloat density)
    {
        juce::ignoreUnused(density);
        if (gLongPressDetector != nullptr)
        {
            gLongPressDetector->onLongPressCancelledRaw(startRawX, startRawY, currentRawX, currentRawY);
        }
    }
}
#endif
