object HowToUseForm: THowToUseForm
  Left = 0
  Top = 0
  Caption = 'How To Use TiBL'
  ClientHeight = 523
  ClientWidth = 776
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -13
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 120
  TextHeight = 16
  object RichEdit1: TRichEdit
    Left = 8
    Top = 0
    Width = 760
    Height = 515
    HideScrollBars = False
    Lines.Strings = (
      'HOW TO USE THE TI BOOT LOADER'
      ''
      'INTRODUCTION'
      
        'Texas Instruments (TI) TMS320LF240X Series Digital Signal Proces' +
        'sors have a pre-programmed '#8220'Boot Loader'#8221'. This is a block '
      
        'of program-space code that is switched in to program space if th' +
        'e chip'#8217's '#8220'BOOT'#8221' pin is grounded, and power is cycled.'
      ''
      
        'This boot loader can communicate through either the serial port,' +
        ' or the SPI port. We use the serial port.'
      ''
      'HOW TO USE'
      
        '1/ Place a '#8220'boot'#8221' 0.1 inch jumper-shunt on the boot jumper pins ' +
        '(or as otherwise provided for the product).'
      
        '2/ Connect a serial cable to the respective microprocessor. For ' +
        'multiple DSP systems, there may be several location where this '
      'cable can be connected.'
      
        '3/ Start the program. If not previously set up, do setup as desc' +
        'ribed in the following section.'
      
        '4/ Click the '#8220'Program Master'#8221' or '#8220'Program Slave'#8221' button to choos' +
        'e either Master or Slave upload code.'
      ''
      'SETUP'
      
        '1/ From the File menu, choose the master and slave hex file loca' +
        'tions'
      
        '2/ From the Comm menu, choose the serial port that the DSP is co' +
        'nnected to.'
      
        '3/ The Configure menu gives choices for Brief or Normal view, an' +
        'd the option to beep (once on success, three times on error).'
      
        '4/ The receive timeout delay "RxDelay: can be set under the Comm' +
        ' menu if a particularlyslow computer is used. The normal '
      'value is 100ms.'
      ''
      
        'Once set, the program remembers the last settings used. Setup op' +
        'tions are saved in a file called '#8220'TiBL.INI'#8221' which is in the '
      'program directory. '
      ''
      'THREE OPERATING PHASES'
      ''
      'The TI Boot Loader (TIBL) works in three phases:'
      ''
      
        '1/ Baud rate determination. As the clock frequency of a product ' +
        'may not be known, the boot loader first does a baud rate '
      
        'search. The chip listens for '#8220'CR'#8221' characters over a range of bau' +
        'd rates. When a '#8220'CR'#8221' is received, it sends an acknowledge '
      'character back, and the PC program moves on to the next step.'
      ''
      
        'During this first stage, the top progress bar is yellow until a ' +
        'baud rate match is detected.'
      
        'The first stage times out in about 30 seconds if a match is not ' +
        'found.'
      ''
      '2/ Load Kernel & Clear, Erase and Programming Algorithms'
      
        'In the second stage, the PC program transmits code for an operat' +
        'ing kernel, then uploads and runs Clear, Erase and '
      'Programming algorithms, in sequence.'
      ''
      
        'These algorithms are loaded and then run from Dual Access RAM me' +
        'mory (DARAM). DARAM can act as both data storage and '
      'program memory.'
      ''
      
        'During this second stage, the bottom progress bar is pink, and m' +
        'oves with each completed step.'
      ''
      '3/ Program'
      
        'In this stage, the application program code is transmitted from ' +
        'the PC to the DSP chip and stored in program FLASH memory.'
      ''
      'During this phase, the bottom progress bar changes to yellow.'
      
        'Successful programming is shown by both progress bars at complet' +
        'ion, and by a single beep (if this configuration option is set).'
      ''
      ''
      ''
      ''
      ''
      ''
      ''
      ''
      '')
    ScrollBars = ssVertical
    TabOrder = 0
  end
end
