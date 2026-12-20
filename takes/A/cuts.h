#include "rear.h"
#include "whorl.h"
#include "foam.h"
#include "surface.h"
#include "swimmer.h"
#include "spray.h"
#include "school.h"
const bool negative=getenv("METAMORPH_INK")!=nullptr;
#include "EarlyWhorl.h"
void draw(double t){
 clear(ink);
 if(t>8.91&&t<17.98){EarlyWhorl::drawEntry(t);return;}

 if(t<1.89)drop(t);
 Orbit o(t);
 V core=mix(V{823+37*sin(7*t)-75*S(.8,1.5,t),489-30*cos(5*t)-61*G(t,.81,.1)},o.kernel(),S(.98,1.72,t));
 Foam f(t);View v(t,o,f);
 backFilm(t,v.eye);
 Whorl spiral(t);spiral.pivot=mix(v.eye,spiral.pivot,S(10.34,11.08,t));spiral.paint();
 v.eye=mix(v.eye,spiral.pivot,S(9.94,10.265,t));
 if(t<6.51)o.currents(false);
 if(t<2.12)seed(core,13.8-4*S(.7,1.9,t)+1.6*impact(t));
 frontSkin(t,f,v);
 ripple(f,v);
 if(t<6.51)o.currents(true);
 rim(t,v);
 spindrift(t);
 if(t>=13.){
    double play=heldTime(t);
    Swimmer fish(play);
    v.eye=fish.eye;
    static const Jets trails;
    slipstream(t);school(t);trails.paint(t);streaks(fish);
    if(negative)fish.cutout();else fish.paint();
    depart(t);
 }
 if(t>=1.84)seed(v.eye,(10+2*impact(t))*S(1.84,2.17,t)*(1.-.23*S(16.33,17.46,t)));
}
