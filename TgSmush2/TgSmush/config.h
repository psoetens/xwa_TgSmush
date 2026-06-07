// Copyright (c) Isildur 2003, Jérémy Ansel 2014
// Licensed under the MIT license. See LICENSE.txt

#pragma once

#include <string>

class Config
{
public:
	Config();

	bool AspectRatioPreserved;

	// Force a playback backend regardless of automatic file-type dispatch.
	// Values: "" (auto, default), "xcr", "dshow", "mf", "orig".
	std::string ForceBackend;

	// Comma-separated DirectShow video renderer order.
	// Default "evr,vmr9,vmr7". Useful where EVR claims success but does not
	// present frames (e.g. Wine).
	std::string DShowRenderers;

	// When 1, the Media Foundation path also presents decoded frames onto the
	// playback window with GDI (StretchDIBits) from the sample-grabber branch.
	// Useful where the EVR sink renders black (e.g. Wine). Default 0.
	bool MFSoftwarePresent;
	bool MFD3DPresent;
};

extern Config g_config;
