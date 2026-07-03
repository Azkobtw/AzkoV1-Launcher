#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <windows.h>
#include <tlhelp32.h>
#include <filesystem>
#include <conio.h>

class AzkoV1 {
private:
    std::map<std::string, std::string> config;
    std::string configFile = "config.ini";

    std::string wstringToString(const std::wstring& wstr) {
        if (wstr.empty()) return std::string();
        int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
        std::string strTo(size_needed, 0);
        WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
        return strTo;
    }

    void clearScreen() {
        system("cls");
    }

    std::string getPassword() {
        std::string password;
        char ch;
        std::cout << "Password: ";
        while ((ch = _getch()) != '\r') {
            if (ch == '\b') {
                if (!password.empty()) {
                    password.pop_back();
                    std::cout << "\b \b";
                }
            } else {
                password += ch;
                std::cout << '*';
            }
        }
        std::cout << std::endl;
        return password;
    }

    void loadConfig() {
        std::ifstream file(configFile);
        if (!file.is_open()) {
            createDefaultConfig();
            return;
        }

        std::string line;
        while (std::getline(file, line)) {
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                config[key] = value;
            }
        }
        file.close();
    }

    void saveConfig() {
        std::ofstream file(configFile);
        for (const auto& pair : config) {
            file << pair.first << "=" << pair.second << std::endl;
        }
        file.close();
    }

    void createDefaultConfig() {
        config["FORTNITE_PATH"] = "";
        config["EMAIL"] = "";
        config["PASSWORD"] = "";
        config["BACKEND"] = "127.0.0.1:3551";
        config["USE_EXCHANGE"] = "false";
        config["EXCHANGE_CODE"] = "";
        saveConfig();
    }

    void killFortniteProcesses() {
        HANDLE hProcessSnap;
        PROCESSENTRY32 pe32;
        
        hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hProcessSnap == INVALID_HANDLE_VALUE) return;

        pe32.dwSize = sizeof(PROCESSENTRY32);

        if (Process32First(hProcessSnap, &pe32)) {
            do {
                std::wstring processName(pe32.szExeFile);
                if (wstringToString(processName) == "FortniteClient-Win64-Shipping.exe") {
                    HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pe32.th32ProcessID);
                    if (hProcess) {
                        TerminateProcess(hProcess, 1);
                        CloseHandle(hProcess);
                    }
                }
            } while (Process32Next(hProcessSnap, &pe32));
        }
        CloseHandle(hProcessSnap);
    }

    bool copyStarfallDll() {
        std::string starfallPath = "redirect.dll";
        if (!std::filesystem::exists(starfallPath)) {
            std::cout << "Warning: redirect.dll not found" << std::endl;
            return false;
        }

        std::string fortnitePath = config["FORTNITE_PATH"];
        std::string targetPath1 = fortnitePath + "\\Engine\\Binaries\\ThirdParty\\NVIDIA\\NVaftermath\\Win64\\GFSDK_Aftermath_Lib.x64.dll";
        std::string targetPath2 = fortnitePath + "\\Engine\\Binaries\\ThirdParty\\NVIDIA\\NVaftermath\\Win64\\GFSDK_Aftermath_Lib.dll";

        try {
            std::filesystem::copy_file(starfallPath, targetPath1, std::filesystem::copy_options::overwrite_existing);
            std::filesystem::copy_file(starfallPath, targetPath2, std::filesystem::copy_options::overwrite_existing);
            return true;
        } catch (const std::exception& e) {
            std::cout << "Error copying redirect.dll: " << e.what() << std::endl;
            return false;
        }
    }

public:
    AzkoV1() {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        loadConfig();
    }

    void showMainMenu() {
        while (true) {
            clearScreen();
            std::cout << "FORTNITE LAUNCHER" << std::endl;
            std::cout << "=================" << std::endl;
            std::cout << std::endl;
            std::cout << "1. Launch Fortnite" << std::endl;
            std::cout << "2. Settings" << std::endl;
            std::cout << "3. Exit" << std::endl;
            std::cout << std::endl;
            std::cout << "Choice: ";

            int choice;
            std::cin >> choice;

            switch (choice) {
                case 1:
                    launchFortnite();
                    break;
                case 2:
                    configureSettings();
                    break;
                case 3:
                    return;
                default:
                    std::cout << "Invalid option" << std::endl;
                    system("pause");
            }
        }
    }

    void launchFortnite() {
        clearScreen();
        std::cout << "Starting Fortnite..." << std::endl;

        if (config["FORTNITE_PATH"].empty()) {
            std::cout << "ERROR: Fortnite path not set" << std::endl;
            system("pause");
            return;
        }

        if (config["EMAIL"].empty() && config["EXCHANGE_CODE"].empty()) {
            std::cout << "ERROR: Email or Exchange Code required" << std::endl;
            system("pause");
            return;
        }

        if (config["BACKEND"].empty()) {
            std::cout << "ERROR: Backend not set" << std::endl;
            system("pause");
            return;
        }

        std::string fortnitExe = config["FORTNITE_PATH"] + "\\FortniteGame\\Binaries\\Win64\\FortniteClient-Win64-Shipping.exe";
        if (!std::filesystem::exists(fortnitExe)) {
            std::cout << "ERROR: FortniteClient-Win64-Shipping.exe not found" << std::endl;
            std::cout << "Path: " << fortnitExe << std::endl;
            system("pause");
            return;
        }

        std::cout << "Stopping existing processes..." << std::endl;
        killFortniteProcesses();

        std::cout << "Copying redirect.dll..." << std::endl;
        copyStarfallDll();

        std::string authLogin, authPassword, authType;
        
        if (config["USE_EXCHANGE"] == "true") {
            authLogin = "unused";
            authPassword = config["EXCHANGE_CODE"];
            authType = "exchangecode";
        } else {
            authLogin = config["EMAIL"];
            authPassword = config["PASSWORD"];
            authType = "epic";
        }

        std::string commandLine = "\"" + fortnitExe + "\" " +
            "-epicapp=Fortnite -epicenv=Prod -epiclocale=en-us -epicportal -nobe -fromfl=eac " +
            "-fltoken=h1cdhchd10150221h130eB56 -skippatchcheck " +
            "-caldera=eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJhY2NvdW50X2lkIjoiMTM5ZDAzOGFmOTM2NDcyODgxMTdlYWU3MWYxZGQ5ZTQiLCJnZW5lcmF0ZWQiOjE3MDQ0MTE5MDQsImNhbGRlcmFHdWlkIjoiODhjZmQ5NzYtM2U2OS00MWYzLWI2ODEtYzQyOTcxM2ZkMWFlIiwiYWNQcm92aWRlciI6IkVhc3lBbnRpQ2hlYXQiLCJub3RlcyI6IiIsImZhbGxiYWNrIjpmYWxzZX0.Q8hdxvrW2sH-3on6JEBLANB0rkPAGUwbZYPrCOMTtvA " +
            "-AUTH_LOGIN=" + authLogin + " " +
            "-AUTH_PASSWORD=" + authPassword + " " +
            "-AUTH_TYPE=" + authType + " " +
            "-backend=" + config["BACKEND"];

        std::cout << "Starting Fortnite..." << std::endl;
        
        STARTUPINFOW si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));

        std::wstring wCommandLine(commandLine.begin(), commandLine.end());
        std::wstring wFortnitePath(config["FORTNITE_PATH"].begin(), config["FORTNITE_PATH"].end());

        std::vector<wchar_t> cmdBuffer(wCommandLine.begin(), wCommandLine.end());
        cmdBuffer.push_back(L'\0');

        if (CreateProcessW(NULL, cmdBuffer.data(), NULL, NULL, FALSE, 0, NULL, 
                          wFortnitePath.c_str(), &si, &pi)) {
            std::cout << "Fortnite started successfully" << std::endl;
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        } else {
            std::cout << "Error starting Fortnite" << std::endl;
        }

        system("pause");
    }

    void configureSettings() {
        while (true) {
            clearScreen();
            std::cout << "SETTINGS" << std::endl;
            std::cout << "========" << std::endl;
            std::cout << std::endl;

            std::cout << "Current config:" << std::endl;
            std::cout << "Path: " << config["FORTNITE_PATH"] << std::endl;
            std::cout << "Email: " << config["EMAIL"] << std::endl;
            std::cout << "Backend: " << config["BACKEND"] << std::endl;
            std::cout << "Exchange mode: " << (config["USE_EXCHANGE"] == "true" ? "ON" : "OFF") << std::endl;
            std::cout << std::endl;

            std::cout << "1. Set Fortnite path" << std::endl;
            std::cout << "2. Set email" << std::endl;
            std::cout << "3. Set password" << std::endl;
            std::cout << "4. Set backend (IP:Port)" << std::endl;
            std::cout << "5. Toggle exchange mode" << std::endl;
            std::cout << "6. Back" << std::endl;
            std::cout << std::endl;
            std::cout << "Choice: ";

            int choice;
            std::cin >> choice;
            std::cin.ignore();

            switch (choice) {
                case 1: {
                    std::cout << "Fortnite path: ";
                    std::string path;
                    std::getline(std::cin, path);
                    config["FORTNITE_PATH"] = path;
                    saveConfig();
                    break;
                }
                case 2: {
                    if (config["USE_EXCHANGE"] == "true") {
                        std::cout << "Exchange code: ";
                        std::string code;
                        std::getline(std::cin, code);
                        config["EXCHANGE_CODE"] = code;
                    } else {
                        std::cout << "Email: ";
                        std::string email;
                        std::getline(std::cin, email);
                        config["EMAIL"] = email;
                    }
                    saveConfig();
                    break;
                }
                case 3: {
                    std::string password = getPassword();
                    config["PASSWORD"] = password;
                    saveConfig();
                    break;
                }
                case 4: {
                    std::cout << "Backend IP:Port: ";
                    std::string backend;
                    std::getline(std::cin, backend);
                    config["BACKEND"] = backend;
                    saveConfig();
                    break;
                }
                case 5: {
                    config["USE_EXCHANGE"] = (config["USE_EXCHANGE"] == "true") ? "false" : "true";
                    saveConfig();
                    std::cout << "Exchange mode " << (config["USE_EXCHANGE"] == "true" ? "enabled" : "disabled") << std::endl;
                    system("pause");
                    break;
                }
                case 6:
                    return;
                default:
                    std::cout << "Invalid option" << std::endl;
                    system("pause");
            }
        }
    }
};

int main() {
    try {
        AzkoV1 launcher;
        launcher.showMainMenu();
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        system("pause");
    }

    return 0;
}