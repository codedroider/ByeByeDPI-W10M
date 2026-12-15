#pragma once

#include "MainPage.g.h"

namespace ByeByeDPI_Mobile
{
    public ref class MainPage sealed
    {
    public:
        MainPage();
        void SetBackgroundStatus(Platform::String^ status);

    private:
        void Start_Click(Platform::Object^ sender, Windows::UI::Xaml::RoutedEventArgs^ args);
        void Stop_Click(Platform::Object^ sender, Windows::UI::Xaml::RoutedEventArgs^ args);
        bool _started;
    };
}
