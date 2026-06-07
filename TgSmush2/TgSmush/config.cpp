// Copyright (c) Isildur 2003, Jérémy Ansel 2014
// Licensed under the MIT license. See LICENSE.txt

#include "config.h"

#include <string>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <cstdlib>

Config g_config;

// std::stoi throws on malformed input, which would propagate out of this
// global's constructor before the host can do anything about it; parse
// leniently instead (malformed value -> fallback).
static int ParseInt(const std::string& value, int fallback)
{
	char* end = nullptr;
	long v = strtol(value.c_str(), &end, 10);
	return end != value.c_str() ? (int)v : fallback;
}

Config::Config()
{
	this->AspectRatioPreserved = false;
	this->ForceBackend = "";
	this->DShowRenderers = "evr,vmr9,vmr7";
	this->MFSoftwarePresent = false;
	this->MFD3DPresent = false;

	std::ifstream file("TgSmush.cfg");

	if (file.is_open())
	{
		std::string line;

		while (std::getline(file, line))
		{
			if (!line.length())
			{
				continue;
			}

			if (line[0] == '#' || line[0] == ';' || (line[0] == '/' && line[1] == '/'))
			{
				continue;
			}

			int pos = line.find("=");

			// std::isspace is overloaded; use a lambda so the overload resolves portably.
			const auto isSpace = [](unsigned char c) { return std::isspace(c) != 0; };

			std::string name = line.substr(0, pos);
			name.erase(std::remove_if(name.begin(), name.end(), isSpace), name.end());

			std::string value = line.substr(pos + 1);
			value.erase(std::remove_if(value.begin(), value.end(), isSpace), value.end());

			if (!name.length() || !value.length())
			{
				continue;
			}

			if (name == "PreserveAspectRatio")
			{
				this->AspectRatioPreserved = ParseInt(value, 0) != 0;
			}
			else if (name == "ForceBackend")
			{
				std::transform(value.begin(), value.end(), value.begin(),
					[](unsigned char c) { return (char)std::tolower(c); });
				this->ForceBackend = value;
			}
			else if (name == "DShowRenderers")
			{
				std::transform(value.begin(), value.end(), value.begin(),
					[](unsigned char c) { return (char)std::tolower(c); });
				this->DShowRenderers = value;
			}
			else if (name == "MFSoftwarePresent")
			{
				this->MFSoftwarePresent = ParseInt(value, 0) != 0;
			}
			else if (name == "MFD3DPresent")
			{
				this->MFD3DPresent = ParseInt(value, 0) != 0;
			}
		}
	}
}
