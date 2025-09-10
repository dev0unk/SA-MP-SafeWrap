🛡️ SafeWrap - Secure Wrapper for SA-MP Functions

SafeWrap is a comprehensive include library for SA-MP (San Andreas Multiplayer) that provides safe wrappers around native functions to prevent common errors and improve server stability. Developed by Jhon & Kaique, this library offers enhanced error handling, parameter validation, and debugging capabilities.

✨ Features

· Error Handling System: Comprehensive error enumeration and tracking system
· Parameter Validation: Automatic null and range checking for function parameters
· Safe String Operations: Protected string manipulation with overflow prevention
· Player Safety Checks: Valid player verification before operations
· Debugging Tools: Built-in logging and assertion system
· Memory Safety: Protected file operations and memory access
· Backward Compatibility: ALS-compatible wrappers that don't break existing code

📦 Installation

1. Download the a_safewrap.inc file
2. Place it in your pawno/includes directory
3. Include it in your script:

```pawn
#include <a_safewrap>
```

🚀 Quick Start

Basic Usage

```pawn
public OnGameModeInit() {
    Safewrap_Init(); // Initialize the SafeWrap system
    
    // Use safe wrappers instead of native functions
    SW_SendClientMessageToAll(0xFFFFFFFF, "Server has started with SafeWrap protection!");
    return 1;
}
```

Error Handling Example

```pawn
public OnPlayerConnect(playerid) {
    new playerName[MAX_PLAYER_NAME];
    
    // Safe player name retrieval
    if(!SW_GetPlayerName(playerid, playerName)) {
        new error = Safewrap_GetLastError();
        printf("Failed to get player name: Error %d", error);
        return 0;
    }
    
    printf("%s has joined the server", SW_PlayerName(playerid));
    return 1;
}
```

Safe String Operations

```pawn
stock SafeWelcomeMessage(playerid, const name[]) {
    SW_NullCheck(name); // Automatic null check
    
    new message[128];
    SW_format(message, sizeof(message), "Welcome, %s! Enjoy your stay.", name);
    
    if(Safewrap_GetLastError() == SAFEWRAP_ERROR_STRING_OVERFLOW) {
        SW_SendClientMessage(playerid, 0xFF0000FF, "Welcome! Name was too long to display fully.");
    } else {
        SW_SendClientMessage(playerid, 0x00FF00FF, message);
    }
}
```

🔧 Configuration

You can customize SafeWrap behavior with these preprocessor definitions:

```pawn
#define SAFEWRAP_MAX_STRING 1024    // Custom max string size
#define SAFEWRAP_MAX_PLAYER_NAME 32 // Custom player name length
#define SAFEWRAP_DEBUG true         // Enable debug mode
```

📋 API Reference

Core Functions

· Safewrap_Init() - Initialize the SafeWrap system
· Safewrap_GetLastError() - Get the last error code
· Safewrap_SetError(error, additional_data) - Manually set an error
· Safewrap_LogMessage(message[], file[] = "", line = -1) - Log a message

Utility Macros

· SW_String(str) - Safe string representation
· SW_PlayerName(playerid) - Safe player name retrieval
· SW_Log(message) - Log with file and line information
· SW_Assert(condition, message) - Runtime assertion checking
· SW_Try(operation) - Error-handled operation block
· SW_NullCheck(parameter) - Null parameter validation
· SW_RangeCheck(value, min, max) - Range validation

Wrapped Functions

SafeWrap provides safe versions of common SA-MP functions:

· SW_SetPlayerName, SW_GetPlayerName
· SW_SendClientMessage, SW_SendClientMessageToAll
· SW_CreateVehicle, SW_GetVehiclePos
· SW_strcpy, SW_format
· SW_fopen, SW_fread
· SW_CallLocalFunction
· SW_SetTimer

🛡️ Error Codes

The library defines these error types in E_SAFEWRAP_ERROR:

· SAFEWRAP_ERROR_NONE - No error
· SAFEWRAP_ERROR_INVALID_PLAYER - Invalid player ID
· SAFEWRAP_ERROR_INVALID_VEHICLE - Invalid vehicle ID
· SAFEWRAP_ERROR_STRING_OVERFLOW - String buffer overflow
· SAFEWRAP_ERROR_NULL_PARAM - Null parameter provided
· SAFEWRAP_ERROR_RANGE - Value out of valid range
· And more...

🔍 Debugging

Enable debug mode to get detailed logs:

```pawn
#define SAFEWRAP_DEBUG true
```

Use assertions to catch problems early:

```pawn
SW_Assert(IsPlayerConnected(playerid), "Player must be connected");
```

📝 Examples

Safe Player Management

```pawn
stock SafeKickWithReason(playerid, const reason[]) {
    SW_NullCheck(reason);
    
    if(!IsPlayerConnected(playerid)) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PLAYER, playerid);
    }
    
    SW_SendClientMessage(playerid, 0xFF0000FF, reason);
    return Safewrap_KickPlayerSafe(playerid, reason);
}
```

Protected File Operations

```pawn
stock LoadConfigFile(const filename[]) {
    new File:handle = SW_fopen(filename, "r");
    if(!handle) {
        SW_Log("Failed to open config file");
        return 0;
    }
    
    new line[256];
    while(SW_fread(handle, line)) {
        if(Safewrap_IsValidString(line)) {
            ProcessConfigLine(line);
        }
    }
    
    fclose(handle);
    return 1;
}
```

🤝 Contributing

We welcome contributions! Please feel free to submit pull requests or open issues for bugs and feature requests.

📄 License

Copyright (c) 2025 Jhon & Kaique. All rights reserved.

⚠️ Disclaimer

This include is provided as-is. While it significantly improves stability, always test thoroughly in your development environment before deploying to production.
