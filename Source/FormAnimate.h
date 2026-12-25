//
// PrettyChaos 1.0
//
// (c) Paul Alan Freshney 2023-2026
//
// paul@freshney.org
//
// https://github.com/MaximumOctopus/PrettyChaos
//

#ifndef FormAnimateH
#define FormAnimateH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>

#include "Animation.h"
#include <Vcl.ComCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmAnimate : public TForm
{
__published:	// IDE-managed Components
	TBitBtn *bOK;
	TBitBtn *bCancel;
	TLabel *lWarning;
	TPageControl *pcAnimation;
	TTabSheet *TabSheet1;
	TTabSheet *TabSheet2;
	TLabel *lVariableA;
	TLabel *lVariableB;
	TLabel *lVariableC;
	TLabel *Label1;
	TLabel *Label2;
	TLabel *Label3;
	TLabel *Label4;
	TLabel *Label5;
	TEdit *eDeltaA;
	TEdit *eDeltaB;
	TEdit *eDeltaC;
	TEdit *eSteps;
	TEdit *ePrefix;
	TCheckBox *cbAnimateParameters;
	TCheckBox *cbAnimateZoom;
	TEdit *eDeltaD;
	TCheckBox *cbIncludeA;
	TCheckBox *cbIncludeB;
	TCheckBox *cbIncludeC;
	TCheckBox *cbIncludeD;
	TCheckBox *cbIncludeE;
	TEdit *eDeltaE;
	TCheckBox *cbScrollPalette;
	TRadioButton *rbScrollPaletteLeft;
	TRadioButton *rbScrollPaletteRight;
	TEdit *eScrollPaletteAmount;
	TLabel *Label6;
	TEdit *eGridStepX;
	TLabel *Label7;
	TEdit *eStartX;
	TLabel *Label8;
	TEdit *eEndX;
	TLabel *Label9;
	TEdit *eStartY;
	TLabel *Label10;
	TEdit *eEndY;
	TLabel *Label11;
	TEdit *eGridStepY;
	TLabel *Label12;
	TEdit *ePrefixGrid;
	TLabel *lJuliaGridImageCount;
	TCheckBox *cbJuliaGridAddXY;
	TTabSheet *TabSheet3;
	TLabel *Label13;
	TEdit *eGridMStepX;
	TEdit *eGridMStepY;
	TLabel *Label14;
	TLabel *Label15;
	TEdit *eStartMX;
	TEdit *eEndMX;
	TLabel *Label16;
	TLabel *Label17;
	TLabel *Label18;
	TEdit *eEndMY;
	TEdit *eStartMY;
	TCheckBox *cbMandelbrotGridAddXY;
	TLabel *lMandelbrotGridImageCount;
	TEdit *ePrefixMGrid;
	TLabel *Label20;
	TCheckBox *cbSaveProjectFile;
	void __fastcall bOKClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall eDeltaAChange(TObject *Sender);
	void __fastcall eGridStepXExit(TObject *Sender);
	void __fastcall eGridMStepXExit(TObject *Sender);
private:

	long double ToDouble(const std::wstring, long double);

	int CountImagesJulia();
	int CountImagesMandelbrot();

public:

	Animation AnimationConfiguration;

	__fastcall TfrmAnimate(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmAnimate *frmAnimate;
//---------------------------------------------------------------------------
#endif
