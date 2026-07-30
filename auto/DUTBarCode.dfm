object frmDUTSerial: TfrmDUTSerial
  Left = 0
  Top = 0
  Caption = 'DUT Serial Number'
  ClientHeight = 81
  ClientWidth = 285
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poOwnerFormCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label2: TLabel
    Left = 24
    Top = 13
    Width = 89
    Height = 13
    Caption = 'DUT Serial Number'
  end
  object btnCancel: TButton
    Left = 204
    Top = 26
    Width = 73
    Height = 33
    Caption = 'Cancel'
    TabOrder = 0
    OnClick = btnCancelClick
  end
  object medtSerialNumber: TMaskEdit
    Left = 24
    Top = 32
    Width = 86
    Height = 21
    EditMask = '000000000000;1;_'
    MaxLength = 12
    TabOrder = 1
    Text = '760137080000'
    OnChange = medtSerialNumberChange
  end
  object btnOK: TButton
    Left = 140
    Top = 26
    Width = 50
    Height = 33
    Caption = 'OK'
    Default = True
    TabOrder = 2
    OnClick = btnOKClick
  end
end
