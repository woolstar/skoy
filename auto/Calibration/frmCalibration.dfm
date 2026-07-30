object frmCalibrate: TfrmCalibrate
  Left = 0
  Top = 0
  Caption = 'Calibration'
  ClientHeight = 728
  ClientWidth = 652
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -14
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 120
  TextHeight = 17
  object Label1: TLabel
    Left = 21
    Top = 659
    Width = 153
    Height = 17
    Caption = 'Calibration Parameter ID:'
    Visible = False
  end
  object Label2: TLabel
    Left = 239
    Top = 659
    Width = 94
    Height = 17
    Caption = 'Measured Value'
    Visible = False
  end
  object Memo1: TMemo
    Left = 21
    Top = 10
    Width = 608
    Height = 640
    TabOrder = 0
  end
  object edtCalID: TEdit
    Left = 21
    Top = 685
    Width = 210
    Height = 25
    TabOrder = 1
    Text = 'Vln'
    Visible = False
  end
  object Button1: TButton
    Left = 492
    Top = 677
    Width = 137
    Height = 44
    Caption = 'Calibrate'
    TabOrder = 2
    Visible = False
    OnClick = Button1Click
  end
  object edtMeasured: TEdit
    Left = 239
    Top = 685
    Width = 211
    Height = 25
    TabOrder = 3
    Text = '120'
    Visible = False
  end
end
