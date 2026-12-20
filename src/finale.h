#include "rhythm.h"
#include "Coda.h"
void finale(double t){
 if(t<209.3)Flight::draw(t);
 else Coda::draw(t);
}
