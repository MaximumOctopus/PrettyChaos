//
// PrettyChaos 1.0
//
// (c) Paul Alan Freshney 2023-2026
//
// paul@freshney.org
//
// https://github.com/MaximumOctopus/PrettyChaos
//

#pragma once

#include <fstream>

#include "Utility.h"


enum class AnimationOption { kLinear, kJuliaGrid, kMandelbrotGrid };


struct Animation
{
	AnimationOption Option = AnimationOption::kLinear;

	bool Configured = false;

	int Steps = 10;

	long double DeltaA = 0;
	long double DeltaB = 0;
	long double DeltaC = 0;
	long double DeltaD = 0;
	long double DeltaE = 0;

	bool IncludeA = false;
	bool IncludeB = false;
	bool IncludeC = false;
	bool IncludeD = false;
	bool IncludeE = false;

	bool Parameters = false;
	bool Zoom = false;

	bool ScrollPalette = false;
	int ScrollDirection = 0;    // left
	int ScrollCount = 1;

	std::wstring Prefix = L"$yyyy$mm$dd_$Th$Tm$Ts_";

	// julia grid
	long double StartJX = -1.0;
	long double EndJX = 1.0;
	long double StartJY = -1.0;
	long double EndJY = 1.0;

	long double StepJX = 0.1;
	long double StepJY = 0.1;

	bool JuliaGridAddXY = false;

	std::wstring PrefixJGrid = L"$yyyy$mm$dd_$Th$Tm$Ts_";

	// mandelbrot grid
	long double StartMX = -1.0;
	long double EndMX = 1.0;
	long double StartMY = -1.0;
	long double EndMY = 1.0;

	long double StepMX = 0.1;
	long double StepMY = 0.1;

	bool MandelbrotGridAddXY = false;

	std::wstring PrefixMGrid = L"$yyyy$mm$dd_$Th$Tm$Ts_";

    bool SaveProjectFile = false;


	std::wstring ParametersForFile(double a, double b, double c, double d, double e)
	{
		std::wstring output = L"";

		if (IncludeA)
		{
			output += L"__" + std::to_wstring(a);
		}

		if (IncludeB)
		{
			output += L"__" + std::to_wstring(b);
		}

		if (IncludeC)
		{
			output += L"__" + std::to_wstring(c);
		}

		if (IncludeD)
		{
			output += L"__" + std::to_wstring(d);
		}

		if (IncludeE)
		{
			output += L"__" + std::to_wstring(e);
		}

		return Utility::ReplaceString(output, L".", L"_");
	}

	std::wstring OptionAsString()
	{
		switch (Option)
		{
		case AnimationOption::kLinear:
			return L"0";
		case AnimationOption::kJuliaGrid:
			return L"1";
		}

        return L"0";
	}
};
