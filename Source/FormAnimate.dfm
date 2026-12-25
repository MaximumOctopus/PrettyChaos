object frmAnimate: TfrmAnimate
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = 'Animate'
  ClientHeight = 508
  ClientWidth = 444
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poMainFormCenter
  OnShow = FormShow
  TextHeight = 15
  object lWarning: TLabel
    Left = 8
    Top = 482
    Width = 231
    Height = 15
    Caption = 'Error with settings or no animate source set!'
    Color = clBtnFace
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clMaroon
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentColor = False
    ParentFont = False
    Visible = False
  end
  object bOK: TBitBtn
    Left = 280
    Top = 478
    Width = 75
    Height = 25
    Caption = 'OK'
    TabOrder = 0
    OnClick = bOKClick
  end
  object bCancel: TBitBtn
    Left = 361
    Top = 478
    Width = 75
    Height = 25
    Caption = 'Cancel'
    ModalResult = 2
    TabOrder = 1
  end
  object pcAnimation: TPageControl
    Left = 8
    Top = 8
    Width = 428
    Height = 409
    ActivePage = TabSheet1
    TabOrder = 2
    object TabSheet1: TTabSheet
      Caption = 'Linear'
      object lVariableA: TLabel
        Left = 16
        Top = 95
        Width = 65
        Height = 15
        Caption = 'Parameter A'
      end
      object lVariableB: TLabel
        Left = 16
        Top = 124
        Width = 64
        Height = 15
        Caption = 'Parameter B'
      end
      object lVariableC: TLabel
        Left = 16
        Top = 153
        Width = 65
        Height = 15
        Caption = 'Parameter C'
      end
      object Label1: TLabel
        Left = 16
        Top = 24
        Width = 28
        Height = 15
        Caption = 'Steps'
      end
      object Label2: TLabel
        Left = 16
        Top = 352
        Width = 66
        Height = 15
        Caption = 'Image Prefix'
      end
      object Label3: TLabel
        Left = 104
        Top = 71
        Width = 59
        Height = 15
        Caption = 'delta / step'
      end
      object Label4: TLabel
        Left = 16
        Top = 182
        Width = 65
        Height = 15
        Caption = 'Parameter D'
      end
      object Label5: TLabel
        Left = 16
        Top = 211
        Width = 63
        Height = 15
        Caption = 'Parameter E'
      end
      object eDeltaA: TEdit
        Left = 104
        Top = 92
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 0
        Text = '0'
        OnChange = eDeltaAChange
      end
      object eDeltaB: TEdit
        Left = 104
        Top = 121
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 1
        Text = '0'
        OnChange = eDeltaAChange
      end
      object eDeltaC: TEdit
        Left = 104
        Top = 150
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 2
        Text = '0'
        OnChange = eDeltaAChange
      end
      object eSteps: TEdit
        Left = 104
        Top = 21
        Width = 41
        Height = 23
        Alignment = taRightJustify
        NumbersOnly = True
        TabOrder = 3
        Text = '10'
      end
      object ePrefix: TEdit
        Left = 104
        Top = 349
        Width = 281
        Height = 23
        TabOrder = 4
        Text = '$yyyy$mm$dd_$Th$Tm$Ts_'
      end
      object cbAnimateParameters: TCheckBox
        Left = 248
        Top = 24
        Width = 145
        Height = 17
        Caption = 'Animate  parameters'
        TabOrder = 5
      end
      object cbAnimateZoom: TCheckBox
        Left = 248
        Top = 47
        Width = 145
        Height = 17
        Caption = 'Animate  zoom'
        TabOrder = 6
      end
      object eDeltaD: TEdit
        Left = 104
        Top = 179
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 7
        Text = '0'
        OnChange = eDeltaAChange
      end
      object cbIncludeA: TCheckBox
        Left = 190
        Top = 95
        Width = 123
        Height = 17
        Caption = 'include in filename'
        TabOrder = 8
      end
      object cbIncludeB: TCheckBox
        Left = 190
        Top = 124
        Width = 123
        Height = 17
        Caption = 'include in filename'
        TabOrder = 9
      end
      object cbIncludeC: TCheckBox
        Left = 190
        Top = 153
        Width = 123
        Height = 17
        Caption = 'include in filename'
        TabOrder = 10
      end
      object cbIncludeD: TCheckBox
        Left = 190
        Top = 182
        Width = 123
        Height = 17
        Caption = 'include in filename'
        TabOrder = 11
      end
      object cbIncludeE: TCheckBox
        Left = 190
        Top = 211
        Width = 123
        Height = 17
        Caption = 'include in filename'
        TabOrder = 12
      end
      object eDeltaE: TEdit
        Left = 104
        Top = 208
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 13
        Text = '0'
        OnChange = eDeltaAChange
      end
      object cbScrollPalette: TCheckBox
        Left = 16
        Top = 256
        Width = 97
        Height = 17
        Caption = 'Scroll palette'
        TabOrder = 14
      end
      object rbScrollPaletteLeft: TRadioButton
        Left = 134
        Top = 256
        Width = 113
        Height = 17
        Caption = 'Left'
        Checked = True
        TabOrder = 15
        TabStop = True
      end
      object rbScrollPaletteRight: TRadioButton
        Left = 134
        Top = 279
        Width = 113
        Height = 17
        Caption = 'Right'
        TabOrder = 16
      end
      object eScrollPaletteAmount: TEdit
        Left = 198
        Top = 264
        Width = 49
        Height = 23
        Alignment = taRightJustify
        TabOrder = 17
        Text = '1'
      end
    end
    object TabSheet2: TTabSheet
      Caption = 'Julia Grid'
      ImageIndex = 1
      object Label6: TLabel
        Left = 16
        Top = 24
        Width = 33
        Height = 15
        Caption = 'Step X'
      end
      object Label7: TLabel
        Left = 16
        Top = 95
        Width = 34
        Height = 15
        Caption = 'Start X'
      end
      object Label8: TLabel
        Left = 16
        Top = 124
        Width = 30
        Height = 15
        Caption = 'End X'
      end
      object Label9: TLabel
        Left = 16
        Top = 153
        Width = 34
        Height = 15
        Caption = 'Start Y'
      end
      object Label10: TLabel
        Left = 16
        Top = 182
        Width = 30
        Height = 15
        Caption = 'End Y'
      end
      object Label11: TLabel
        Left = 16
        Top = 53
        Width = 33
        Height = 15
        Caption = 'Step Y'
      end
      object Label12: TLabel
        Left = 16
        Top = 352
        Width = 66
        Height = 15
        Caption = 'Image Prefix'
      end
      object lJuliaGridImageCount: TLabel
        Left = 104
        Top = 272
        Width = 6
        Height = 15
        Caption = '..'
      end
      object eGridStepX: TEdit
        Left = 104
        Top = 21
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 0
        Text = '0.1'
        OnExit = eGridStepXExit
      end
      object eStartX: TEdit
        Left = 104
        Top = 92
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 1
        Text = '-1'
        OnChange = eDeltaAChange
        OnExit = eGridStepXExit
      end
      object eEndX: TEdit
        Left = 104
        Top = 121
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 2
        Text = '1'
        OnChange = eDeltaAChange
        OnExit = eGridStepXExit
      end
      object eStartY: TEdit
        Left = 104
        Top = 150
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 3
        Text = '-1'
        OnChange = eDeltaAChange
        OnExit = eGridStepXExit
      end
      object eEndY: TEdit
        Left = 104
        Top = 179
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 4
        Text = '1'
        OnChange = eDeltaAChange
        OnExit = eGridStepXExit
      end
      object eGridStepY: TEdit
        Left = 104
        Top = 50
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 5
        Text = '0.1'
        OnExit = eGridStepXExit
      end
      object ePrefixGrid: TEdit
        Left = 104
        Top = 349
        Width = 281
        Height = 23
        TabOrder = 6
        Text = '$yyyy$mm$dd_$Th$Tm$Ts_'
      end
      object cbJuliaGridAddXY: TCheckBox
        Left = 104
        Top = 225
        Width = 145
        Height = 17
        Caption = 'Add x,y to file name'
        TabOrder = 7
      end
    end
    object TabSheet3: TTabSheet
      Caption = 'Mandelbrot Grid'
      ImageIndex = 2
      object Label13: TLabel
        Left = 16
        Top = 24
        Width = 33
        Height = 15
        Caption = 'Step X'
      end
      object Label14: TLabel
        Left = 16
        Top = 53
        Width = 33
        Height = 15
        Caption = 'Step Y'
      end
      object Label15: TLabel
        Left = 16
        Top = 95
        Width = 34
        Height = 15
        Caption = 'Start X'
      end
      object Label16: TLabel
        Left = 16
        Top = 124
        Width = 30
        Height = 15
        Caption = 'End X'
      end
      object Label17: TLabel
        Left = 16
        Top = 153
        Width = 34
        Height = 15
        Caption = 'Start Y'
      end
      object Label18: TLabel
        Left = 16
        Top = 182
        Width = 30
        Height = 15
        Caption = 'End Y'
      end
      object lMandelbrotGridImageCount: TLabel
        Left = 104
        Top = 272
        Width = 6
        Height = 15
        Caption = '..'
      end
      object Label20: TLabel
        Left = 16
        Top = 352
        Width = 66
        Height = 15
        Caption = 'Image Prefix'
      end
      object eGridMStepX: TEdit
        Left = 104
        Top = 21
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 0
        Text = '0.1'
        OnExit = eGridMStepXExit
      end
      object eGridMStepY: TEdit
        Left = 104
        Top = 50
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 1
        Text = '0.1'
        OnExit = eGridMStepXExit
      end
      object eStartMX: TEdit
        Left = 104
        Top = 92
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 2
        Text = '-1'
        OnChange = eDeltaAChange
        OnExit = eGridMStepXExit
      end
      object eEndMX: TEdit
        Left = 104
        Top = 121
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 3
        Text = '1'
        OnChange = eDeltaAChange
        OnExit = eGridMStepXExit
      end
      object eEndMY: TEdit
        Left = 104
        Top = 179
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 4
        Text = '1'
        OnChange = eDeltaAChange
        OnExit = eGridMStepXExit
      end
      object eStartMY: TEdit
        Left = 104
        Top = 150
        Width = 80
        Height = 23
        Alignment = taRightJustify
        TabOrder = 5
        Text = '-1'
        OnChange = eDeltaAChange
        OnExit = eGridMStepXExit
      end
      object cbMandelbrotGridAddXY: TCheckBox
        Left = 104
        Top = 225
        Width = 145
        Height = 17
        Caption = 'Add x,y to file name'
        TabOrder = 6
      end
      object ePrefixMGrid: TEdit
        Left = 104
        Top = 349
        Width = 281
        Height = 23
        TabOrder = 7
        Text = '$yyyy$mm$dd_$Th$Tm$Ts_'
      end
    end
  end
  object cbSaveProjectFile: TCheckBox
    Left = 28
    Top = 440
    Width = 117
    Height = 17
    Caption = 'Save Project File'
    TabOrder = 3
  end
end
