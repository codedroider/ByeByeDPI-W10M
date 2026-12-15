#include "App.xaml.h"
#include "MainPage.xaml.h"
#include <ppltasks.h>

using namespace ByeByeDPI_Mobile;
using namespace Platform;
using namespace Windows::ApplicationModel::Activation;
using namespace Windows::ApplicationModel::ExtendedExecution;
using namespace Windows::Media::Core;
using namespace Windows::Media::Playback;
using namespace Windows::UI::Xaml;
using namespace concurrency;

App::App() : _executionSession(nullptr), _backgroundPlayer(nullptr), _dispatcher(nullptr)
{
    InitializeComponent();
}

void App::OnLaunched(LaunchActivatedEventArgs^)
{
    Window::Current->Content = ref new MainPage();
    Window::Current->Activate();
    _dispatcher = Window::Current->Dispatcher;
    RequestExtendedExecution();
    StartSilentBackgroundAudio();
}

void App::RequestExtendedExecution()
{
    _executionSession = ref new ExtendedExecutionSession();
    _executionSession->Reason = ExtendedExecutionReason::Unspecified;
    _executionSession->Description = L"Keep the ByeByeDPI SOCKS5 proxy active";
    _executionSession->Revoked += ref new TypedEventHandler<
        ExtendedExecutionSession^, ExtendedExecutionRevokedEventArgs^>(
            this, &App::OnExecutionRevoked);

    create_task(_executionSession->RequestExtensionAsync()).then([this](ExtendedExecutionResult result) {
        if (result != ExtendedExecutionResult::Allowed) {
            _executionSession = nullptr;
        }
        _dispatcher->RunAsync(CoreDispatcherPriority::Normal, ref new DispatchedHandler([this, result]() {
            auto page = safe_cast<MainPage^>(Window::Current->Content);
            page->SetBackgroundStatus(result == ExtendedExecutionResult::Allowed
                ? L"Фоновое выполнение разрешено."
                : L"Фоновое выполнение не разрешено; система может приостановить прокси.");
        }));
    });
}

void App::StartSilentBackgroundAudio()
{
    _backgroundPlayer = ref new MediaPlayer();
    _backgroundPlayer->AudioCategory = MediaPlayerAudioCategory::BackgroundCapableMedia;
    _backgroundPlayer->IsLoopingEnabled = true;
    _backgroundPlayer->Volume = 0.0;
    _backgroundPlayer->MediaFailed += ref new TypedEventHandler<
        MediaPlayer^, MediaPlayerFailedEventArgs^>(this, &App::OnMediaFailed);
    _backgroundPlayer->Source = MediaSource::CreateFromUri(
        ref new Uri(L"ms-appx:///Assets/silence.wav"));
    _backgroundPlayer->Play();
}

void App::OnExecutionRevoked(ExtendedExecutionSession^, ExtendedExecutionRevokedEventArgs^)
{
    _executionSession = nullptr;
    _dispatcher->RunAsync(CoreDispatcherPriority::Normal, ref new DispatchedHandler([this]() {
        auto page = safe_cast<MainPage^>(Window::Current->Content);
        page->SetBackgroundStatus(L"Фоновое выполнение отозвано системой; прокси может быть приостановлен.");
    }));
}

void App::OnMediaFailed(MediaPlayer^, MediaPlayerFailedEventArgs^)
{
    _dispatcher->RunAsync(CoreDispatcherPriority::Normal, ref new DispatchedHandler([this]() {
        auto page = safe_cast<MainPage^>(Window::Current->Content);
        page->SetBackgroundStatus(L"Не удалось запустить фоновое аудио; система может приостановить прокси.");
    }));
}
