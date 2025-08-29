#include "Colors.h"
using namespace std;

const Color grey = { 30,35,45,255 };
const Color green = { 50,240,25,255 };
const Color red = { 235,20,20,255 };
const Color orange = { 230,120,20,255 };
const Color yellow = { 240,235,5,255 };
const Color purple = { 170,0,250,255 };
const Color cyan = { 30,205,210,255 };
const Color blue = { 15,70,220,255 };

vector<Color>CellColors()
{
	return { grey,green,red,yellow,purple,cyan,blue };
}
