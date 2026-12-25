//
// PrettyChaos 1.0
//
// (c) Paul Alan Freshney 2023-2026
//
// paul@freshney.org
//
// https://github.com/MaximumOctopus/PrettyChaos
//

#include <vcl.h>
#pragma hdrstop

#include "FormAnimate.h"

#pragma package(smart_init)
#pragma resource "*.dfm"

TfrmAnimate *frmAnimate;


__fastcall TfrmAnimate::TfrmAnimate(TComponent* Owner)
	: TForm(Owner)
{
}


void __fastcall TfrmAnimate::FormShow(TObject *Sender)
{
	switch (AnimationConfiguration.Option)
	{
	case AnimationOption::kLinear:
		pcAnimation->TabIndex = 0;
		break;
	case AnimationOption::kJuliaGrid:
		pcAnimation->TabIndex = 1;
		break;
	}

	// animation method 1
	eSteps->Text = AnimationConfiguration.Steps;

	eDeltaA->Text = FloatToStr(AnimationConfiguration.DeltaA);
	eDeltaB->Text = FloatToStr(AnimationConfiguration.DeltaB);
	eDeltaC->Text = FloatToStr(AnimationConfiguration.DeltaC);
	eDeltaD->Text = FloatToStr(AnimationConfiguration.DeltaD);
	eDeltaE->Text = FloatToStr(AnimationConfiguration.DeltaE);

	cbIncludeA->Checked = AnimationConfiguration.IncludeA;
	cbIncludeB->Checked = AnimationConfiguration.IncludeB;
	cbIncludeC->Checked = AnimationConfiguration.IncludeC;
	cbIncludeD->Checked = AnimationConfiguration.IncludeD;
	cbIncludeE->Checked = AnimationConfiguration.IncludeE;

	cbAnimateParameters->Checked = AnimationConfiguration.Parameters;
	cbAnimateZoom->Checked = AnimationConfiguration.Zoom;

	ePrefix->Text = AnimationConfiguration.Prefix.c_str();

	cbSaveProjectFile->Checked = AnimationConfiguration.SaveProjectFile;

	// animation method 2 (julia grid)

	eGridStepX->Text = FloatToStr(AnimationConfiguration.StepJX);
	eGridStepY->Text = FloatToStr(AnimationConfiguration.StepJY);

	eStartX->Text = FloatToStr(AnimationConfiguration.StartJX);
	eEndX->Text   = FloatToStr(AnimationConfiguration.EndJX);
	eStartY->Text = FloatToStr(AnimationConfiguration.StartJY);
	eEndY->Text   = FloatToStr(AnimationConfiguration.EndJY);

	cbJuliaGridAddXY->Checked = AnimationConfiguration.JuliaGridAddXY;

	ePrefixGrid->Text = AnimationConfiguration.PrefixJGrid.c_str();

	// animation method 3 (mandelbrot grid)

	eGridMStepX->Text = FloatToStr(AnimationConfiguration.StepMX);
	eGridMStepY->Text = FloatToStr(AnimationConfiguration.StepMY);

	eStartMX->Text = FloatToStr(AnimationConfiguration.StartMX);
	eEndMX->Text   = FloatToStr(AnimationConfiguration.EndMX);
	eStartMY->Text = FloatToStr(AnimationConfiguration.StartMY);
	eEndMY->Text   = FloatToStr(AnimationConfiguration.EndMY);

	cbMandelbrotGridAddXY->Checked = AnimationConfiguration.MandelbrotGridAddXY;

	ePrefixMGrid->Text = AnimationConfiguration.PrefixMGrid.c_str();

	//

	lWarning->Visible = false;

	eGridStepXExit(NULL);
	eGridMStepXExit(NULL);
}


void __fastcall TfrmAnimate::bOKClick(TObject *Sender)
{
	// method 1

	switch (pcAnimation->TabIndex)
	{
	case 0:
	{
		AnimationConfiguration.Option = AnimationOption::kLinear;

		long double a = ToDouble(eDeltaA->Text.c_str(), 0);
		long double b = ToDouble(eDeltaB->Text.c_str(), 0);
		long double c = ToDouble(eDeltaC->Text.c_str(), 0);
		long double d = ToDouble(eDeltaD->Text.c_str(), 0);
		long double e = ToDouble(eDeltaE->Text.c_str(), 0);

		int steps = eSteps->Text.ToIntDef(0);

		AnimationConfiguration.Prefix = ePrefix->Text.c_str();

	    AnimationConfiguration.SaveProjectFile = cbSaveProjectFile->Checked;

		if (cbAnimateParameters->Checked)
		{
			if (!(a == 0 && b == 0 && c == 0 && d == 0 && e == 0 && steps == 0))
			{
				AnimationConfiguration.Configured = true;

				AnimationConfiguration.Steps = steps;

				AnimationConfiguration.DeltaA = a;
				AnimationConfiguration.DeltaB = b;
				AnimationConfiguration.DeltaC = c;
				AnimationConfiguration.DeltaD = d;
				AnimationConfiguration.DeltaE = e;

				AnimationConfiguration.IncludeA = cbIncludeA->Checked;
				AnimationConfiguration.IncludeB = cbIncludeB->Checked;
				AnimationConfiguration.IncludeC = cbIncludeC->Checked;
				AnimationConfiguration.IncludeD = cbIncludeD->Checked;
				AnimationConfiguration.IncludeE = cbIncludeE->Checked;

				AnimationConfiguration.Parameters = cbAnimateParameters->Checked;
				AnimationConfiguration.Zoom = cbAnimateZoom->Checked;

				ModalResult = mrOk;

				return;
			}

			if (cbAnimateZoom->Checked)
			{
				return;
			}
		}

		if (cbScrollPalette->Checked)
		{
			AnimationConfiguration.ScrollPalette = true;

			if (rbScrollPaletteLeft->Checked)
			{
				AnimationConfiguration.ScrollDirection = 0;
			}
			else
			{
				AnimationConfiguration.ScrollDirection = 1;
			}

			AnimationConfiguration.ScrollCount = eScrollPaletteAmount->Text.ToIntDef(1);
		}

		if (cbAnimateZoom->Checked)
		{
			if (steps != 0)
			{
				AnimationConfiguration.Steps = steps;
				AnimationConfiguration.Zoom = cbAnimateZoom->Checked;

				ModalResult = mrOk;

				return;
			}
		}

		break;
	}
	case 1:
	{
		AnimationConfiguration.Option = AnimationOption::kJuliaGrid;

		AnimationConfiguration.PrefixJGrid = ePrefixGrid->Text.c_str();

		long double a = ToDouble(eStartX->Text.c_str(), 9999);
		long double b = ToDouble(eEndX->Text.c_str(), 9999);
		long double c = ToDouble(eStartY->Text.c_str(), 9999);
		long double d = ToDouble(eEndY->Text.c_str(), 9999);

		long double x = ToDouble(eGridStepX->Text.c_str(), 9999);
		long double y = ToDouble(eGridStepY->Text.c_str(), 9999);

		if (!(a == 9999 && b == 9999 && c == 9999 && d == 9999 && x == 9999 && y == 9999))
		{
			AnimationConfiguration.StepJX = x;
			AnimationConfiguration.StepJY = y;

			AnimationConfiguration.StartJX = a;
			AnimationConfiguration.EndJX = b;
			AnimationConfiguration.StartJY = c;
			AnimationConfiguration.EndJY = d;

			AnimationConfiguration.JuliaGridAddXY = cbJuliaGridAddXY->Checked;

			ModalResult = mrOk;

			return;
		}

		break;
	}
	case 2:
	{
        AnimationConfiguration.Option = AnimationOption::kMandelbrotGrid;

		AnimationConfiguration.PrefixMGrid = ePrefixGrid->Text.c_str();

		long double a = ToDouble(eStartMX->Text.c_str(), 9999);
		long double b = ToDouble(eEndMX->Text.c_str(), 9999);
		long double c = ToDouble(eStartMY->Text.c_str(), 9999);
		long double d = ToDouble(eEndMY->Text.c_str(), 9999);

		long double x = ToDouble(eGridMStepX->Text.c_str(), 9999);
		long double y = ToDouble(eGridMStepY->Text.c_str(), 9999);

		if (!(a == 9999 && b == 9999 && c == 9999 && d == 9999 && x == 9999 && y == 9999))
		{
			AnimationConfiguration.StepMX = x;
			AnimationConfiguration.StepMY = y;

			AnimationConfiguration.StartMX = a;
			AnimationConfiguration.EndMX = b;
			AnimationConfiguration.StartMY = c;
			AnimationConfiguration.EndMY = d;

			AnimationConfiguration.MandelbrotGridAddXY = cbMandelbrotGridAddXY->Checked;

			ModalResult = mrOk;

			return;
		}

		break;
	}
	}

	lWarning->Visible = true;
}


void __fastcall TfrmAnimate::eGridStepXExit(TObject *Sender)
{
	int count = CountImagesJulia();

	lJuliaGridImageCount->Caption = L"Will create " + IntToStr(count) + L" images.";
}


void __fastcall TfrmAnimate::eGridMStepXExit(TObject *Sender)
{
	int count = CountImagesMandelbrot();

	lMandelbrotGridImageCount->Caption = L"Will create " + IntToStr(count) + L" images.";
}


int TfrmAnimate::CountImagesJulia()
{
	int i = 0;

	long double step_x = eGridStepX->Text.ToDouble();
	long double step_y = eGridStepY->Text.ToDouble();

	long double start_x = eStartX->Text.ToDouble();
	long double start_y = eStartY->Text.ToDouble();

	long double end_x = eEndX->Text.ToDouble();
	long double end_y = eEndY->Text.ToDouble();

	long double j_x = start_x;
	long double j_y = start_y;

	while (j_y < end_y)
	{
		while (j_x < end_x)
		{
			j_x += step_x;

			i++;
		}

		j_x = start_x;

		j_y += step_y;
	}

	return i;
}


int TfrmAnimate::CountImagesMandelbrot()
{
	int i = 0;

	long double step_x = eGridMStepX->Text.ToDouble();
	long double step_y = eGridMStepY->Text.ToDouble();

	long double start_x = eStartMX->Text.ToDouble();
	long double start_y = eStartMY->Text.ToDouble();

	long double end_x = eEndMX->Text.ToDouble();
	long double end_y = eEndMY->Text.ToDouble();

	long double j_x = start_x;
	long double j_y = start_y;

	while (j_y < end_y)
	{
		while (j_x < end_x)
		{
			j_x += step_x;

			i++;
		}

		j_x = start_x;

		j_y += step_y;
	}

	return i;
}


void __fastcall TfrmAnimate::eDeltaAChange(TObject *Sender)
{
	cbAnimateParameters->Checked = !(eDeltaA->Text != L"0" &&
									 eDeltaB->Text != L"0" &&
									 eDeltaC->Text != L"0" &&
									 eDeltaD->Text != L"0" &&
									 eDeltaE->Text != L"0");
}


long double TfrmAnimate::ToDouble(const std::wstring s, long double def)
{
	try
	{
		double d = stod(s);

		return d;
	}
	catch(...)
	{
	}

	return def;
}
