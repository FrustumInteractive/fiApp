#ifndef FI_APP_DIALOG_H
#define FI_APP_DIALOG_H
#include <string>
#include <functional>
namespace FI
{
	struct FileDialogResult
	{
		std::string path;
		std::string error; // Both fields empty means cancelled.
	};
	// Call on the application's UI thread. No shell command interpolation.
	FileDialogResult openFileDialog(const std::string &title);
	FileDialogResult saveFileDialog(const std::string &title, const std::string &suggestedPath);
	void showMessage(const std::string &title, const std::string &message);
	// Optional native close/termination veto (currently Cocoa). Empty restores default behavior.
	void setCloseRequestHandler(std::function<bool()> handler);
} // namespace FI
#endif
