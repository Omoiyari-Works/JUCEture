/*
  ==============================================================================

    This file contains the basic startup code for a JUCE application.

  ==============================================================================
*/

#include <juceture/juceture.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "MainComponent.h"

#if JUCE_ANDROID
#include <jni.h>
#include <juce_core/native/juce_JNIHelpers_android.h>
#endif

//==============================================================================
namespace
{
// Used only when the label cannot be read from the Android resources.
constexpr const char* kFallbackApplicationName = "JUCEture Sample App";

#if JUCE_ANDROID
// Reads the application label (strings.xml: app_name) through
// context.getPackageManager().getApplicationLabel(context.getApplicationInfo()).
juce::String readApplicationLabelFromResources()
{
    auto* env = juce::getEnv();
    if (env == nullptr)
        return {};

    juce::LocalRef<jobject> context(juce::getAppContext());
    if (context.get() == nullptr)
        return {};

    juce::LocalRef<jclass> contextClass(env->GetObjectClass(context.get()));
    const jmethodID getPackageManager = env->GetMethodID(
        contextClass.get(), "getPackageManager", "()Landroid/content/pm/PackageManager;");
    const jmethodID getApplicationInfo = env->GetMethodID(
        contextClass.get(), "getApplicationInfo", "()Landroid/content/pm/ApplicationInfo;");
    if (getPackageManager == nullptr || getApplicationInfo == nullptr)
        return {};

    juce::LocalRef<jobject> packageManager(env->CallObjectMethod(context.get(), getPackageManager));
    juce::LocalRef<jobject> applicationInfo(env->CallObjectMethod(context.get(), getApplicationInfo));
    if (packageManager.get() == nullptr || applicationInfo.get() == nullptr)
        return {};

    juce::LocalRef<jclass> packageManagerClass(env->GetObjectClass(packageManager.get()));
    const jmethodID getApplicationLabel = env->GetMethodID(
        packageManagerClass.get(), "getApplicationLabel",
        "(Landroid/content/pm/ApplicationInfo;)Ljava/lang/CharSequence;");
    if (getApplicationLabel == nullptr)
        return {};

    juce::LocalRef<jobject> label(
        env->CallObjectMethod(packageManager.get(), getApplicationLabel, applicationInfo.get()));
    if (label.get() == nullptr)
        return {};

    juce::LocalRef<jclass> labelClass(env->GetObjectClass(label.get()));
    const jmethodID toStringMethod = env->GetMethodID(labelClass.get(), "toString", "()Ljava/lang/String;");
    if (toStringMethod == nullptr)
        return {};

    juce::LocalRef<jstring> labelString(
        static_cast<jstring>(env->CallObjectMethod(label.get(), toStringMethod)));
    if (labelString.get() == nullptr)
        return {};

    return juce::juceString(env, labelString.get());
}
#endif

juce::String resolveApplicationName()
{
#if JUCE_ANDROID
    const auto label = readApplicationLabelFromResources();
    if (label.isNotEmpty())
        return label;
#endif
    return kFallbackApplicationName;
}
} // namespace

//==============================================================================
// For Android: Global reference to MainComponent
#if JUCE_ANDROID
static MainComponent* g_mainComponent = nullptr;
#endif

//==============================================================================
class AndroidGUISampleProjectApplication : public juce::JUCEApplication
{
  public:
    //==============================================================================
    AndroidGUISampleProjectApplication()
    {
    }

    const juce::String getApplicationName() override
    {
        return resolveApplicationName();
    }
    const juce::String getApplicationVersion() override
    {
        return "1.0.4";
    }
    bool moreThanOneInstanceAllowed() override
    {
        return true;
    }

    //==============================================================================
    void initialise(const juce::String& commandLine) override
    {
        // This method is where you should put your application's initialisation code..

        mainWindow.reset(new MainWindow(getApplicationName()));

#if JUCE_ANDROID
        // In the case of Android, inset information is sent from the Java side via JNI.
        // EdgeToEdgeActivity.setupEdgeToEdge() is automatically called
#endif
    }

    void shutdown() override
    {
        // Add your application's shutdown code here..

        mainWindow = nullptr; // (deletes our window)
    }

    //==============================================================================
    void systemRequestedQuit() override
    {
        // This is called when the app is being asked to quit: you can ignore this
        // request and let the app carry on running, or call quit() to allow the app to close.
        quit();
    }

    void anotherInstanceStarted(const juce::String& commandLine) override
    {
        // When another instance of the app is launched while this one is running,
        // this method is invoked, and the commandLine parameter tells you what
        // the other instance's command-line arguments were.
    }

    //==============================================================================
    /*
        This class implements the desktop window that contains an instance of
        our MainComponent class.
    */
    class MainWindow : public juce::DocumentWindow
    {
      public:
        MainWindow(juce::String name)
            : DocumentWindow(name,
                             juce::Desktop::getInstance().getDefaultLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId),
                             DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar(true);

            auto* mainComp = new MainComponent();
            setContentOwned(mainComp, true);

#if JUCE_ANDROID
            // For Android, keep a global reference (to access from jni functions)
            g_mainComponent = mainComp;
#endif

#if JUCE_IOS || JUCE_ANDROID
            setFullScreen(true);
#else
            setResizable(true, true);
            centreWithSize(getWidth(), getHeight());
#endif

            setVisible(true);
        }

        ~MainWindow()
        {
#if JUCE_ANDROID
            // clear global references
            if (g_mainComponent == getContentComponent())
                g_mainComponent = nullptr;
#endif
        }

        void closeButtonPressed() override
        {
            // This is called when the user tries to close this window. Here, we'll just
            // ask the app to quit when this happens, but you can change this to do
            // whatever you need.
            JUCEApplication::getInstance()->systemRequestedQuit();
        }

        /* Note: Be careful if you override any DocumentWindow methods -the base
           class uses a lot of them, so by overriding you might break its functionality.
           It's best to do all your work in your content component instead, but if
           you really have to override any DocumentWindow methods, make sure your
           subclass also calls the superclass's method.
        */

      private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainWindow)
    };

  private:
    std::unique_ptr<MainWindow> mainWindow;
};

//==============================================================================
// This macro generates the main() routine that launches the app.
START_JUCE_APPLICATION(AndroidGUISampleProjectApplication)

//==============================================================================
// JNI function for Android: Receive system bar inset information from Java side
#if JUCE_ANDROID

extern "C"
{
    JNIEXPORT void JNICALL
    Java_com_yourcompany_androidguisampleproject_EdgeToEdgeActivity_nativeSetSystemBarInsets(
        JNIEnv* env, jclass clazz, jint top, jint bottom, jint left, jint right)
    {
        // Use message manager as it needs to run on main thread
        juce::MessageManager::callAsync([top, bottom, left, right]()
                                        {
            if (g_mainComponent != nullptr)
            {
                g_mainComponent->setSystemBarInsets(top, bottom, left, right);
            } });
    }
}

#endif // Juce android
