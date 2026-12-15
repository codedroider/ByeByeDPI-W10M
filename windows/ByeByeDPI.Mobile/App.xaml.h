#pragma once

#include "App.g.h"
#include <windows.applicationmodel.extendedexecution.h>
#include <windows.media.core.h>
#include <windows.media.playback.h>
#include <windows.ui.core.h>

namespace ByeByeDPI_Mobile
{
    ref class App sealed
    {
    public:
        App();
        virtual void OnLaunched(Windows::ApplicationModel::Activation::LaunchActivatedEventArgs^ args) override;

    private:
        void RequestExtendedExecution();
        void StartSilentBackgroundAudio();
        void OnExecutionRevoked(
            Windows::ApplicationModel::ExtendedExecution::ExtendedExecutionSession^ sender,
            Windows::ApplicationModel::ExtendedExecution::ExtendedExecutionRevokedEventArgs^ args);
        void OnMediaFailed(
            Windows::Media::Playback::MediaPlayer^ sender,
            Windows::Media::Playback::MediaPlayerFailedEventArgs^ args);

        Windows::ApplicationModel::ExtendedExecution::ExtendedExecutionSession^ _executionSession;
        Windows::Media::Playback::MediaPlayer^ _backgroundPlayer;
        Windows::UI::Core::CoreDispatcher^ _dispatcher;
    };
}
