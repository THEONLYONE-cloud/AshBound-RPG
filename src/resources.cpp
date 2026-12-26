#define WIN32_LEAN_AND_MEAN
#include <windows.h>
const unsigned char* resource(int id, int* size) {
    auto info = FindResourceA(nullptr, MAKEINTRESOURCEA(id), RT_RCDATA);
    if (!info) return nullptr;
    *size = static_cast<int>(SizeofResource(nullptr, info));
    return static_cast<const unsigned char*>(LockResource(LoadResource(nullptr, info)));
}

#include <filesystem>
#include <fstream>
#include <string>
#include <optional>
#include <charconv>
#include <shlobj.h>
#pragma comment(lib, "ole32.lib")

namespace fs = std::filesystem;

fs::path chapterFolder() {
    PWSTR local = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData,0,nullptr,&local))) return {};
    fs::path base(local);
    CoTaskMemFree(local);
    return base / L"Ashbound-RPG" / L"NEVERMORE";
}

std::string fontFile(const char* name) {
    char path[MAX_PATH]{};
    GetWindowsDirectoryA(path,MAX_PATH);
    return std::string(path) + "\\Fonts\\" + name;
}

bool writeSafely(const fs::path& file, const std::string& text) {
    if (file.parent_path().empty()) return false;
    std::error_code error;
    fs::create_directories(file.parent_path(),error);
    if (error) return false;
    auto tmp = file;
    tmp += L"." + std::to_wstring(GetCurrentProcessId()) + L".tmp";
    std::ofstream out(tmp,std::ios::binary | std::ios::trunc);
    out << text;
    out.close();
    std::ifstream check(tmp,std::ios::binary);
    std::string written;
    bool matches=std::getline(check,written,'\0') && check.eof() && written==text;
    check.close();
    if (out && matches && MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
    fs::remove(tmp,error);
    return false;
}
