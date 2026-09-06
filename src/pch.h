#pragma once

#pragma comment(lib, "JCore.lib")
#pragma comment(lib, "JNet.lib")
#pragma comment(lib, "JDB.lib")
#pragma comment(lib, "JParse.lib")
#pragma comment(lib, "hiredis.lib")
#include "NewOverloading.h"
#include <JCore/JWindows.h>
#include <JCore/SLog.h>
#include <JCore/Profiler.h>
#include "GameProfile.h"
#include "LogTag.h"

#undef SLOG
#undef ELOG 
#undef SLOGH 
#undef ELOGH
#undef SLOGA
#undef ELOGA

#undef DLOG
#undef DLOGH
#undef DLOGA
#undef DLOGHA

#define LOG_FLAG_CUSTOM LOGDATE | LOGTIME | LOGLEVEL | LOGFUNC | LOGCOUNTER

#define SLOG(type, format, ...) CLogger::Log(type, LOG_LEVEL_SYSTEM, LOG_FLAG_CUSTOM, __func__, __LINE__, format, __VA_ARGS__)
#define ELOG(type, format, ...) CLogger::Log(type, LOG_LEVEL_ERROR, LOG_FLAG_CUSTOM, __func__, __LINE__, format, __VA_ARGS__)
#define SLOGH(type, log, ptr, length) CLogger::LogHex(type, LOG_LEVEL_SYSTEM, LOG_FLAG_CUSTOM, __func__, __LINE__, log, ptr, length)
#define ELOGH(type, log, ptr, length) CLogger::LogHex(type, LOG_LEVEL_ERROR, LOG_FLAG_CUSTOM, __func__, __LINE__, log, ptr, length)
#define SLOGA(type, format, ...) CLogger::LogA(LOG_LEVEL_SYSTEM, LogMessage::pool.Alloc(type, LOG_LEVEL_SYSTEM, LOG_FLAG_CUSTOM, __func__, __LINE__, format, __VA_ARGS__))
#define ELOGA(type, format, ...) CLogger::LogA(LOG_LEVEL_ERROR, LogMessage::pool.Alloc(type, LOG_LEVEL_ERROR, LOG_FLAG_CUSTOM, __func__, __LINE__, format, __VA_ARGS__))

#define DLOG(type, format, ...) CLogger::Log(type, LOG_LEVEL_DEBUG, LOG_FLAG_CUSTOM, __func__, __LINE__, format, __VA_ARGS__)
#define DLOGH(type, log, ptr, length) CLogger::LogHex(type, LOG_LEVEL_DEBUG, LOG_FLAG_CUSTOM, __func__, __LINE__, log, ptr, length)
#define DLOGHA(type, log, ptr, length) CLogger::LogA(LOG_LEVEL_DEBUG, LogMessage::pool.Alloc(log, ptr, length, type, LOG_LEVEL_DEBUG, LOG_FLAG_CUSTOM, __func__, __LINE__))
#define DLOGA(type, format, ...) CLogger::LogA(LOG_LEVEL_DEBUG, LogMessage::pool.Alloc(type, LOG_LEVEL_DEBUG, LOG_FLAG_CUSTOM, __func__, __LINE__, format, __VA_ARGS__))
