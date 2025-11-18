#pragma once

#include <cstdint>
#include <string_view>
#include <filesystem>

namespace fs = std::filesystem;

class WindowClass {
public:
	WindowClass() : m_CurrentPath(fs::current_path()), m_SelectedEntry(fs::path()) {};
	void Draw(std::string_view label);

private:
	fs::path m_CurrentPath;
	fs::path m_SelectedEntry;

private:
	void DrawMenu();
	void DrawContent();
	void DrawActions();
	void DrawFilter();

	void OpenFileWithDefaultEditor();

	void WinRenameFilePopup();
	void WinDeleteFilePopup();
};

void render(WindowClass& window_obj);