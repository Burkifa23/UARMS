// Program entry point.
#include "newFrmLogin.h"
#include "frmMain.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args) {
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);

	while (true) {
		UARMS::newfrmLogin login;
		login.ShowDialog();

		// Cancel pressed
		if (login.LoggedInPerson == nullptr) break;

		UARMS::frmMain mainWindow(login.LoggedInPerson);
		mainWindow.ShowDialog();

		// closed / Exit
		if (!mainWindow.LogOutRequested) break;
	}
	return 0;
}
