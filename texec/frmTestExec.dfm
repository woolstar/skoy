object frmTestExecutive: TfrmTestExecutive
  Left = 0
  Top = 0
  Caption = 'Test Executive'
  ClientHeight = 528
  ClientWidth = 1016
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  Menu = MainMenu1
  OldCreateOrder = False
  Position = poDesigned
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object lblTestList: TLabel
    Left = 8
    Top = 8
    Width = 97
    Height = 24
    Caption = 'List of Tests'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -19
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
  end
  object Label2: TLabel
    Left = 367
    Top = 8
    Width = 91
    Height = 24
    Caption = 'Test Status'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -19
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
  end
  object shpExecStatus: TShape
    Left = 280
    Top = 432
    Width = 129
    Height = 41
  end
  object lblExecStatus: TLabel
    Left = 280
    Top = 439
    Width = 129
    Height = 24
    Alignment = taCenter
    AutoSize = False
    Caption = 'IDLE'
    Color = clBtnFace
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -19
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentColor = False
    ParentFont = False
    Transparent = True
  end
  object lblUser: TLabel
    Left = 616
    Top = 8
    Width = 129
    Height = 24
    AutoSize = False
    Color = clBtnFace
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -19
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentColor = False
    ParentFont = False
    Transparent = True
  end
  object lblDUTSN: TLabel
    Left = 800
    Top = 8
    Width = 185
    Height = 24
    AutoSize = False
    Color = clBtnFace
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -19
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentColor = False
    ParentFont = False
    Transparent = True
  end
  object Label5: TLabel
    Left = 568
    Top = 8
    Width = 49
    Height = 24
    AutoSize = False
    Caption = 'User:'
    Color = clBtnFace
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -19
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentColor = False
    ParentFont = False
    Transparent = True
  end
  object Label6: TLabel
    Left = 760
    Top = 8
    Width = 49
    Height = 24
    AutoSize = False
    Caption = 'S/N:'
    Color = clBtnFace
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -19
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentColor = False
    ParentFont = False
    Transparent = True
  end
  object Label3: TLabel
    Left = 440
    Top = 437
    Width = 53
    Height = 24
    Caption = 'Detail'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -19
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
    Visible = False
  end
  object lblStatus: TLabel
    Left = 664
    Top = 432
    Width = 97
    Height = 41
    Alignment = taCenter
    AutoSize = False
    Layout = tlCenter
    WordWrap = True
  end
  object btnRun: TButton
    Left = 8
    Top = 432
    Width = 113
    Height = 41
    Caption = '&Run Test'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 0
    OnClick = btnRunClick
  end
  object memoStatus: TMemo
    Left = 351
    Top = 38
    Width = 660
    Height = 376
    ScrollBars = ssVertical
    TabOrder = 1
  end
  object btnAbort: TButton
    Left = 144
    Top = 432
    Width = 121
    Height = 41
    Caption = '&Abort'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 2
    OnClick = btnAbortClick
  end
  object strgrdTestList: TStringColorGrid
    Left = 8
    Top = 38
    Width = 337
    Height = 378
    ColCount = 4
    DefaultDrawing = False
    FixedCols = 0
    ScrollBars = ssVertical
    TabOrder = 3
    OnDblClick = strgrdTestListDblClick
    ColWidths = (
      38
      35
      204
      53)
  end
  object btnBootLoad: TButton
    Left = 8
    Top = 479
    Width = 113
    Height = 41
    Caption = '&Boot Loaders'
    Enabled = False
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 4
    Visible = False
    OnClick = btnBootLoaderClick
  end
  object btnClearStatus: TButton
    Left = 528
    Top = 432
    Width = 113
    Height = 41
    Caption = '&Clear Status'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 5
    OnClick = btnClearStatusClick
  end
  object btnPrintForm: TButton
    Left = 895
    Top = 432
    Width = 113
    Height = 41
    Caption = '&Print Form'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 6
    OnClick = btnPrintFormClick
  end
  object btnPrintValues: TButton
    Left = 776
    Top = 432
    Width = 113
    Height = 41
    Caption = 'Print &Values'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 7
    OnClick = btnPrintValuesClick
  end
  object MainMenu1: TMainMenu
    Left = 168
    object Exit: TMenuItem
      Caption = '&File'
      object N3: TMenuItem
        Caption = '-'
      end
      object E1: TMenuItem
        Caption = '&Exit'
        OnClick = ExitClick
      end
    end
    object Edit2: TMenuItem
      Caption = '&Edit'
      Visible = False
    end
    object Control1: TMenuItem
      Caption = '&Control'
      object InvertSkipRunStatus1: TMenuItem
        Caption = '&Invert Skip / Run'
        OnClick = InvertSkipRunStatus1Click
      end
      object SetAllTeststoRun1: TMenuItem
        Caption = 'Set All Tests to &Run'
        OnClick = SetAllTeststoRun1Click
      end
      object SetAllTeststoSkip1: TMenuItem
        Caption = 'Set All Tests to &Skip'
        OnClick = SetAllTeststoSkip1Click
      end
      object N1: TMenuItem
        Caption = '-'
      end
      object AllowSkiponDoubleClick1: TMenuItem
        Caption = '&Allow Skip on Double Click'
        Checked = True
        OnClick = AllowSkiponDoubleClick1Click
      end
      object N2: TMenuItem
        Caption = '-'
      end
      object SingleStepTestSteps1: TMenuItem
        Caption = '&Single Step Test Steps'
        OnClick = SingleStepTestSteps1Click
      end
    end
    object Help1: TMenuItem
      Caption = '&Help'
      object About1: TMenuItem
        Caption = '&About'
        OnClick = About1Click
      end
    end
  end
end
