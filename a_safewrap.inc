/*************************************************************
* a_safewrap.inc                                             *
* Safe wrapper utilities for SA-MP functions                 *
*                                                            *
* Authors: Jhon & Kaique                                     *
* Copyright (c) 2025. All rights reserved.                   *
*************************************************************/

#if defined _safewrap_included
    #endinput
#endif

#define _safewrap_included

#include <a_samp>

#if !defined SAFEWRAP_MAX_STRING
    #define SAFEWRAP_MAX_STRING (512)
#endif

#if !defined SAFEWRAP_MAX_PLAYER_NAME
    #define SAFEWRAP_MAX_PLAYER_NAME (24)
#endif

#if !defined SAFEWRAP_MAX_LOG_MESSAGE
    #define SAFEWRAP_MAX_LOG_MESSAGE (256)
#endif

#if !defined SAFEWRAP_DEBUG
    #define SAFEWRAP_DEBUG (false)
#endif

#define SAFEWRAP_VERSION "1.0.0"
#define SAFEWRAP_AUTHOR "Jhon & Kaique"

#define SW_String(%0) \
    (isnull(%0) ? ("(null)") : (%0))

#define SW_PlayerName(%0) \
    (IsPlayerConnected(%0) ? (ReturnPlayerName(%0)) : ("Invalid Player"))

#define SW_Log(%0) \
    Safewrap_LogMessage(%0, __FILE__, __LINE__)

#define SW_Assert(%0,%1) \
    if(!(%0)) { \
        printf("[SafeWrap] Assertion failed: %s | File: %s | Line: %d", %1, __FILE__, __LINE__); \
        Safewrap_SetError(SAFEWRAP_ERROR_ASSERTION, -1); \
    }

#define SW_Try(%0) \
    do { \
        g_safewrap_last_error = SAFEWRAP_ERROR_NONE; \
        %0; \
        if(g_safewrap_last_error != SAFEWRAP_ERROR_NONE) { \
            printf("[SafeWrap] Operation failed with error: %d", g_safewrap_last_error); \
        } \
    } while(0)

#define SW_NullCheck(%0) \
    if(isnull(%0)) { \
        Safewrap_SetError(SAFEWRAP_ERROR_NULL_PARAM, -1); \
        return 0; \
    }

#define SW_RangeCheck(%0,%1,%2) \
    if((%0) < (%1) || (%0) > (%2)) { \
        Safewrap_SetError(SAFEWRAP_ERROR_RANGE, -1); \
        return 0; \
    }

#define SW_Between(%0,%1,%2) \
    ((%0) >= (%1) && (%0) <= (%2))

enum E_SAFEWRAP_ERROR {
    SAFEWRAP_ERROR_NONE,
    SAFEWRAP_ERROR_INVALID_PLAYER,
    SAFEWRAP_ERROR_INVALID_VEHICLE,
    SAFEWRAP_ERROR_INVALID_OBJECT,
    SAFEWRAP_ERROR_INVALID_ACTOR,
    SAFEWRAP_ERROR_INVALID_PARAM,
    SAFEWRAP_ERROR_STRING_OVERFLOW,
    SAFEWRAP_ERROR_MEMORY,
    SAFEWRAP_ERROR_LIMIT_REACHED,
    SAFEWRAP_ERROR_NULL_PARAM,
    SAFEWRAP_ERROR_RANGE,
    SAFEWRAP_ERROR_ASSERTION,
    SAFEWRAP_ERROR_FILE,
    SAFEWRAP_ERROR_NETWORK
};

static 
    bool:g_safewrap_initialized = false,
    g_safewrap_last_error = SAFEWRAP_ERROR_NONE,
    g_safewrap_log_callback[32] = "OnSafewrapLog";

forward OnSafewrapError(error_type, additional_data = -1);
forward OnSafewrapLog(const message[]);

stock Safewrap_Init() {
    if(g_safewrap_initialized) {
        return 0;
    }
    
    printf("[SafeWrap] Sistema inicializado v%s por %s", SAFEWRAP_VERSION, SAFEWRAP_AUTHOR);
    g_safewrap_initialized = true;
    g_safewrap_last_error = SAFEWRAP_ERROR_NONE;
    
    #if SAFEWRAP_DEBUG
    printf("[SafeWrap] Modo debug ativado");
    #endif
    
    return 1;
}

stock Safewrap_GetLastError() {
    return g_safewrap_last_error;
}

stock Safewrap_SetError(error, additional_data = -1) {
    g_safewrap_last_error = error;
    
    if(funcidx("OnSafewrapError") != -1) {
        CallLocalFunction("OnSafewrapError", "ii", error, additional_data);
    }
    
    #if SAFEWRAP_DEBUG
    printf("[SafeWrap] Error %d set (Additional: %d)", error, additional_data);
    #endif
    
    return 0;
}

stock Safewrap_SetLogCallback(const callback[]) {
    if(isnull(callback)) {
        return 0;
    }
    
    format(g_safewrap_log_callback, sizeof(g_safewrap_log_callback), "%s", callback);
    return 1;
}

stock Safewrap_LogMessage(const message[], const file[] = "", line = -1) {
    new logMessage[SAFEWRAP_MAX_LOG_MESSAGE];
    
    if(line != -1 && !isnull(file)) {
        format(logMessage, sizeof(logMessage), "[%s:%d] %s", file, line, message);
    } else {
        format(logMessage, sizeof(logMessage), "%s", message);
    }
    
    if(funcidx(g_safewrap_log_callback) != -1) {
        CallLocalFunction(g_safewrap_log_callback, "s", logMessage);
    }
    
    printf("[SafeWrap] %s", logMessage);
    return 1;
}

stock Safewrap_IsValidString(const str[], max_length = SAFEWRAP_MAX_STRING) {
    if(isnull(str)) return false;
    if(strlen(str) > max_length) return false;
    
    for(new i; i < strlen(str); i++) {
        if(str[i] == '\0' || str[i] == '\n' || str[i] == '\r' || str[i] == '\t') {
            continue;
        }
        if(str[i] < 32 || str[i] > 126) {
            return false;
        }
    }
    
    return true;
}

stock Safewrap_HexToInt(const string[]) {
    if(isnull(string)) return 0;
    
    new result = 0;
    for(new i; string[i] != '\0'; i++) {
        result = result << 4;
        if(string[i] >= '0' && string[i] <= '9') {
            result |= string[i] - '0';
        } else if(string[i] >= 'A' && string[i] <= 'F') {
            result |= string[i] - 'A' + 10;
        } else if(string[i] >= 'a' && string[i] <= 'f') {
            result |= string[i] - 'a' + 10;
        } else {
            return 0;
        }
    }
    return result;
}

stock Safewrap_ColorToHex(color) {
    new hex[10];
    format(hex, sizeof(hex), "%06x", color >>> 8);
    return hex;
}

stock Safewrap_GetPlayerIpSafe(playerid, ip[], size = sizeof(ip)) {
    if(!IsPlayerConnected(playerid)) {
        ip[0] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PLAYER, playerid);
    }
    
    GetPlayerIp(playerid, ip, size);
    return 1;
}

stock Safewrap_GetPlayerPingSafe(playerid) {
    if(!IsPlayerConnected(playerid)) {
        Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PLAYER, playerid);
        return -1;
    }
    
    return GetPlayerPing(playerid);
}

stock Safewrap_KickPlayerSafe(playerid, const reason[] = "") {
    if(!IsPlayerConnected(playerid)) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PLAYER, playerid);
    }
    
    if(isnull(reason)) {
        return Kick(playerid);
    } else {
        SendClientMessage(playerid, 0xFF0000FF, reason);
        SetTimerEx("SW_DelayedKick", 100, false, "i", playerid);
        return 1;
    }
}

forward SW_DelayedKick(playerid);
public SW_DelayedKick(playerid) {
    if(IsPlayerConnected(playerid)) {
        Kick(playerid);
    }
}

stock Safewrap_BanPlayerSafe(playerid, const reason[] = "") {
    if(!IsPlayerConnected(playerid)) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PLAYER, playerid);
    }
    
    if(isnull(reason)) {
        return Ban(playerid);
    } else {
        SendClientMessage(playerid, 0xFF0000FF, reason);
        SetTimerEx("SW_DelayedBan", 100, false, "i", playerid);
        return 1;
    }
}

forward SW_DelayedBan(playerid);
public SW_DelayedBan(playerid) {
    if(IsPlayerConnected(playerid)) {
        Ban(playerid);
    }
}

stock SW_SetPlayerName(playerid, const newname[]) {
    SW_NullCheck(newname);
    
    if(!IsPlayerConnected(playerid)) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PLAYER, playerid);
    }
    
    if(strlen(newname) < 1 || strlen(newname) > SAFEWRAP_MAX_PLAYER_NAME) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM, playerid);
    }
    
    for(new i; i < strlen(newname); i++) {
        if(newname[i] == '%' || newname[i] == ';' || newname[i] == ')' || newname[i] == '(') {
            return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM, playerid);
        }
    }
    
    return SetPlayerName(playerid, newname);
}

#if defined _ALS_SetPlayerName
    #undef SetPlayerName
#else
    #define _ALS_SetPlayerName
#endif
#define SetPlayerName SW_SetPlayerName

stock SW_GetPlayerName(playerid, name[], size = sizeof(name)) {
    if(!IsPlayerConnected(playerid)) {
        name[0] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PLAYER, playerid);
    }
    
    if(size < 1) {
        name[0] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM, playerid);
    }
    
    return GetPlayerName(playerid, name, size);
}

#if defined _ALS_GetPlayerName
    #undef GetPlayerName
#else
    #define _ALS_GetPlayerName
#endif
#define GetPlayerName SW_GetPlayerName

stock SW_SendClientMessage(playerid, color, const message[]) {
    SW_NullCheck(message);
    
    if(!IsPlayerConnected(playerid)) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PLAYER, playerid);
    }
    
    return SendClientMessage(playerid, color, message);
}

#if defined _ALS_SendClientMessage
    #undef SendClientMessage
#else
    #define _ALS_SendClientMessage
#endif
#define SendClientMessage SW_SendClientMessage

stock SW_SendClientMessageToAll(color, const message[]) {
    SW_NullCheck(message);
    
    for(new i; i < GetMaxPlayers(); i++) {
        if(IsPlayerConnected(i)) {
            SendClientMessage(i, color, message);
        }
    }
    
    return 1;
}

#if defined _ALS_SendClientMessageToAll
    #undef SendClientMessageToAll
#else
    #define _ALS_SendClientMessageToAll
#endif
#define SendClientMessageToAll SW_SendClientMessageToAll

stock SW_CreateVehicle(vehicletype, Float:x, Float:y, Float:z, Float:rotation, 
    color1, color2, respawn_delay, bool:addsiren = false) 
{
    if(respawn_delay < -1 || respawn_delay > 2147483647) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM);
    }
    
    return CreateVehicle(vehicletype, x, y, z, rotation, color1, color2, respawn_delay, addsiren);
}

#if defined _ALS_CreateVehicle
    #undef CreateVehicle
#else
    #define _ALS_CreateVehicle
#endif
#define CreateVehicle SW_CreateVehicle

stock SW_GetVehiclePos(vehicleid, &Float:x, &Float:y, &Float:z) {
    if(!GetVehicleModel(vehicleid)) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_VEHICLE, vehicleid);
    }
    
    return GetVehiclePos(vehicleid, x, y, z);
}

#if defined _ALS_GetVehiclePos
    #undef GetVehiclePos
#else
    #define _ALS_GetVehiclePos
#endif
#define GetVehiclePos SW_GetVehiclePos

stock SW_strcpy(dest[], const source[], size = sizeof(dest)) {
    SW_NullCheck(source);
    
    if(size <= 0) {
        dest[0] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM);
    }
    
    new source_len = strlen(source);
    if(source_len >= size) {
        strmid(dest, source, 0, size - 1);
        dest[size - 1] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_STRING_OVERFLOW);
    }
    
    return strcpy(dest, source, size);
}

#if defined _ALS_strcpy
    #undef strcpy
#else
    #define _ALS_strcpy
#endif
#define strcpy SW_strcpy

stock SW_format(output[], len, const format[], {Float,_}:...) {
    SW_NullCheck(format);
    
    if(len <= 0) {
        output[0] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM);
    }
    
    new num_args = numargs();
    if(num_args < 3) {
        output[0] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM);
    }
    
    new result;
    if(num_args == 3) {
        result = format(output, len, format);
    } else {
        result = format(output, len, format, ___(3));
    }
    
    if(result >= len) {
        output[len - 1] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_STRING_OVERFLOW);
    }
    
    return result;
}

#if defined _ALS_format
    #undef format
#else
    #define _ALS_format
#endif
#define format SW_format

stock File:SW_fopen(const name[], const mode[]) {
    SW_NullCheck(name);
    SW_NullCheck(mode);
    
    if(strfind(name, "../") != -1 || strfind(name, "..\\") != -1) {
        return File:0;
    }
    
    return fopen(name, mode);
}

#if defined _ALS_fopen
    #undef fopen
#else
    #define _ALS_fopen
#endif
#define fopen SW_fopen

stock SW_fread(File:handle, string[], size = sizeof(string), bool:pack = false) {
    if(!handle) {
        string[0] = EOS;
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM);
    }
    
    new result = fread(handle, string, size, pack);
    
    if(result > 0 && result < size) {
        string[result] = EOS;
    } else if(result >= size) {
        string[size - 1] = EOS;
    }
    
    return result;
}

#if defined _ALS_fread
    #undef fread
#else
    #define _ALS_fread
#endif
#define fread SW_fread

stock SW_CallLocalFunction(const function[], const format[], {Float,_}:...) {
    SW_NullCheck(function);
    
    if(funcidx(function) == -1) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM);
    }
    
    new num_args = numargs();
    if(num_args == 2) {
        return CallLocalFunction(function, format);
    } else {
        return CallLocalFunction(function, format, ___(2));
    }
}

#if defined _ALS_CallLocalFunction
    #undef CallLocalFunction
#else
    #define _ALS_CallLocalFunction
#endif
#define CallLocalFunction SW_CallLocalFunction

stock SW_SetTimer(const function[], interval, repeating) {
    SW_NullCheck(function);
    
    if(interval < 1) {
        return Safewrap_SetError(SAFEWRAP_ERROR_INVALID_PARAM);
    }
    
    if(funcidx(function) == -1) {
        SW_Log("Aviso: Timer setado para função não existente");
    }
    
    return SetTimer(function, interval, repeating);
}

#if defined _ALS_SetTimer
    #undef SetTimer
#else
    #define _ALS_SetTimer
#endif
#define SetTimer SW_SetTimer

public OnGameModeInit() {
    Safewrap_Init();
    
    #if defined SW_OnGameModeInit
        return SW_OnGameModeInit();
    #else
        return 1;
    #endif
}

#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
    #define _ALS_OnGameModeInit
#endif

#define OnGameModeInit SW_OnGameModeInit
#if defined SW_OnGameModeInit
    forward SW_OnGameModeInit();
#endif

public OnFilterScriptInit() {
    Safewrap_Init();
    
    #if defined SW_OnFilterScriptInit
        return SW_OnFilterScriptInit();
    #else
        return 1;
    #endif
}

#if defined _ALS_OnFilterScriptInit
    #undef OnFilterScriptInit
#else
    #define _ALS_OnFilterScriptInit
#endif

#define OnFilterScriptInit SW_OnFilterScriptInit
#if defined SW_OnFilterScriptInit
    forward SW_OnFilterScriptInit();
#endif

stock ReturnPlayerName(playerid) {
    new name[MAX_PLAYER_NAME];
    GetPlayerName(playerid, name, sizeof(name));
    return name;
}