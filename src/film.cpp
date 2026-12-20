static int version=2;
#include "shared.h"
#include "coast.h"
#include "deep.h"
#include "chords.h"
#include "whale.h"
#include "after.h"
#include "study.h"
#include "pair.h"
static const string bubbles=getenv("BUBBLES")?getenv("BUBBLES"):"";
#include "passage.h"
#include "alive.h"
#include "accent.h"
#include "finale.h"

// Absolute seconds on the uncut 48 kHz recording.
void sequence(double t,bool locked){
 if(t>=192.000){finale(t);return;}
 if(t>=170.400){accent(t);return;}
 if(t>=133.550){alive(t);return;}
 if(t>=95.900){passage(t);return;}
 if(bubbles=="pair"){pairStudy(t);return;}
 if(bubbles=="grid"){four(t);return;}
 foamStyle=bubbles.size()==1&&bubbles[0]>='A'&&bubbles[0]<='D'?bubbles[0]-'A'+1:0;
 clear(ink);
 if(t>=57.59)after(t);
 if(t>=58.38)return;
 save();if(!locked)Camera(t).use();
 if(t<35.91)Deep(t).paint();
 else {
  Chords water(t);
  if(t>=57.59){water.ligament();seed(wakeAnchor,16.7);}
  else{
   water.flow();
   for(auto b:water.beat)water.attack(b);
   if(Deep::tapped())water.chime();
   V p=water.core;
   double r=16.75+4.12*water.flick*water.show+6.69*G(t,56.401,.076);
   seed(p,r);
  }
 }
 pop();
}
#include "run.h"
