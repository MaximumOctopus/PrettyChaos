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
#include <Vcl.Imaging.pngimage.hpp>
#pragma hdrstop

#include <Clipbrd.hpp>

#include "main.h"

#include "FormAbout.h"
#include "FormAnimate.h"
#include "FormColourDialog.h"
#include "FormEditBounds.h"
#include "FormText.h"
#include "PaletteEditor.h"
#include "PaletteHandler.h"

#include "ColourUtility.h"
#include "Constants.h"
#include "Mandelbrot.h"
#include "MartinClassic.h"
#include "Settings.h"
#include "Utility.h"

extern PaletteHandler *GPaletteHandler;
extern Settings *GSettings;

#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmMain *frmMain;


__fastcall TfrmMain::TfrmMain(TComponent* Owner)
	: TForm(Owner)
{
	srand((unsigned)time(NULL));

	SystemPalettePath = ExtractFilePath(Application->ExeName) + L"Palettes\\";
	UserPalettePath = ExtractFilePath(Application->ExeName) + L"Palettes\\";
	ProjectPath = ExtractFilePath(Application->ExeName) + L"Projects\\";
	RenderPath = ExtractFilePath(Application->ExeName) + L"Renders\\";

	PaletteBitmap = new Graphics::TBitmap;
	PaletteBitmap->PixelFormat = pf24bit;
	PaletteBitmap->Width = 125;
	PaletteBitmap->Height = 1;

	GSettings = new Settings(ExtractFilePath(Application->ExeName).c_str());

	QPFine = 0.01;

	GPaletteHandler = new PaletteHandler();

	GFractalHandler = new FractalHandler();

	SetTitle();

	for (int t = 0; t < GFractalHandler->Fractals.size(); t++)
	{
		GFractalHandler->Fractals[t]->pp = GPaletteHandler->Palettes[0];
		GFractalHandler->Fractals[t]->pp2 = GPaletteHandler->Palettes[1];
	}

	imagedescription = new ImageDescription(ExtractFilePath(Application->ExeName).c_str());
    imagedescription->Load();

	for (int t = 0; t < GFractalHandler->Fractals.size(); t++)
	{
		cbFractalSelector->Items->Add(GFractalHandler->Fractals[t]->Name.c_str());
	}

    cbFractalSelector->ItemIndex = 0;

	history = new HistoryHandler();
	projectio = new ProjectIO();

	history->AddZoom(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->xmin, GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->xmax,
					 GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ymin, GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ymax);

	System::WideChar k = VK_RETURN;

	cbFractalSelectorChange(nullptr);

	eWidthExit(nullptr);

	UpdatePalette();

	BuildQuickPaletteMenu();

	SetChangesPending(false);
}


void __fastcall TfrmMain::FormClose(TObject *Sender, TCloseAction &Action)
{
	delete GSettings;

	imagedescription->Save();
}


void __fastcall TfrmMain::FormCloseQuery(TObject *Sender, bool &CanClose)
{
	if (GFractalHandler->ChangesPending)
	{
		if (MessageDlg(L"Exit without saving changes! Are you sure?", mtWarning, mbYesNo, 0) != mrYes)
		{
			CanClose = false;

            return;
		}
	}

	CanClose = true;
}


void __fastcall TfrmMain::FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift)

{
	if (Key == VK_UP || Key == VK_DOWN || Key == VK_LEFT || Key == VK_RIGHT)
	{
		double delta = 0.1;

		switch (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->QPM)
		{
		case QuickParameterMode::kNone:
			break;
		case QuickParameterMode::kABPlusFine:
			if (Key == VK_LEFT || Key == VK_RIGHT)
			{
				delta = QPFine;
			}

			break;
		case QuickParameterMode::kABC:
			delta = 1;

			if (Key == VK_LEFT || Key == VK_RIGHT)
			{
				delta = 0.1;
			}
			break;
		}

		if (Shift.Contains(ssShift))
		{
			double a = eVarA->Text.ToDouble();

			if (Key == VK_UP || Key == VK_LEFT)
			{
				a += delta;
			}
			else if (Key == VK_DOWN || Key == VK_RIGHT)
			{
				a -= delta;
			}

			eVarA->Text = a;
		}
		else if (Shift.Contains(ssCtrl))
		{
			double b = eVarB->Text.ToDouble();

			if (Key == VK_UP || Key == VK_LEFT)
			{
				b += delta;
			}
			else if (Key == VK_DOWN || Key == VK_RIGHT)
			{
				b -= delta;
			}

			eVarB->Text = b;
		}
		else if (Shift.Contains(ssAlt))
		{
			double c = eVarC->Text.ToDouble();

			if (Key == VK_UP || Key == VK_LEFT)
			{
				c += delta;
			}
			else if (Key == VK_DOWN || Key == VK_RIGHT)
			{
				c -= delta;
			}

			eVarC->Text = c;
		}

		if (miShowPreview->Checked)
		{
			RenderPreview();
		}
		else
		{
			sbRenderClick(nullptr);
        }
	}
}


void __fastcall TfrmMain::FormDestroy(TObject *Sender)
{
	delete GFractalHandler;
	delete GPaletteHandler;
	delete history;
	delete projectio;
	delete imagedescription;
}


void TfrmMain::UpdateFromFractalChange()
{
	UpdateAllParameters();

	UpdateRenderButton();

	cbRenderMode->Clear();

	for (int t = 0; t < GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->Parameters.size(); t++)
	{
		cbRenderMode->Items->Add(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->Parameters[t].Name.c_str());
	}

	cbBoundaryTest->Visible = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->HasTests;

	if (cbBoundaryTest->Visible)
	{
		cbBoundaryTest->Items->Clear();

		for (int t = 0; t < GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->Tests.size(); t++)
		{
			cbBoundaryTest->Items->Add(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->Tests[t].c_str());
		}

        cbBoundaryTest->ItemIndex = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->CurrentTest;
	}

	cbRenderMode->ItemIndex = 0;

	cbRenderModeChange(nullptr);

	sbAnimation->Enabled = CanEnableAnimation();
}


void TfrmMain::SetFromProjectFile(PCProject &project, Animation &animation)
{
	for (int t = 0; t < cbFractalSelector->Items->Count; t++)
	{
		if (cbFractalSelector->Items->Strings[t] == project.Name.c_str())
		{
			cbFractalSelector->ItemIndex = t;
			cbFractalSelectorChange(nullptr);
		}
	}

	eWidth->Text = project.Width;
	eHeight->Text = project.Height;

	UpdateDimension(true);

	int fractal = cbFractalSelector->ItemIndex;

	// =========================================================================

	GFractalHandler->Fractals[fractal]->SetRenderMode(project.RenderMode);
	GFractalHandler->Fractals[fractal]->n_coeff = project.nCoeff;

	cbRenderMode->ItemIndex = GFractalHandler->Fractals[fractal]->RenderMode;
	cbRenderModeChange(nullptr);

	if (cbBoundaryTest->Visible)
	{
		cbBoundaryTest->ItemIndex = project.BoundaryTest;

        cbBoundaryTestChange(cbBoundaryTest);
    }

	GFractalHandler->Fractals[fractal]->max_iterations = project.MaxIterations;
	GFractalHandler->Fractals[fractal]->bailout_radius = project.BailoutRadius;

	GFractalHandler->Fractals[fractal]->xmin = project.xmin;
	GFractalHandler->Fractals[fractal]->xmax = project.xmax;
	GFractalHandler->Fractals[fractal]->ymin = project.ymin;
	GFractalHandler->Fractals[fractal]->ymax = project.ymax;

	GFractalHandler->Fractals[fractal]->Var.a = project.var_a;
	GFractalHandler->Fractals[fractal]->Var.b = project.var_b;
	GFractalHandler->Fractals[fractal]->Var.c = project.var_c;
	GFractalHandler->Fractals[fractal]->Var.d = project.var_d;
	GFractalHandler->Fractals[fractal]->Var.e = project.var_e;

	// =========================================================================

	cbMorphEnabled->Checked = project.MorphEnabled;
	cbMorphA->Checked = project.MorphA;
	cbMorphB->Checked = project.MorphB;

	GFractalHandler->Fractals[fractal]->Var.morph_a = project.morph_var_a;
	GFractalHandler->Fractals[fractal]->Var.morph_b = project.morph_var_b;

    cbMorphType->ItemIndex = project.MorphType;

	// =========================================================================

	miSuperSample->Checked = project.SuperSampling;
	miSuperSampleClick(NULL);

	switch (project.SuperSamplingLevel)
	{
		case 4:
			miSamples4Click(miSamples4);
			break;
		case 8:
			miSamples4Click(miSamples8);
			break;
		case 16:
			miSamples4Click(miSamples16);
			break;
		case 32:
			miSamples4Click(miSamples32);
			break;
		case 64:
			miSamples4Click(miSamples64);
			break;
	}

	// =========================================================================

	eCoeffN->Text = FloatToStr(GFractalHandler->Fractals[fractal]->n_coeff);
	eIterations->Text = FloatToStr(GFractalHandler->Fractals[fractal]->max_iterations);
	eWidth->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Width);
	eHeight->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Height);

	eVarA->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.a);
	eVarB->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.b);
	eVarC->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.c);
	eVarD->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.d);
	eVarE->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.e);

	eVarAMorph->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.morph_a);
	eVarBMorph->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.morph_b);

	// =========================================================================

	if (animation.Configured)
	{
		AnimationConfiguration.Configured = true;

		AnimationConfiguration.Steps = animation.Steps;

		AnimationConfiguration.DeltaA = animation.DeltaA;
		AnimationConfiguration.DeltaB = animation.DeltaB;
		AnimationConfiguration.DeltaC = animation.DeltaC;
		AnimationConfiguration.DeltaD = animation.DeltaD;

		AnimationConfiguration.IncludeA = animation.IncludeA;
		AnimationConfiguration.IncludeB = animation.IncludeB;
		AnimationConfiguration.IncludeC = animation.IncludeC;
		AnimationConfiguration.IncludeD = animation.IncludeD;

		AnimationConfiguration.Parameters = animation.Parameters;
		AnimationConfiguration.Zoom = animation.Zoom;

		AnimationConfiguration.Prefix = animation.Prefix;
	}

	sbReZoom->Enabled = animation.Configured;

	// =========================================================================

	if (!project.PaletteFileName.empty())
	{
		std::wstring path = ExtractFilePath(Application->ExeName).c_str();

		path += L"Palettes\\" + project.PaletteFileName;

		if (FileExists(path.c_str()))
		{
			GPaletteHandler->Palettes[0]->Clear(false);

			if (!LoadAndSetPalette(0, path))
			{
				std::wstring error = L"Error loading palette \"" + project.PaletteFileName + L"\" :( Using default.";

				sbMain->SimpleText = error.c_str();
			}
		}
		else
		{
			std::wstring error = L"Unable to load palette \"" + project.PaletteFileName + L"\" :(";

			sbMain->SimpleText = error.c_str();
		}
	}

	if (!project.Palette2FileName.empty())
	{
		std::wstring path = ExtractFilePath(Application->ExeName).c_str();

		path += L"Palettes\\" + project.Palette2FileName;

		if (FileExists(path.c_str()))
		{
			GPaletteHandler->Palettes[1]->Clear(false);

			if (!LoadAndSetPalette(1, path))
			{
				std::wstring error = L"Error loading palette \"" + project.Palette2FileName + L"\" :( Using default.";

				sbMain->SimpleText = error.c_str();
			}
		}
		else
		{
			std::wstring error = L"Unable to load palette \"" + project.Palette2FileName + L"\" :(";

			sbMain->SimpleText = error.c_str();
		}
	}

	// =========================================================================

	GFractalHandler->ProjectFileName = ExtractFileName(project.ProjectFileName.c_str()).c_str();

	SetChangesPending(false);

	// =========================================================================

	UpdateAllParameters();

	UpdateFractalPanel();
}


PCProject TfrmMain::GetProjectSettings()
{
	int fractal = cbFractalSelector->ItemIndex;

	PCProject project;

	project.Name = cbFractalSelector->Text.c_str();

	project.Width = GFractalHandler->Fractals[fractal]->Width;
	project.Height = GFractalHandler->Fractals[fractal]->Height;

	project.RenderMode = GFractalHandler->Fractals[fractal]->RenderMode;
	project.BoundaryTest = GFractalHandler->Fractals[fractal]->CurrentTest;
	project.nCoeff = GFractalHandler->Fractals[fractal]->n_coeff;

	project.MaxIterations = GFractalHandler->Fractals[fractal]->max_iterations;
	project.BailoutRadius = GFractalHandler->Fractals[fractal]->bailout_radius;

	project.xmin = GFractalHandler->Fractals[fractal]->xmin;
	project.xmax = GFractalHandler->Fractals[fractal]->xmax;
	project.ymin = GFractalHandler->Fractals[fractal]->ymin;
	project.ymax = GFractalHandler->Fractals[fractal]->ymax;

	project.var_a = GFractalHandler->Fractals[fractal]->Var.a;
	project.var_b = GFractalHandler->Fractals[fractal]->Var.b;
	project.var_c = GFractalHandler->Fractals[fractal]->Var.c;
	project.var_d = GFractalHandler->Fractals[fractal]->Var.d;
	project.var_e = GFractalHandler->Fractals[fractal]->Var.e;

	if (cbMorphEnabled->Checked)
	{
		project.MorphEnabled = true;

		project.MorphA = cbMorphA->Checked;
		project.MorphB = cbMorphB->Checked;
	}

	project.morph_var_a = GFractalHandler->Fractals[fractal]->Var.morph_a;
	project.morph_var_b = GFractalHandler->Fractals[fractal]->Var.morph_b;

	project.MorphType = cbMorphType->ItemIndex;

	project.SuperSampling = miSuperSample->Checked;
	project.SuperSamplingLevel = GFractalHandler->Fractals[fractal]->supersamples;

	return project;
}


void TfrmMain::UpdateAllParameters()
{
	int fractal = cbFractalSelector->ItemIndex;

	eCoeffN->Text = FloatToStr(GFractalHandler->Fractals[fractal]->n_coeff);
	eIterations->Text = FloatToStr(GFractalHandler->Fractals[fractal]->max_iterations);
	eBailoutRadius->Text = FloatToStr(GFractalHandler->Fractals[fractal]->bailout_radius);

	eWidth->Text = GFractalHandler->Fractals[fractal]->Width;
	eHeight->Text = GFractalHandler->Fractals[fractal]->Height;

	if (gbVarABC->Visible)
	{
		eVarA->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.a);
		eVarB->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.b);
		eVarC->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.c);
		eVarD->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.d);
		eVarE->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.e);

		eVarAMorph->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.morph_a);
		eVarBMorph->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.morph_b);
	}
}


void TfrmMain::UpdateFractalPanel()
{
	int fractal = cbFractalSelector->ItemIndex;

	lXMin->Caption = FloatToStr(GFractalHandler->Fractals[fractal]->xmin);
	lXMax->Caption = FloatToStr(GFractalHandler->Fractals[fractal]->xmax);
	lYMin->Caption = FloatToStr(GFractalHandler->Fractals[fractal]->ymin);
	lYMax->Caption = FloatToStr(GFractalHandler->Fractals[fractal]->ymax);
}


void TfrmMain::UpdateDimension(bool force)
{
	int Width = eWidth->Text.ToIntDef(-1);
	int Height = eHeight->Text.ToIntDef(-1);

	if (Width > 0 && Height > 0)
	{
		int fractal = cbFractalSelector->ItemIndex;

		GFractalHandler->Fractals[fractal]->SetDimensions(force, Width, Height);

		if (GPaletteHandler->Palettes[1]->PatternLive.GradientDirection)
		{
			GPaletteHandler->Palettes[1]->SetSize(Width);
		}
		else
		{
			GPaletteHandler->Palettes[1]->SetSize(Height);
		}

		iRender->Width = Width;
		iRender->Height = Height;

		iPreview->Width = GFractalHandler->Fractals[fractal]->PreviewWidth;
		iPreview->Height = GFractalHandler->Fractals[fractal]->PreviewHeight;

		UpdateFractalPanel();

		if (miShowPreview->Checked && !IsBusy) RenderPreview();
	}
}


void TfrmMain::UpdateABCPanel()
{
	int fractal = cbFractalSelector->ItemIndex;

	gbVarABC->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsParameters;

	if (gbVarABC->Visible)
	{
		lVarA->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarA;
		eVarA->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarA;
		lVarB->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarB;
		eVarB->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarB;
		lVarC->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarC;
		eVarC->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarC;
		lVarD->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarD;
		eVarD->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarD;
		lVarE->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarE;
		eVarE->Visible = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsVarE;

		lVarA->Caption = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].VarAName.c_str();
		lVarB->Caption = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].VarBName.c_str();
		lVarC->Caption = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].VarCName.c_str();
		lVarD->Caption = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].VarDName.c_str();
		lVarE->Caption = GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].VarEName.c_str();

		eVarA->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.a);
		eVarB->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.b);
		eVarC->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.c);
		eVarD->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.d);
		eVarE->Text = FloatToStr(GFractalHandler->Fractals[fractal]->Var.e);

		cbMorphA->Caption = GFractalHandler->Fractals[fractal]->MorphNameA.c_str();
		cbMorphB->Caption = GFractalHandler->Fractals[fractal]->MorphNameB.c_str();
	}

	gbMorph->Visible = GFractalHandler->Fractals[fractal]->AcceptsMorph;
}


void TfrmMain::UpdateZoomPanel()
{
	int fractal = cbFractalSelector->ItemIndex;

	history->Zoom.clear();

	sbReset->Enabled = GFractalHandler->Fractals[fractal]->AcceptsZoom;
	sbZoomOnPoint->Enabled = GFractalHandler->Fractals[fractal]->AcceptsZoom;
	sbZoom->Enabled = GFractalHandler->Fractals[fractal]->AcceptsZoom;
	sbZoomCrop->Enabled = GFractalHandler->Fractals[fractal]->AcceptsZoom;
	sbBack->Enabled = GFractalHandler->Fractals[fractal]->AcceptsZoom;
	sbForward->Enabled = GFractalHandler->Fractals[fractal]->AcceptsZoom;
}


void __fastcall TfrmMain::sbRenderClick(TObject *Sender)
{
	bool rendered = true;

	int fractal = cbFractalSelector->ItemIndex;

	sbMain->SimpleText = "Rendering...";

	if (GFractalHandler->Fractals[fractal]->Parameters[cbRenderMode->ItemIndex].AcceptsParameters)
	{
		GFractalHandler->Fractals[fractal]->SetABC(eVarA->Text.ToDouble(),
												   eVarB->Text.ToDouble(),
												   eVarC->Text.ToDouble(),
												   eVarD->Text.ToDouble(),
												   eVarE->Text.ToDouble());

		GFractalHandler->Fractals[fractal]->SetMorph(cbMorphType->ItemIndex,
													 cbMorphA->Checked,
													 cbMorphB->Checked,
													 eVarAMorph->Text.ToDouble(),
													 eVarBMorph->Text.ToDouble());
	}

	eCoeffNExit(eCoeffN);

	GFractalHandler->Fractals[fractal]->SetDimensions(false, iRender->Width, iRender->Height);

	if (GFractalHandler->Fractals[fractal]->MultiThread)
	{
		rendered = GFractalHandler->Fractals[fractal]->MultiThreadRender(false,
																		 miSuperSample->Checked,
																	     cbMorphEnabled->Checked);

		SetWarning(!rendered);
	}
	else
	{
		GFractalHandler->Fractals[fractal]->PreRender(false);
	}

	if (rendered)
	{
		CopyFromFractalToScreen();

		if (imagedescription->Active)
		{
			RenderTextToScreen();
		}

		if (miSaveAllImages->Checked)
		{
			std::wstring file_name = Utility::ProcessFileName(__AutoSaveTemplate);

			SaveFractal(file_name, false);
		}

		std::wstring c = L"Rendered in " + GFractalHandler->Fractals[fractal]->RenderTime + L" seconds.";

		history->AddProject(GFractalHandler->Fractals[fractal]->GetAsProject(fractal));

		if (GSettings->AddImageToHistory)
		{
            // to do
		}

		UpdateLastHistoryItem();

		sbMain->SimpleText = c.c_str();
	}
	else
	{
		sbMain->SimpleText = "Invalid real and imaginary points.";
	}

    GFractalHandler->LastRenderSuccessful = rendered;
}


void TfrmMain::RenderPreview()
{
    if (IsBusy) return;

	bool rendered = true;

	if (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->Parameters[cbRenderMode->ItemIndex].AcceptsParameters)
	{
		GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->SetABC(eVarA->Text.ToDouble(),
																		eVarB->Text.ToDouble(),
																		eVarC->Text.ToDouble(),
																		eVarD->Text.ToDouble(),
																		eVarE->Text.ToDouble());
	}

	eCoeffNExit(nullptr);

	GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->SetDimensions(false, iRender->Width, iRender->Height);

	if (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->MultiThread)
	{
		rendered = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->MultiThreadRender(true, false, false);

		SetWarning(!rendered);
	}
	else
	{
		GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->PreRender(true);
	}

	if (rendered)
	{
		CopyFromFractalToPreview();
	}
	else
	{
		sbMain->SimpleText = "Invalid real and imaginary points.";
	}
}


void __fastcall TfrmMain::sbAnimationClick(TObject *Sender)
{
	switch (AnimationConfiguration.Option)
	{
	case AnimationOption::kLinear:
		AnimationLinear();
		break;
	case AnimationOption::kJuliaGrid:
		AnimationJuliaGrid();
		break;
	case AnimationOption::kMandelbrotGrid:
		AnimationMandelbrotGrid();
		break;
    }
}


void __fastcall TfrmMain::miShowPreviewClick(TObject *Sender)
{
	if (miShowPreview->Checked)
	{
		if (miShowPreview->Checked && !IsBusy) RenderPreview();
	}

    iPreview->Visible = miShowPreview->Checked;
}


void __fastcall TfrmMain::bOpenProjectClick(TObject *Sender)
{
	odMain->DefaultExt = L".prttychs";
	odMain->InitialDir = ProjectPath.c_str();
	odMain->Filter = L"PrettyChaos project files (*.prttychs);*.prttychs";

	if (odMain->Execute())
	{
		std::wstring file_name = odMain->FileName.c_str();

		IsBusy = true;

		PCProject project;
		Animation animation;

		projectio->Load(file_name, project, animation);

		SetFromProjectFile(project, animation);

		ProjectPath = ExtractFilePath(file_name.c_str());

		IsBusy = false;

		if (miShowPreview->Checked) RenderPreview();
	}
}


void __fastcall TfrmMain::bSaveProjectClick(TObject *Sender)
{
	sdMain->DefaultExt = L".prttychs";
	sdMain->InitialDir = ProjectPath.c_str();
	sdMain->Filter = L"PrettyChaos project files (*.prttychs);*.prttychs";

	if (sdMain->Execute())
	{
		std::wstring file_name = sdMain->FileName.c_str();

		PCProject project = GetProjectSettings();

		projectio->Save(file_name, project, AnimationConfiguration);

		GFractalHandler->ProjectFileName = ExtractFileName(project.ProjectFileName.c_str()).c_str();

		SetTitle();

		ProjectPath = ExtractFilePath(file_name.c_str());

		SetChangesPending(false);
	}
}


void __fastcall TfrmMain::miSaveFractalParametersClick(TObject *Sender)
{
	sdMain->DefaultExt = L".txt";
	sdMain->InitialDir = ProjectPath.c_str();
	sdMain->Filter = L"Text files (*.txt);*.txt";

	if (sdMain->Execute())
	{
		std::wstring file_name = sdMain->FileName.c_str();

		SaveFractalParameters(file_name);
	}
}


void TfrmMain::RenderTextToScreen()
{
	int y = 10;

	if (imagedescription->Location == 0)
	{
		y = iRender->Height - imagedescription->PositionY - iRender->Canvas->TextHeight(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->Description().c_str());
	}

	iRender->Canvas->Brush->Style = bsClear;
	iRender->Canvas->Font->Name = imagedescription->FontName.c_str();
    iRender->Canvas->Font->Size = imagedescription->FontSize;
	iRender->Canvas->Font->Color = TColor(0x00ffffff);
	iRender->Canvas->TextOut(imagedescription->PositionX, y, GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->Description().c_str());
}


void TfrmMain::CopyFromFractalToScreen()
{
	iRender->Picture->Assign(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->RenderCanvas);

	sbSwapImage->Tag = 0;
}


void TfrmMain::CopyFromFractalToPreview()
{
	iPreview->Picture->Assign(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->PreviewCanvas);
}


void TfrmMain::CopyFromBackupToScreen()
{
	iRender->Picture->Assign(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->CopyCanvas);

	sbSwapImage->Tag = 1;
}


void __fastcall TfrmMain::sbSaveImageClick(TObject *Sender)
{
	sdMain->DefaultExt = L".png";
	sdMain->InitialDir = RenderPath.c_str();
	sdMain->Filter = L"PNG image files (*.png);*.png";

	if (sdMain->Execute())
	{
		std::wstring file_name = sdMain->FileName.c_str();

		SaveFractal(file_name, false);

		RenderPath = ExtractFilePath(file_name.c_str());
	}
}


void TfrmMain::SaveFractal(const std::wstring file_name, bool auto_mode)
{
    if (auto_mode && !GFractalHandler->LastRenderSuccessful) return;

	TPngImage* png  = new TPngImage();
	png->Assign(iRender->Picture->Bitmap);

	png->SaveToFile(file_name.c_str());

	if (miSaveParameters->Checked)
	{
		std::wstring pfn = file_name;

		auto index = pfn.find(L".png", 0);

		if (index != std::wstring::npos)
		{
			pfn.replace(index, 4, L".txt");

			SaveFractalParameters(pfn);
		}
	}

	delete png;
}


void TfrmMain::SaveFractalParameters(const std::wstring file_name)
{
	std::ofstream file(file_name);

	if (file)
	{
		file << Formatting::to_utf8(L"Project\n");
		file << Formatting::to_utf8(L"    Application    : " + __PrettyChaosVersion + L"\n");
		file << Formatting::to_utf8(L"    Super-sampling : " + std::to_wstring(miSuperSample->Checked) + L"\n");
		file << Formatting::to_utf8(L"\n\n");

		GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ToFile(file);

		file.close();
	}
}


void __fastcall TfrmMain::iRenderMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	if (Shift.Contains(ssRight) && miRMBSetParameters->Checked)
	{
		double x = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->xmin + (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->x_resolution * X);
		double y = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ymin + (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->y_resolution * Y);

		eVarA->Text = x;
        eVarB->Text = y;
	}
	else
	{
		switch (ZoomMode)
		{
		case 0:
		{
			if (FirstPoint)
			{
				FirstPoint = false;

				ZPoint1x = X;
				ZPoint1y = Y;
			}
			else
			{
				ZoomMode = -1;

				ZPoint2x = X;
				ZPoint2y = Y;

				if (ZPoint2x < ZPoint1x) std::swap(ZPoint1x, ZPoint2x);
				if (ZPoint2y < ZPoint1y) std::swap(ZPoint1y, ZPoint2y);

				Fractal* &fractal = GFractalHandler->Fractals[cbFractalSelector->ItemIndex];

				double xmin = fractal->xmin + (((fractal->xmax - fractal->xmin) / fractal->Width) * (double)ZPoint1x);
				double xmax = fractal->xmin + (((fractal->xmax - fractal->xmin) / fractal->Width) * (double)ZPoint2x);

				double ymin = fractal->ymin + (((fractal->ymax - fractal->ymin) / fractal->Height) * (double)ZPoint1y);
				double ymax = fractal->ymin + (((fractal->ymax - fractal->ymin) / fractal->Height) * (double)ZPoint2y);

				fractal->FitToView(xmin, xmax, ymin, ymax);

				history->AddZoom(fractal->xmin, fractal->xmax, fractal->ymin, fractal->ymax);

				UpdateFractalPanel();

				iRender->Cursor = crDefault;
			}
			break;
		}
		case 1:
		{
			if (FirstPoint)
			{
				FirstPoint = false;
				ZoomMode = -1;

				sbReZoom->Enabled = true;

                Fractal* &fractal = GFractalHandler->Fractals[cbFractalSelector->ItemIndex];

				double xmin = fractal->xmin + (((fractal->xmax - fractal->xmin) / fractal->Width) * (double)X);
				double ymin = fractal->ymin + (((fractal->ymax - fractal->ymin) / fractal->Height) * (double)Y);

				ZoomPointClick(xmin, ymin);

				iRender->Cursor = crDefault;
			}
			break;
		}
		case 2:
		{
			if (FirstPoint)
			{
				FirstPoint = false;
				ZoomMode = -1;

				Fractal* &fractal = GFractalHandler->Fractals[cbFractalSelector->ItemIndex];

				double xmin = fractal->xmin + (((fractal->xmax - fractal->xmin) / fractal->Width) * (double)X);
				double ymin = fractal->ymin + (((fractal->ymax - fractal->ymin) / fractal->Height) * (double)Y);

				fractal->CentreOnPoint(xmin, ymin);

               	UpdateFractalPanel();

				iRender->Cursor = crDefault;
			}
			break;
		}
		}
	}

	if (miShowPreview->Checked && !IsBusy) RenderPreview();
}


void TfrmMain::ZoomPointClick(double X, double Y)
{
	Fractal* &fractal = GFractalHandler->Fractals[cbFractalSelector->ItemIndex];

	LastZoomX = X;
	LastZoomY = Y;

	fractal->ZoomAtPoint(LastZoomX, LastZoomY);

	history->AddZoom(fractal->xmin, fractal->xmax, fractal->ymin, fractal->ymax);

	UpdateFractalPanel();
}


void TfrmMain::ZoomOut()
{
	Fractal* &fractal = GFractalHandler->Fractals[cbFractalSelector->ItemIndex];

	fractal->ZoomOut();

	UpdateFractalPanel();
}


void __fastcall TfrmMain::miConfigAnimationClick(TObject *Sender)
{
	if (frmAnimate->ShowModal() == mrOk)
	{
		AnimationConfiguration = frmAnimate->AnimationConfiguration;

		sbAnimation->Enabled = CanEnableAnimation();
    }
}


void __fastcall TfrmMain::sbResetClick(TObject *Sender)
{
	if (cbFractalSelector->ItemIndex >= 0)
	{
		GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ResetView();

		UpdateDimension(true);

		UpdateFractalPanel();
    }
}


void __fastcall TfrmMain::sbZoomOnPointClick(TObject *Sender)
{
	if (ZoomMode != -1)
	{
		ZoomMode = -1;

		iRender->Cursor = crDefault;
	}
	else
	{
		ZoomMode = 2;
		FirstPoint = true;

		iRender->Cursor = crCross;
	}
}


void __fastcall TfrmMain::sbZoomCentreClick(TObject *Sender)
{
	sbReZoom->Enabled = true;

	Fractal* &fractal = GFractalHandler->Fractals[cbFractalSelector->ItemIndex];

	double x = iRender->Width / 2;
	double y = iRender->Height / 2;

	double xmin = fractal->xmin + (((fractal->xmax - fractal->xmin) / fractal->Width) * x);
	double ymin = fractal->ymin + (((fractal->ymax - fractal->ymin) / fractal->Height) * y);

	ZoomPointClick(xmin, ymin);

	if (miShowPreview->Checked && !IsBusy) RenderPreview();
}


void __fastcall TfrmMain::sbZoomClick(TObject *Sender)
{
	if (ZoomMode != -1)
	{
		ZoomMode = -1;

		iRender->Cursor = crDefault;
	}
	else
	{
		ZoomMode = 1;
		FirstPoint = true;

		iRender->Cursor = crCross;
	}
}


void __fastcall TfrmMain::sbZoomOutClick(TObject *Sender)
{
	ZoomOut();

	if (miShowPreview->Checked && !IsBusy) RenderPreview();
}


void __fastcall TfrmMain::sbReZoomClick(TObject *Sender)
{
	ZoomPointClick(LastZoomX, LastZoomY);

	if (miShowPreview->Checked && !IsBusy) RenderPreview();
}


void __fastcall TfrmMain::sbZoomCropClick(TObject *Sender)
{
	if (ZoomMode != -1)
	{
		ZoomMode = -1;

		iRender->Cursor = crDefault;
	}
	else
	{
		ZoomMode = 0;
		FirstPoint = true;

		iRender->Cursor = crCross;
	}
}


void __fastcall TfrmMain::sbBackClick(TObject *Sender)
{
	if (history->Zoom.size() > 1)
	{
		history->Zoom.pop_back();

		ZoomHistory& zh = history->Zoom.back();

		GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->SetView(zh.xmin, zh.xmax, zh.ymin, zh.ymax);

		UpdateFractalPanel();

   		if (miShowPreview->Checked && !IsBusy) RenderPreview();
	}
}


void __fastcall TfrmMain::sbResetAllClick(TObject *Sender)
{
	GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ResetAll();

	UpdateAllParameters();

	if (miShowPreview->Checked && !IsBusy) RenderPreview();
}


void __fastcall TfrmMain::sbCopyImageClick(TObject *Sender)
{
	GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->CopyImage();
}


void __fastcall TfrmMain::sbMergeImageClick(TObject *Sender)
{
	GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->MergeImage();

	CopyFromFractalToScreen();
}


void __fastcall TfrmMain::sbSwapImageClick(TObject *Sender)
{
	if (sbSwapImage->Tag == 0)
	{
		CopyFromBackupToScreen();
	}
	else
	{
		CopyFromFractalToScreen();
	}
}


void __fastcall TfrmMain::sbDescriptionClick(TObject *Sender)
{
	ImageDescription id = OpenTextDialog(imagedescription);

	if (id.Valid)
	{
		imagedescription->Active = id.Active;
		imagedescription->FontName = id.FontName;
		imagedescription->FontSize = id.FontSize;
        imagedescription->PositionY = id.PositionY;
	}
}


void __fastcall TfrmMain::sbAboutClick(TObject *Sender)
{
	frmAbout->ShowModal();
}


 void __fastcall TfrmMain::eWidthExit(TObject *Sender)
{
	UpdateDimension(false);

	SetChangesPending(true);
}


void __fastcall TfrmMain::bEditPaletteClick(TObject *Sender)
{
	if (OpenPalette(0, UserPalettePath))
	{
		UpdatePalette();

		if (miShowPreview->Checked) RenderPreview();

		if (miRecolour->Checked && !iPreview->Visible)
		{
			if (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->AttemptRecolour())
			{
				CopyFromFractalToScreen();
			}
		}
	}
}


void __fastcall TfrmMain::pbPalette2Click(TObject *Sender)
{
	if (OpenPalette(1, UserPalettePath))
	{
		UpdatePalette();

		if (miShowPreview->Checked) RenderPreview();

		if (miRecolour->Checked && !iPreview->Visible)
		{
			if (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->AttemptRecolour())
			{
				CopyFromFractalToScreen();
			}
		}
	}
}


void __fastcall TfrmMain::sbLoadPaletteClick(TObject *Sender)
{
	odPalette->InitialDir = UserPalettePath.c_str();

	if (odPalette->Execute())
	{
		SetNewPalette(0, odPalette->FileName.c_str());
	}
}


void TfrmMain::SetNewPalette(int index, const std::wstring file_name)
{
	GPaletteHandler->Palettes[index]->Clear(false);

	if (LoadAndSetPalette(index, file_name))
	{
		UserPalettePath = ExtractFilePath(odPalette->FileName);

		if (miShowPreview->Checked) RenderPreview();

		if (miRecolour->Checked && !miShowPreview->Checked)
		{
			if (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->AttemptRecolour())
			{
				CopyFromFractalToScreen();
			}
		}
	}
	else
	{
		std::wstring error = L"Error loading palette \"" + file_name + L"\"";

		sbMain->SimpleText = error.c_str();
	}
}


bool TfrmMain::LoadAndSetPalette(int index, const std::wstring file_name)
{
	bool result = GPaletteHandler->Palettes[index]->Load(file_name);

	GPaletteHandler->Palettes[index]->Render();
	GPaletteHandler->Palettes[index]->CopyPublic();

	UpdatePalette();

	return result;
}


void __fastcall TfrmMain::sInfinityMouseDown(TObject *Sender, TMouseButton Button,
		  TShiftState Shift, int X, int Y)
{
	bEditPaletteClick(NULL);
}


void __fastcall TfrmMain::sInfinity2MouseDown(TObject *Sender, TMouseButton Button,
		  TShiftState Shift, int X, int Y)
{
	pbPalette2Click(NULL);
}


void TfrmMain::UpdatePalette()
{
	pbPalette->Invalidate();
	pbPalette2->Invalidate();
}


void __fastcall TfrmMain::FormPaint(TObject *Sender)
{
	UpdatePalette();
}


void __fastcall TfrmMain::cbFractalSelectorChange(TObject *Sender)
{
	IsBusy = true;

	GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->SetRenderMode(cbRenderMode->ItemIndex);

	SetChangesPending(true);

	sbReZoom->Enabled = false;

	UpdateZoomPanel();

	UpdateABCPanel();

	UpdateDimension(false);

	UpdateFromFractalChange();

	SetWarning(false);

	IsBusy = false;
}


void __fastcall TfrmMain::cbRenderModeChange(TObject *Sender)
{
	GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->SetRenderMode(cbRenderMode->ItemIndex);

   	SetChangesPending(true);

	UpdateABCPanel();

    if (miShowPreview->Checked) RenderPreview();
}


void __fastcall TfrmMain::cbBoundaryTestChange(TObject *Sender)
{
	GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->CurrentTest = cbBoundaryTest->ItemIndex;
}


void __fastcall TfrmMain::eCoeffNExit(TObject *Sender)
{
	double n = eCoeffN->Text.ToDouble();
	int i = eIterations->Text.ToIntDef(-1);
	double rb = eBailoutRadius->Text.ToDouble();

	if (n <= 0)
	{
		eCoeffN->Text = FloatToStr(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->n_coeff);

		n = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->n_coeff;
	}

	if (i <= 0)
	{
		eIterations->Text = FloatToStr(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->max_iterations);

		i = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->max_iterations;
	}

	if (rb < 0)
	{
		eBailoutRadius->Text = FloatToStr(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->bailout_radius);

		rb = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->bailout_radius;
	}

	if (Sender != nullptr)
	{
		if (miShowPreview->Checked) RenderPreview();
	}

	GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->SetParameters(n, i, rb);

	SetChangesPending(true);
}


void __fastcall TfrmMain::sbCopyBoundsToClipboardClick(TObject *Sender)
{
	TClipboard *clippy = Clipboard();

	std::wstring bounds = L"xmin = " + std::to_wstring(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->xmin) +
						  L", xmax = " + std::to_wstring(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->xmax) +
						  L", ymin = " + std::to_wstring(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ymin) +
						  L", ymax = " + std::to_wstring(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ymax);

	clippy->AsText = bounds.c_str();
}


void __fastcall TfrmMain::miCopyAllToClipboardClick(TObject *Sender)
{
	TClipboard *clippy = Clipboard();

	std::wstring parameters(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->GetParameters());

	clippy->AsText = parameters.c_str();
}


void __fastcall TfrmMain::miCopyToClipboardClick(TObject *Sender)
{
	TClipboard * clippy = Clipboard();

	clippy->Assign(iRender->Picture);
}


void __fastcall TfrmMain::miQPAClick(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	switch (mi->Tag)
	{
	case 0:
		QPFine = 0.01;
		break;
	case 1:
		QPFine = 0.001;
		break;
	case 2:
		QPFine = 0.0001;
		break;
	case 3:
		QPFine = 0.00001;
		break;
	case 4:
		QPFine = 0.000001;
		break;
	}
}


void __fastcall TfrmMain::sbEditBoundsClick(TObject *Sender)
{
	int fractal = cbFractalSelector->ItemIndex;

	frmEditBounds->SetBoundsValues(
		GFractalHandler->Fractals[fractal]->Width,
		GFractalHandler->Fractals[fractal]->Height,
		GFractalHandler->Fractals[fractal]->xmin,
		GFractalHandler->Fractals[fractal]->xmax,
		GFractalHandler->Fractals[fractal]->ymin,
		GFractalHandler->Fractals[fractal]->ymax);

	if (frmEditBounds->ShowModal() == mrOk)
	{
		GFractalHandler->Fractals[fractal]->SetView(frmEditBounds->xmin,
			frmEditBounds->xmax,
			frmEditBounds->ymin,
			frmEditBounds->ymax);

        UpdateFractalPanel();
	}
}


void __fastcall TfrmMain::miDesktopDimensionClick(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	eWidth->Text = DimensionsDesktop[mi->Tag][0];
	eHeight->Text = DimensionsDesktop[mi->Tag][1];

	UpdateDimension(false);

	SetChangesPending(true);
}


void __fastcall TfrmMain::miMobileDimensionsClick(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	eWidth->Text = DimensionsPhone[mi->Tag][0];
	eHeight->Text = DimensionsPhone[mi->Tag][1];

	UpdateDimension(false);

	SetChangesPending(true);
}


void __fastcall TfrmMain::miTextureDimensionsClick(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	eWidth->Text = DimensionsTexture[mi->Tag];
	eHeight->Text = DimensionsTexture[mi->Tag];

	UpdateDimension(false);
}


void __fastcall TfrmMain::N20x20cm1Click(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	eWidth->Text = DimensionsCanvas150[mi->Tag][0];
	eHeight->Text = DimensionsCanvas150[mi->Tag][1];

	UpdateDimension(false);
}


void __fastcall TfrmMain::N20x20cm3Click(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	eWidth->Text = DimensionsCanvas150[mi->Tag][0] * 2;
	eHeight->Text = DimensionsCanvas150[mi->Tag][1] * 2;

	UpdateDimension(false);
}


void __fastcall TfrmMain::Half2Click(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	int w = StrToInt(eWidth->Text);
	int h = StrToInt(eHeight->Text);

	switch (mi->Tag)
	{
		case 0:
			w /= 4;
			h /= 4;
			break;
		case 1:
			w /= 2;
			h /= 2;
			break;
		case 2:
			w *= 2;
			h *= 2;
			break;
		case 3:
			w *= 4;
			h *= 4;
			break;
	}

	eWidth->Text = w;
	eHeight->Text = h;

	UpdateDimension(false);
}


void __fastcall TfrmMain::miExampleJS1Click(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	eVarA->Text = JuliaSetExamples[mi->Tag][0];
	eVarB->Text = JuliaSetExamples[mi->Tag][1];

	if (miShowPreview->Checked && !IsBusy) RenderPreview();
}


void __fastcall TfrmMain::miExampleJC1Click(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	eVarA->Text = JuliaCubicExamples[mi->Tag][0];
	eVarB->Text = JuliaCubicExamples[mi->Tag][1];

	if (miShowPreview->Checked && !IsBusy) RenderPreview();
}


void __fastcall TfrmMain::miExampleM1Click(TObject *Sender)
{
	TMenuItem* mi = (TMenuItem*)Sender;

	eVarA->Text = MartinExamples[mi->Tag][0];
	eVarB->Text = MartinExamples[mi->Tag][1];
	eVarC->Text = MartinExamples[mi->Tag][2];

	if (miShowPreview->Checked && !IsBusy) RenderPreview();
}


void __fastcall TfrmMain::miExitClick(TObject *Sender)
{
    Close();
}


void __fastcall TfrmMain::iRenderMouseMove(TObject *Sender, TShiftState Shift, int X,
		  int Y)
{
	double x = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->xmin + (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->x_resolution * X);
	double y = GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->ymin + (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->y_resolution * Y);

	std::wstring s = std::to_wstring(x) + L", " + std::to_wstring(y);

	lCursor->Caption = s.c_str();

	lCursorAbsolute->Caption = IntToStr(X) + L" x " + IntToStr(Y);

	///lCursorColour->Caption = ColourUtility::BGRtoRGBHex(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->Canvas[Y * iRender->Width + X]); TO DO
}


void __fastcall TfrmMain::Panel3MouseMove(TObject *Sender, TShiftState Shift, int X,
		  int Y)
{
	lCursor->Caption = "-";
    lCursorAbsolute->Caption = "-";
	lCursorColour->Caption = "-";
}


void TfrmMain::SetWarning(bool warning)
{
	if (warning)
	{
		if (lVarA->Font->Color != clMaroon)
		{
			lVarA->Font->Color = clMaroon;
			lVarB->Font->Color = clMaroon;
		}
	}
	else
	{
		if (lVarA->Font->Color != clWindowText)
		{
			lVarA->Font->Color = clWindowText;
			lVarB->Font->Color = clWindowText;
		}
	}
}


void TfrmMain::SetTitle()
{
	std::wstring title = L"PrettyChaos";

	if (GFractalHandler->ChangesPending)
	{
		title += L"*";
	}

	title += L" " + __PrettyChaosVersion;;

	if (!GFractalHandler->ProjectFileName.empty())
	{
		title += L" - " + GFractalHandler->ProjectFileName;
	}

    Caption = title.c_str();
}


void TfrmMain::UpdateRenderButton()
{
	if (miSuperSample->Checked)
	{
		std::wstring ss = L"Render (" + std::to_wstring(GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->supersamples) + L"x)";

		sbRender->Caption = ss.c_str();
	}
	else
	{
		sbRender->Caption = L"Render";
	}
}


void __fastcall TfrmMain::miSuperSampleClick(TObject *Sender)
{
	UpdateRenderButton();

	SetChangesPending(true);
}


void __fastcall TfrmMain::miSamples4Click(TObject *Sender)
{
	int fractal = cbFractalSelector->ItemIndex;

	TMenuItem* mi = (TMenuItem*)Sender;

    mi->Checked = true;

	switch (mi->Tag)
	{
		case 0:
			GFractalHandler->Fractals[fractal]->supersamples = 4;
			GFractalHandler->Fractals[fractal]->supersamplenormalistioncoefficient = 2;
			break;
		case 1:
			GFractalHandler->Fractals[fractal]->supersamples = 8;
			GFractalHandler->Fractals[fractal]->supersamplenormalistioncoefficient = 3;
			break;
		case 2:
			GFractalHandler->Fractals[fractal]->supersamples = 16;
			GFractalHandler->Fractals[fractal]->supersamplenormalistioncoefficient = 4;
			break;
		case 3:
			GFractalHandler->Fractals[fractal]->supersamples = 32;
			GFractalHandler->Fractals[fractal]->supersamplenormalistioncoefficient = 5;
			break;
		case 4:
			GFractalHandler->Fractals[fractal]->supersamples = 64;
			GFractalHandler->Fractals[fractal]->supersamplenormalistioncoefficient = 6;
			break;
	}

	UpdateRenderButton();

	SetChangesPending(true);
}


void TfrmMain::UpdateLastHistoryItem()
{
	ProjectHistory ph = history->Projects.back();

	lbHistory->Items->Add(ph.Description.c_str());
}


void __fastcall TfrmMain::sbClearHistoryClick(TObject *Sender)
{
	history->Projects.clear();
    lbHistory->Clear();
}


void __fastcall TfrmMain::lbHistoryDblClick(TObject *Sender)
{
	if (lbHistory->ItemIndex != -1)
	{
		GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->SetFromProjectHistory(history->Projects[lbHistory->ItemIndex]);

        if (miShowPreview->Checked)
		{
			RenderPreview();
		}
	}
}


void __fastcall TfrmMain::sbLoadHistoryClick(TObject *Sender)
{
	odMain->DefaultExt = L".prttychshf";
	odMain->InitialDir = ProjectPath.c_str();
	odMain->Filter = L"PrettyChaos history files (*.prttychshf);*.prttychshf";

	if (odMain->Execute())
	{
		std::wstring file_name = odMain->FileName.c_str();

		IsBusy = true;

		history->Load(file_name);

		for (int t = 0; t < history->Projects.size(); t++)
		{
			lbHistory->Items->Add(history->Projects[t].Description.c_str());
		}

		IsBusy = false;
	}
}


void __fastcall TfrmMain::sbSaveHistoryClick(TObject *Sender)
{
	sdMain->DefaultExt = L".prttychshf";
	sdMain->InitialDir = ProjectPath.c_str();
	sdMain->Filter = L"Palette history files (*.prttychshf);*.prttychshf";

	if (sdMain->Execute())
	{
		std::wstring file_name = sdMain->FileName.c_str();

		if (!history->Save(file_name))
		{

		}
	}
}


void TfrmMain::BuildQuickPaletteMenu()
{
	GPaletteHandler->UpdatePaletteList(SystemPalettePath);

	if (GPaletteHandler->AvailablePalettes.size() != 0)
	{
		for (int t = 0; t < GPaletteHandler->AvailablePalettes.size(); t++)
		{
			TMenuItem *mi = new TMenuItem(puQuickPalette);
			mi->Caption = GPaletteHandler->AvailablePalettes[t].c_str();
			mi->Tag = t;
			mi->OnClick = SelectPaletteMain;

			puQuickPalette->Items->Add(mi);

			TMenuItem *mi2 = new TMenuItem(puQuickPalette2);
			mi2->Caption = GPaletteHandler->AvailablePalettes[t].c_str();
			mi2->Tag = t;
			mi2->OnClick = SelectPaletteBackground;

			puQuickPalette2->Items->Add(mi2);
		}
	}
}


void __fastcall TfrmMain::SelectPaletteMain(TObject *Sender)
{
	TMenuItem *mi = (TMenuItem*)Sender;

	SetNewPalette(0, SystemPalettePath + GPaletteHandler->AvailablePalettes[mi->Tag] + L".palette");
}


void __fastcall TfrmMain::SelectPaletteBackground(TObject *Sender)
{
	TMenuItem *mi = (TMenuItem*)Sender;

	SetNewPalette(1, SystemPalettePath + GPaletteHandler->AvailablePalettes[mi->Tag] + L".palette");
}


void __fastcall TfrmMain::sbQuickPaletteMainClick(TObject *Sender)
{
	puQuickPalette->Popup(Left + pMain->Left + gbPalette->Left + sbQuickPaletteMain->Left + 5,
						  Top + pToolbar->Height + pMain->Top + gbPalette->Top + sbQuickPaletteMain->Top + 35);
}


void __fastcall TfrmMain::sbQuickPaletteBackgroundClick(TObject *Sender)
{
	puQuickPalette2->Popup(Left + pMain->Left + gbPalette->Left + sbQuickPaletteBackground->Left + 5,
						   Top + pToolbar->Height + pMain->Top + gbPalette->Top + sbQuickPaletteBackground->Top + 35);
}


void __fastcall TfrmMain::pbPalettePaint(TObject *Sender)
{
	pbPalette->Canvas->StretchDraw(TRect(0, 0, 124, 19), GPaletteHandler->Palettes[0]->Gradient);
	sInfinity->Brush->Color = TColor(GPaletteHandler->Palettes[0]->PatternLive.SingleColour.ToIntBGR());
}


void __fastcall TfrmMain::pbPalette2Paint(TObject *Sender)
{
	pbPalette2->Canvas->StretchDraw(TRect(0, 0, 124, 19), GPaletteHandler->Palettes[1]->Gradient);
	sInfinity2->Brush->Color = TColor(GPaletteHandler->Palettes[1]->PatternLive.SingleColour.ToIntBGR());
}


void TfrmMain::PostPaletteChange()
{
	if (miShowPreview->Checked) RenderPreview();

	if (miRecolour->Checked && !miShowPreview->Checked)
	{
			if (GFractalHandler->Fractals[cbFractalSelector->ItemIndex]->AttemptRecolour())
			{
				CopyFromFractalToScreen();
			}
	}

	//	UpdatePalette();
}


void __fastcall TfrmMain::bPaletteRightClick(TObject *Sender)
{
	int index = 0;

	if (rbSelectBackground->Checked) index = 1;

	GPaletteHandler->ShiftPaletteLeft(index);

	PostPaletteChange();
}


void __fastcall TfrmMain::bPaletteLeftClick(TObject *Sender)
{
	int index = 0;

	if (rbSelectBackground->Checked) index = 1;

	GPaletteHandler->ShiftPaletteRight(index);

	PostPaletteChange();
}


void __fastcall TfrmMain::bPaletteLeftFastClick(TObject *Sender)
{
	int index = 0;

	if (rbSelectBackground->Checked) index = 1;

	for (int t = 0; t < 10; t++)
	{
		GPaletteHandler->ShiftPaletteLeft(index);
	}

	PostPaletteChange();
}


void __fastcall TfrmMain::bPaletteRightFastClick(TObject *Sender)
{
	int index = 0;

	if (rbSelectBackground->Checked) index = 1;

	for (int t = 0; t < 10; t++)
	{
		GPaletteHandler->ShiftPaletteRight(index);
	}

	PostPaletteChange();
}


void __fastcall TfrmMain::cbMorphEnabledClick(TObject *Sender)
{
	SetChangesPending(true);
}


void __fastcall TfrmMain::cbMorphTypeChange(TObject *Sender)
{
	SetChangesPending(true);
}


void TfrmMain::SetChangesPending(bool status)
{
	GFractalHandler->ChangesPending = status;

	SetTitle();
}


void TfrmMain::AnimationLinear()
{
	for (int i = 0; i < AnimationConfiguration.Steps; i++)
	{
		sbRenderClick(nullptr);

		double a = eVarA->Text.ToDouble();
		double b = eVarB->Text.ToDouble();
		double c = eVarC->Text.ToDouble();
		double d = eVarD->Text.ToDouble();
		double e = eVarE->Text.ToDouble();

		std::wstring path = ExtractFilePath(Application->ExeName).c_str();

		std::wstring file_name = path + L"Animation\\" + AnimationConfiguration.Prefix + std::to_wstring(i + 1) + AnimationConfiguration.ParametersForFile(a, b, c, d, e) + L".png";

		SaveFractal(Utility::ProcessFileName(file_name), true);

		if (AnimationConfiguration.Parameters)
		{
			a += AnimationConfiguration.DeltaA;
			eVarA->Text = a;

			if (eVarB->Visible)
			{
				b += AnimationConfiguration.DeltaB;
				eVarB->Text = b;
			}

			if (eVarC->Visible)
			{
				c += AnimationConfiguration.DeltaC;
				eVarC->Text = c;
			}

			if (eVarD->Visible)
			{
				d += AnimationConfiguration.DeltaD;
				eVarD->Text = d;
			}

			if (eVarE->Visible)
			{
				e += AnimationConfiguration.DeltaE;
				eVarE->Text = e;
			}
		}

		if (AnimationConfiguration.ScrollPalette)
		{
			if (AnimationConfiguration.ScrollDirection)
			{
				for (int t = 0; t < AnimationConfiguration.ScrollCount; t++)
				{
					GPaletteHandler->ShiftPaletteLeft(0);
				}
			}
			else
			{
				for (int t = 0; t < AnimationConfiguration.ScrollCount; t++)
				{
					GPaletteHandler->ShiftPaletteRight(0);
				}
			}
		}

		if (AnimationConfiguration.Zoom)
		{
			if (sbReZoom->Enabled)
			{
				sbReZoomClick(nullptr);
			}
		}
	}
}


bool TfrmMain::CanEnableAnimation()
{
	if (AnimationConfiguration.Configured)
	{
		switch (AnimationConfiguration.Option)
		{
		case AnimationOption::kLinear:
			return true;
		case AnimationOption::kJuliaGrid:
			return cbFractalSelector->Text.StartsWith(L"Julia");
		case AnimationOption::kMandelbrotGrid:
			return cbFractalSelector->Text.StartsWith(L"Mandelbrot");
		}
    }

	return false;
}


void TfrmMain::AnimationJuliaGrid()
{
	int i = 0;

	std::wstring path = ExtractFilePath(Application->ExeName).c_str();

	eVarA->Text = FloatToStr(AnimationConfiguration.StartJX);
	eVarB->Text = FloatToStr(AnimationConfiguration.StartJY);

	long double j_x = AnimationConfiguration.StartJX;
	long double j_y = AnimationConfiguration.StartJY;

	while (j_y < AnimationConfiguration.EndJY)
	{
		while (j_x < AnimationConfiguration.EndJX)
		{
			sbRenderClick(nullptr);

			std::wstring file_name = path + L"Animation\\" + AnimationConfiguration.Prefix + std::to_wstring(i + 1);

			if (AnimationConfiguration.JuliaGridAddXY)
			{
                file_name += L"_" + std::to_wstring(j_x) + L"_" + std::to_wstring(j_y);
			}

			SaveFractal(Utility::ProcessFileName(file_name + L".png"), true);

			if (AnimationConfiguration.SaveProjectFile)
			{
				PCProject project = GetProjectSettings();

				projectio->Save(file_name + L".prttychs", project, AnimationConfiguration);
			}

			j_x += AnimationConfiguration.StepJX;

			eVarA->Text = FloatToStr(j_x);

			i++;
		}

		j_x = AnimationConfiguration.StartJX;

		j_y += AnimationConfiguration.StepJY;

		eVarA->Text = FloatToStr(j_x);
		eVarB->Text = FloatToStr(j_y);
	}
}


void TfrmMain::AnimationMandelbrotGrid()
{
	int i = 0;

	std::wstring path = ExtractFilePath(Application->ExeName).c_str();

	Fractal* &fractal = GFractalHandler->Fractals[cbFractalSelector->ItemIndex];

	eVarA->Text = FloatToStr(AnimationConfiguration.StartMX);
	eVarB->Text = FloatToStr(AnimationConfiguration.StartMY);

	long double j_x = AnimationConfiguration.StartMX;
	long double j_y = AnimationConfiguration.StartMY;

	while (j_y < AnimationConfiguration.EndMY)
	{
		while (j_x < AnimationConfiguration.EndMX)
		{
			sbRenderClick(nullptr);

			std::wstring file_name = path + L"Animation\\" + AnimationConfiguration.Prefix + std::to_wstring(i + 1);

			if (AnimationConfiguration.MandelbrotGridAddXY)
			{
				file_name += L"_" + std::to_wstring(j_x) + L"_" + std::to_wstring(j_y);
			}

			SaveFractal(Utility::ProcessFileName(file_name + L".png"), true);

			if (AnimationConfiguration.SaveProjectFile)
			{
				PCProject project = GetProjectSettings();

				projectio->Save(file_name + L".prttychs", project, AnimationConfiguration);
			}

			j_x += AnimationConfiguration.StepMX;

			double xmin = j_x - AnimationConfiguration.StepMX;
			double xmax = j_x + AnimationConfiguration.StepMX;

			double ymin = j_y - AnimationConfiguration.StepMY;
			double ymax = j_y + AnimationConfiguration.StepMY;

			fractal->FitToView(xmin, xmax, ymin, ymax);

			i++;
		}

		j_x = AnimationConfiguration.StartMX;

		j_y += AnimationConfiguration.StepMY;

		double xmin = j_x - AnimationConfiguration.StepMX;
		double xmax = j_x + AnimationConfiguration.StepMX;
		double ymin = j_y - AnimationConfiguration.StepMY;
		double ymax = j_y + AnimationConfiguration.StepMY;

		fractal->FitToView(xmin, xmax, ymin, ymax);
	}
}
