# AzkoV1 - Fortnite Launcher

Simple C++ Fortnite launcher for private servers.

**Enjoy skids!** 🚀

## Features

- Launch Fortnite with custom backends
- Email/Password and Exchange Code authentication  
- Simple console interface
- Configuration persistence

## Usage

1. Open `AzkoV1.sln` in Visual Studio
2. Build Solution (Release x64 recommended) 
3. Run the executable
4. Configure your settings (Fortnite path, email, backend)
5. Launch Fortnite

## Configuration

The launcher creates `config.ini` automatically with:
- `FORTNITE_PATH` - Path to your Fortnite installation
- `EMAIL` - Your Epic Games email
- `PASSWORD` - Your Epic Games password
- `BACKEND` - Server IP:Port (e.g., 127.0.0.1:3551)
- `USE_EXCHANGE` - Use exchange code instead of email/password
- `EXCHANGE_CODE` - Exchange code for authentication

## Requirements

- Visual Studio 2019/2022 with C++ development tools
- Windows SDK
- Fortnite installation

## Build

```
1. Open AzkoV1.sln
2. Select Release|x64  
3. Build > Build Solution
```

## Disclaimer

**FOR EDUCATIONAL PURPOSES ONLY**

This project is provided for educational and research purposes only. The author is not responsible for any misuse, damage, or consequences resulting from the use of this software. Users are solely responsible for their actions and must comply with all applicable laws and terms of service.

---

**Enjoy skidding!**