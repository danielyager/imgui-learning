#include <iostream>

#include <fmt/format.h>
#include <imgui.h>
#include <implot.h>

#include "render.h"

void WindowClass::Draw(std::string_view label) {
    constexpr static auto window_flags =
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar;
    constexpr static auto window_size = ImVec2(1280.0F, 720.0F);
    constexpr static auto window_pos = ImVec2(0.0F, 0.0F);

    ImGui::SetNextWindowSize(window_size);
    ImGui::SetNextWindowPos(window_pos);

    ImGui::Begin(label.data(), nullptr, window_flags);

    DrawMenu();
    DrawContent();
    DrawActions();
    DrawFilter();

    ImGui::End();
}

void WindowClass::DrawMenu() {
    if (ImGui::Button("Go Up")) {
        if (m_CurrentPath.has_parent_path()) {
            m_CurrentPath = m_CurrentPath.parent_path();
        }
    }
    ImGui::SameLine();
    ImGui::Text("Current Directory: %s", m_CurrentPath.string().c_str());
}

void WindowClass::DrawContent() {
    for (const auto& entry : fs::directory_iterator(m_CurrentPath)) {
        const bool isSelected = entry.path() == m_SelectedEntry;

        std::string selectableLabel = entry.path().filename().string();
        if (entry.is_directory()) {
            selectableLabel = "[D]: " + selectableLabel;
        } else {
            selectableLabel = "[F]: " + selectableLabel;
        }

        if (ImGui::Selectable(selectableLabel.c_str(), isSelected)) {
            fmt::print("File or Directory Selected.\n");
            if (entry.is_directory()) {
                m_CurrentPath /= entry.path().filename();
                m_SelectedEntry = fs::path();
            } else {
                m_SelectedEntry = entry.path();
            }
        }
    }
}

void WindowClass::DrawActions() {
    if (fs::is_regular_file(m_SelectedEntry)) {
        ImGui::Text("Selected File: %s", m_SelectedEntry.string().c_str());
    } else {
        ImGui::Text("Nothing Selected...");
    }


    if (fs::is_regular_file(m_SelectedEntry) && ImGui::Button("Open")) {
        OpenFileWithDefaultEditor();
    }
    ImGui::SameLine();
    if (ImGui::Button("Rename")) {
        ImGui::OpenPopup("Rename File");
    }
    ImGui::SameLine();
    if (ImGui::Button("Delete")) {
        ImGui::OpenPopup("Delete File");
    }

    WinRenameFilePopup();
    WinDeleteFilePopup();
}

void WindowClass::DrawFilter() {
    static char extensionFilter[16] = { "\0" };

    ImGui::Text("Filter by Extension");
    ImGui::SameLine();
    ImGui::InputText("###filter", extensionFilter, sizeof(extensionFilter));

    if (std::strlen(extensionFilter) == 0) {
        return;
    }

    int filteredFileCount = 0;
    for (const auto& entry : fs::directory_iterator(m_CurrentPath)) {
        if (entry.is_regular_file()) {
            if (entry.path().extension().string() == extensionFilter) {
                filteredFileCount++;
            }
        }
    }

    ImGui::Text("Number of filtered files: %u", filteredFileCount);
}

void WindowClass::OpenFileWithDefaultEditor() {

}

void WindowClass::WinRenameFilePopup() {
    if (ImGui::BeginPopupModal("Rename File")) {
        static char newFileName[50] = { '\0' };

        ImGui::Text("New File Name: ");
        ImGui::InputText("###new_file_name", newFileName, sizeof(newFileName));

        ImGui::EndPopup();
    }
}

void WindowClass::WinDeleteFilePopup() {
    if (ImGui::BeginPopupModal("Delete File")) {
        ImGui::Text("Are You Sure You Want to Delete File? %s", m_SelectedEntry.filename().string().c_str());
        ImGui::EndPopup();
    }
}

void render(WindowClass& window_obj) {
    window_obj.Draw("File Explorer");
}