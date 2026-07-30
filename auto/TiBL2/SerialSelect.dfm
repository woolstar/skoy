object PortSelectForm: TPortSelectForm
  Left = 0
  Top = 0
  Width = 311
  Height = 158
  AutoScroll = True
  Caption = 'Select Serial Port'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -13
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 120
  TextHeight = 16
  object RadioGroup1: TRadioGroup
    Left = 64
    Top = 8
    Width = 105
    Height = 100
    Items.Strings = (
      'COM 1'
      'COM 2')
    TabOrder = 0
  end
  object btOK: TButton
    Left = 192
    Top = 24
    Width = 89
    Height = 73
    Caption = 'OK'
    TabOrder = 1
    OnClick = btOKClick
  end
end
