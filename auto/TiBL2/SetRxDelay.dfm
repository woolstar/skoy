object RxDelayForm: TRxDelayForm
  Left = 0
  Top = 0
  Caption = 'Set RxDelay'
  ClientHeight = 109
  ClientWidth = 232
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -10
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 12
  object Label1: TLabel
    Left = 17
    Top = 32
    Width = 46
    Height = 13
    Caption = 'Rxdelay'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object Label2: TLabel
    Left = 186
    Top = 32
    Width = 17
    Height = 13
    Caption = 'ms'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object bxRxDelay: TEdit
    Left = 60
    Top = 30
    Width = 115
    Height = 20
    TabOrder = 0
  end
  object Button1: TButton
    Left = 60
    Top = 72
    Width = 115
    Height = 19
    Caption = 'Set Rx Delay'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 1
    OnClick = Button1Click
  end
end
