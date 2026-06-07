// Copyright (c) Isildur 2003, Jérémy Ansel 2014
// Licensed under the MIT license. See LICENSE.txt

#include "common.h"
#include "smush.h"

#include "video.h"

#include "xcr.player.h"
#include "dshow.player.h"
#include "mfplayer.h"

#include "../TgSmushOrig/TgSmushOrig.h"
#pragma comment(lib, "../TgSmushOrig/TgSmushOrig")

enum PlayerType
{
	PlayerType_SmushOrig,
	PlayerType_Xcr,
	PlayerType_DShow,
	PlayerType_MF,
	PlayerType_Unknown = -1
};

// Portable file-existence check. MSVC's std::ifstream(std::wstring) overload
// is a non-standard extension that does not exist in other standard libraries.
static bool FileExists(const std::wstring& path)
{
	DWORD attributes = GetFileAttributesW(path.c_str());
	return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

int g_PlayerType;
int g_Volume;
void* g_Hwnd;
void* g_DirectSound;

int SmushOrigPlayVideo(
	const char* filename,
	int arg2,
	int arg3,
	int arg4,
	int arg5,
	int width,
	int height,
	int arg8,
	int arg9,
	void* frameRenderCallback,
	int arg11,
	int arg12,
	int arg13)
{
	SmushOrigSetVolume(g_Volume);

	if (SmushOrigStartup(g_Hwnd, g_DirectSound) == 0)
	{
		return 0;
	}

	int ret = SmushOrigPlay(
		filename,
		arg2,
		arg3,
		arg4,
		arg5,
		width,
		height,
		arg8,
		arg9,
		frameRenderCallback,
		arg11,
		arg12,
		arg13);

	SmushOrigShutdown();

	return ret;
}

int SmushPlay(
	const char* filename,
	int arg2,
	int arg3,
	int arg4,
	int arg5,
	int width,
	int height,
	int arg8,
	int arg9,
	void* frameRenderCallback,
	int arg11,
	int arg12,
	int arg13)
{
	g_PlayerType = PlayerType_Unknown;

	std::string baseFileName = std::string(filename).substr(0, std::string(filename).rfind('.'));

	std::wstringstream path;
	std::string pathString;

	// Optional backend override from TgSmush.cfg (ForceBackend = xcr|dshow|mf|orig).
	// The forced backend is used only when a file it can play is present.
	const std::string& forced = g_config.ForceBackend;

	if (!forced.empty())
	{
		if (forced == "xcr" || forced == "dshow")
		{
			path.str(L"");
			path << baseFileName.c_str() << ".avi";

			if (FileExists(path.str()))
			{
				g_PlayerType = forced == "xcr" ? PlayerType_Xcr : PlayerType_DShow;
			}
			else if (forced == "dshow")
			{
				path.str(L"");
				path << baseFileName.c_str() << ".wmv";

				if (FileExists(path.str()))
				{
					g_PlayerType = PlayerType_DShow;
				}
			}
		}
		else if (forced == "mf")
		{
			path.str(L"");
			path << baseFileName.c_str() << ".mp4";

			if (FileExists(path.str()))
			{
				g_PlayerType = PlayerType_MF;
			}
		}
		else if (forced == "orig")
		{
			pathString = baseFileName + ".znm";

			if (std::ifstream(pathString))
			{
				g_PlayerType = PlayerType_SmushOrig;
			}
		}
	}

	if (g_PlayerType == PlayerType_Unknown)
	{
		path.str(L"");
		path << baseFileName.c_str() << ".avi";

		if (FileExists(path.str()))
		{
			SIZE size = GetVideoSize(path.str());

			if (size.cx <= 640 && size.cy <= 480)
			{
				g_PlayerType = PlayerType_Xcr;
			}
			else
			{
				g_PlayerType = PlayerType_DShow;
			}
		}
	}

	if (g_PlayerType == PlayerType_Unknown)
	{
		path.str(L"");
		path << baseFileName.c_str() << ".wmv";

		if (FileExists(path.str()))
		{
			g_PlayerType = PlayerType_DShow;
		}
	}

	if (g_PlayerType == PlayerType_Unknown)
	{
		path.str(L"");
		path << baseFileName.c_str() << ".mp4";

		if (FileExists(path.str()))
		{
			g_PlayerType = PlayerType_MF;
		}
	}

	if (g_PlayerType == PlayerType_Unknown)
	{
		pathString = baseFileName + ".znm";

		if (std::ifstream(pathString))
		{
			g_PlayerType = PlayerType_SmushOrig;
		}
	}

	if (g_PlayerType == PlayerType_Unknown)
	{
		pathString = filename;

		if (std::ifstream(pathString))
		{
			g_PlayerType = PlayerType_SmushOrig;
		}
	}

	switch (g_PlayerType)
	{
	case PlayerType_SmushOrig:
		return SmushOrigPlayVideo(
			pathString.c_str(),
			arg2,
			arg3,
			arg4,
			arg5,
			width,
			height,
			arg8,
			arg9,
			frameRenderCallback,
			arg11,
			arg12,
			arg13);

	case PlayerType_Xcr:
		return XcrPlayVideo(path.str(), frameRenderCallback);

	case PlayerType_DShow:
		return DShowPlayVideo(path.str());

	case PlayerType_MF:
		return MFPlayVideo(path.str());
	}

	return 0;
}

int SmushGetFrameCount()
{
	switch (g_PlayerType)
	{
	case PlayerType_SmushOrig:
		return SmushOrigGetFrameCount();

	case PlayerType_Xcr:
		return XcrGetFrameCount();

	case PlayerType_DShow:
		return 0;

	case PlayerType_MF:
		return 0;
	}

	return 0;
}

void SmushSetVolume(int volume)
{
	g_Volume = volume;
}

int SmushStartup(void* hwnd, void* directSound)
{
	g_Hwnd = hwnd;
	g_DirectSound = directSound;

	return 1;
}

void SmushShutdown()
{
}
