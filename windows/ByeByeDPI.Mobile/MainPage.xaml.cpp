#include "MainPage.xaml.h"

#include <string>
#include <thread>
#include <vector>

extern "C" int byedpi_main(int argc, char **argv);
extern "C" void byedpi_request_stop(void);
extern "C" void byedpi_reset_stop(void);

using namespace ByeByeDPI_Mobile;
using namespace Platform;
using namespace Windows::UI::Core;

MainPage::MainPage() : _started(false)
{
    InitializeComponent();
}

void MainPage::SetBackgroundStatus(String^ status)
{
    BackgroundStatusText->Text = status;
}

void MainPage::Start_Click(Object^, Windows::UI::Xaml::RoutedEventArgs^)
{
    if (_started) {
        return;
    }

    std::wstring wideOptions(OptionsBox->Text->Data(), OptionsBox->Text->Length());
    std::string options(wideOptions.begin(), wideOptions.end());
    std::vector<std::string> arguments = {
        "byedpi", "-i", "0.0.0.0", "-p", "1080"
    };
    size_t position = 0;
    while (position < options.size()) {
        position = options.find_first_not_of(" \t\r\n", position);
        if (position == std::string::npos) {
            break;
        }
        size_t end = options.find_first_of(" \t\r\n", position);
        arguments.emplace_back(options.substr(position, end - position));
        if (end == std::string::npos) {
            break;
        }
        position = end;
    }

    _started = true;
    byedpi_reset_stop();
    StartButton->IsEnabled = false;
    StopButton->IsEnabled = true;
    StatusText->Text = L"Запуск SOCKS5 на 0.0.0.0:1080...";

    MainPage^ page = this;
    std::thread([page, arguments = std::move(arguments)]() mutable {
        std::vector<char*> argv;
        argv.reserve(arguments.size() + 1);
        for (auto& argument : arguments) {
            argv.push_back(argument.data());
        }
        argv.push_back(nullptr);
        int result = byedpi_main(static_cast<int>(arguments.size()), argv.data());
        page->Dispatcher->RunAsync(CoreDispatcherPriority::Normal, ref new DispatchedHandler([page, result]() {
            page->StopButton->IsEnabled = false;
            page->StatusText->Text = result == 0 ? L"Прокси остановлен." : L"ByeDPI завершил работу с ошибкой.";
        }));
    }).detach();
}

void MainPage::Stop_Click(Object^, Windows::UI::Xaml::RoutedEventArgs^)
{
    StopButton->IsEnabled = false;
    StatusText->Text = L"Остановка...";
    byedpi_request_stop();
}
