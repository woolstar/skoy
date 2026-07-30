//---------------------------------------------------------------------------

#ifndef StringColorGridH
#define StringColorGridH
//---------------------------------------------------------------------------
#include <SysUtils.hpp>
#include <Classes.hpp>
#include <Controls.hpp>
#include <Grids.hpp>
//---------------------------------------------------------------------------
class PACKAGE TStringColorGrid : public TStringGrid
{
private:
protected:
public:
	__fastcall TStringColorGrid(TComponent* Owner);
//	__fastcall virtual TStringColorGrid(Classes::TComponent* AOwner);

protected:
	class TCellColor : public TObject
	{
	public:
		TColor Color;
		TCellColor(): TObject() {};
		TCellColor(TColor color) {Color = color;};
		TCellColor(int color) {Color = (TColor)color;};

	};
	TColor __fastcall get_CellBGColor(int ACol, int ARow);
	TColor __fastcall set_CellBGColor(int ACol, int ARow, TColor color);
public:

	void __fastcall OurStringGridDrawCell(System::TObject* Sender, int ACol, int ARow,
										  const Types::TRect &Rect, TGridDrawState State);
	virtual void __fastcall BeforeDestruction();
	__property TColor CellBGColor[int ACol][int ARow] = {read = get_CellBGColor, write = set_CellBGColor};

__published:

};
//---------------------------------------------------------------------------
#endif
