#include <windows.h>
#include "GameForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args)
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    Application::Run(gcnew MystHeaven::GameForm());

    return 0;
}