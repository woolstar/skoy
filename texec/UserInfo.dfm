object frmUserInfo: TfrmUserInfo
  Left = 0
  Top = 0
  Caption = 'User Information and DUT Serial Number'
  ClientHeight = 113
  ClientWidth = 309
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poOwnerFormCenter
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 24
    Top = 16
    Width = 83
    Height = 13
    Caption = 'Verify User Name'
  end
  object edtUserName: TEdit
    Left = 28
    Top = 35
    Width = 273
    Height = 21
    TabOrder = 0
    Text = 'SWWP'
  end
  object btnOK: TButton
    Left = 136
    Top = 66
    Width = 73
    Height = 33
    Caption = 'OK'
    Default = True
    TabOrder = 1
    OnClick = btnOKClick
  end
  object btnCancel: TButton
    Left = 224
    Top = 66
    Width = 73
    Height = 33
    Caption = 'Cancel'
    TabOrder = 2
    OnClick = btnCancelClick
  end
end
