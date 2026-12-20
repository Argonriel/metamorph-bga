#include "rhythm.h"
#include "Prism.h"
#include "Breakers.h"
#include "Daybreak.h"
void passage(double t){
 if(t<99.64)Shoals::draw(t);
 else if(t<115.20)Breakers::paint(t);
 else Prism::draw(t);
}
