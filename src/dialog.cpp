#include "fi/app/dialog.h"
#include <cstdlib>
#include <iostream>
#if defined(OSX)
extern "C" char *CWOpenFileDialogC(const char *);
extern "C" char *CWSaveFileDialogC(const char *, const char *);
extern "C" void CWShowMessageC(const char *, const char *);
extern "C" void CWSetCloseRequestHandlerC(int (*)(void));
#elif defined(WIN32)
#include <Windows.h>
#include <commdlg.h>
#else
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif
namespace FI
{
	static std::function<bool()> closeRequestHandler;

	static int invokeCloseRequest()
	{
		return !closeRequestHandler || closeRequestHandler();
	}

	void setCloseRequestHandler(std::function<bool()> handler)
	{
		closeRequestHandler = std::move(handler);
#if defined(OSX)
		CWSetCloseRequestHandlerC(closeRequestHandler ? invokeCloseRequest : nullptr);
#endif
	}

	static FileDialogResult fileDialog(const std::string &title, bool save, const std::string &suggestedPath)
	{
#if defined(OSX)
		char *path = save ? CWSaveFileDialogC(title.c_str(), suggestedPath.c_str()) : CWOpenFileDialogC(title.c_str());
		FileDialogResult result;
		if (path)
		{
			result.path = path;
			std::free(path);
		}
		return result;
#elif defined(WIN32)
		wchar_t filename[32768]{};
		MultiByteToWideChar(CP_UTF8, 0, suggestedPath.c_str(), -1, filename, 32768);
		const int n = MultiByteToWideChar(CP_UTF8, 0, title.c_str(), -1, nullptr, 0);
		std::wstring caption(n, L'\0');
		MultiByteToWideChar(CP_UTF8, 0, title.c_str(), -1, caption.data(), n);
		OPENFILENAMEW dialog{};
		dialog.lStructSize = sizeof(dialog);
		dialog.hwndOwner = GetActiveWindow();
		dialog.lpstrFile = filename;
		dialog.nMaxFile = 32768;
		dialog.lpstrTitle = caption.c_str();
		dialog.Flags = (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST) | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
		if (!(save ? GetSaveFileNameW(&dialog) : GetOpenFileNameW(&dialog)))
			return {"", CommDlgExtendedError() ? "Unable to open file dialog" : ""};
		const int size = WideCharToMultiByte(CP_UTF8, 0, filename, -1, nullptr, 0, nullptr, nullptr);
		std::string path(size, '\0');
		WideCharToMultiByte(CP_UTF8, 0, filename, -1, path.data(), size, nullptr, nullptr);
		path.resize(size - 1);
		return {path, ""};
#else
		int fd[2];
		if (pipe(fd) != 0)
			return {"", "Unable to create file-dialog pipe"};
		posix_spawn_file_actions_t actions;
		posix_spawn_file_actions_init(&actions);
		posix_spawn_file_actions_adddup2(&actions, fd[1], STDOUT_FILENO);
		posix_spawn_file_actions_addclose(&actions, fd[0]);
		posix_spawn_file_actions_addclose(&actions, fd[1]);
		char *args[] = {const_cast<char *>("zenity"), const_cast<char *>("--file-selection"),
			const_cast<char *>("--title"), const_cast<char *>(title.c_str()),
			const_cast<char *>("--filename"), const_cast<char *>(suggestedPath.c_str()),
			save ? const_cast<char *>("--save") : nullptr,
			save ? const_cast<char *>("--confirm-overwrite") : nullptr, nullptr};
		pid_t pid;
		const int err = posix_spawnp(&pid, "zenity", &actions, nullptr, args, environ);
		posix_spawn_file_actions_destroy(&actions);
		close(fd[1]);
		if (err)
		{
			close(fd[0]);
			return {"", "Install zenity for native file selection, or pass --media PATH"};
		}
		std::string path;
		char data[1024];
		ssize_t count;
		while ((count = read(fd[0], data, sizeof(data))) > 0)
			path.append(data, (size_t)count);
		close(fd[0]);
		int status;
		waitpid(pid, &status, 0);
		if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
			return {};
		if (!path.empty() && path.back() == '\n')
			path.pop_back();
		return {path, ""};
#endif
	}

	FileDialogResult openFileDialog(const std::string &title)
	{
		return fileDialog(title, false, "");
	}

	FileDialogResult saveFileDialog(const std::string &title, const std::string &suggestedPath)
	{
		return fileDialog(title, true, suggestedPath);
	}

	void showMessage(const std::string &title, const std::string &message)
	{
#if defined(OSX)
		CWShowMessageC(title.c_str(), message.c_str());
#elif defined(WIN32)
		auto wide = [](const std::string &text)
		{
			int n = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
			std::wstring out(n, L'\0');
			MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, out.data(), n);
			return out;
		};
		const auto t = wide(title), m = wide(message);
		MessageBoxW(GetActiveWindow(), m.c_str(), t.c_str(), MB_OK);
#else
		std::cerr << title << ": " << message << '\n';
#endif
	}
} // namespace FI
