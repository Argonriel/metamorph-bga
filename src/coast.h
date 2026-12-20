#include "starlight.h"
// In local coordinates y=waterline(x)+depth. Only the submerged part of a ripple can print.
struct Sea {
 double t,approach,plunge,x0,xs,h0,impact,rad;
 Sea(double v):t(v){
  approach=S(2,15.81,t);plunge=S(16.14,18.61,t);
  x0=872; xs=mill(t);
  h0=509.+29*sin(t*.52)+16*cos(t*.85)-1110*plunge;
  impact=G(t,15.984,.182);
  rad=31+9.8*approach+1.8*sin(t*1.21)+4.7*G(t,15.735,.18)-27*S(15.82,17.9,t);
 }
#include "sun.h"
 double freeLine(double x)const{
  double dx=x-x0;
  return h0+(1.-.67*S(12.81,15.71,t)+.91*plunge)*(31*sin(.0042*dx-.73*t)+13*cos(.009*dx+t*.72)+7*sin(.012*dx-.99*t))
    +.022*dx*sin(.53*t);
 }
 double split()const{
    return S(15.718,15.983,t)*S(16.658,16.161,t);
 }
 double front()const{
   double dt=max(0.,t-15.718);
   return 45.+117*dt+156*dt*dt;
 }
 double horizon(double x)const{
   double y=freeLine(x);
   if(t<15.66||t>=17.15)return y;
   double dx=x-x0;
   double a=abs(dx), f=front(), hollow=55.+.69*(f-45);
   // Weight of the disk presses a round cavity into the meniscus; expelled
   // water travels away in two high shoulders, then flows back under tension.
   double pocket=(90.+19*S(15.92,16.17,t))*S(15.703,15.99,t)*S(16.52,16.145,t);
   double edge=a/(hollow*.97);
   double wall=split()*(54+11*sin(.023*dx+.6));
   double lip=wall*G(a,f,24+.204*f);
   double counter=G(t,16.475,.149)*22.*G(a,0.,53.);
   return y+pocket*exp(-edge*edge*1.16)-lip-counter;
 }
 double rise(double x)const{
   double a=t-15.915;
   if(a<=0||a>2.56)return 0.;
   double d=abs(x-x0)-650*a-67;
   return 21*(1.-S(.28,2.56,a))*S(0.,.22,a)*(G(d,-88,75)-G(d,0,74));
 }
 double line(double x)const{return horizon(x)+rise(x);}
 V pos()const{
   double take=S(12.82,15.86,t);
   double y=221+13*cos(t*1.04)+20*sin(t*.77)+30*approach;
   double yy=mix(y,freeLine(xs)-84.,take);
   double descent=0.;
   if(t>14.62){
     const Mark<double> fall[]={{14.62,0.},{15.20,4.},{15.5,10.},{15.73,39.},{15.875,80.},{16.08,127.},{16.34,175.},{16.73,273.},{17.46,420.}};
     descent=track(t,fall);
   }
   return {xs,mix(yy+descent,494+31*sin(t*1.74),S(16.14,17.22,t))};
 }
 // Tapered sheets peel off the actual moving crest on each side.
 void throwLip(double sign)const{
   const double a=t-15.72;
   const double f=front();
   const double weight=S(0.,.205,a)*S(.886,.373,a);
   if(weight<.001)return;
   const double arc=weight*(.94+.09*sign);
   auto curve=[&](double u){
     double x=x0+sign*(f-34.+u*(62.+max(a,.0)*186.));
     double base=freeLine(x);
     double y=mix(line(x),base-arc*(78.+95.*u-51.*sq(u)+16*sign),S(.0,.72,u));
     return V{x,y+arc*56*u*u*u};
   };
   auto sweep=[&](double u){
     V p=curve(u);
     return V{p.x,mix(line(p.x)+11.,p.y,S(.04,.94,u))};
   };
   band(blue,curve,sweep,87);
   lens(cyan,curve,0.,1.,8.9*arc,1.09,71);
   lens(bone,[&](double u){return curve(u)+V{0,3.*arc};},.05,.773,4.2*arc,.79,60);
   lens(ink,sweep,.01,.96,4.1*weight,.88,62);
   for(int j=0;j<5;++j){
     double u=.25+.18*j;
     V p=curve(u);
     V v=(curve(u+.014)-curve(u-.01)).unit();
     pearl(p+V{sign*(12+7*j)*arc,(-18.-11*(j%3))*arc},v,arc*(2.5+1.69*sin(4.42*j)),2.06,j==2?bone:cyan);
   }
 }
 void sea(){
   if(t>18.62)return;
   // A stable skyline with shallow overlapping wavelets along it
   bank([&](double x){return line(x);},true);fill(ink);
   Lights::opening(t);
   save();bank([&](double x){return line(x)-.7;},false);clip();
   // Fill only through the bottom face, kept as a continuous moving sheet
   auto froth=[&](double x){return line(x)+22+23*sq(sin(.005*x+t*.57));};
   bank(froth,true);fill(blue);
   for(int j=0;j<8;j++){
    double u=ff(rnd(j+172)-t*(.052+rnd(j+71)*.066));
    double xmid=u*3300-850;
    auto f=[&](double v){double x=xmid+v*(206+242*rnd(j+3));return V{x,line(x)+5.2+5*cos(3*v+t+j)};};
    lens(j%4==1?bone:cyan,f,-1.,1.,4.+6*rnd(25+j),1.46,68);
   }
   for(int j=0;j<9;j++){
    double a=ff((j+.6)/9.+t*.027);
    double z=44+843*pow(a,1.77);
    double weight=taper(a,.59);
    auto p=[&](double x){return line(x)+z+(freeLine(x)-horizon(x))*S(43.,480.,z)*.88+(.4+a)*(32*sin(x*.0049-1.33*t+j)+17*sin(x*.0094+1.12*t+j*4.47)+47*vibration(x,j))-.61*a*rise(x);};
    auto f=[&](double x){return V{x,p(x)};};
    double w=(14+51*a)*weight*(1.-.83*G(t,16.66,.61))*(.54+.41*cos(t*.86+j));
    C c=j%3?blue:cyan;
    ribbon(c,p,[&](double x){return w*(.49+.51*cos(.0062*x+.73*t+2.2*j));},194);
    for(int i=0;i<4;i++){
     double u=ff(rnd(64*j+i)+t*.073*(i%2?1.:-1.));
     double x=u*3140-770;
     double l=68+weight*342*rnd(54+j*4+i);
     auto body=[&](double dx){return f(dx)+V{0,14+11*sin(t*.8+j*4.3)};};
     lens(j%3?cyan:blue,body,x-l,x+l,weight*(3+9*rnd(i+j))*(1-.93*G(t,16.66,.61)),.74+.51*rnd(i+43),55);
    }
   }
   pop();
   dorsal();
   if(t>15.719&&t<16.61){throwLip(-1.);throwLip(1.);}
   save();bank([&](double x){return line(x);},false);clip();
   gleam();
   // The expanding front is carried by the height field. The far rims are partly concealed.
   for(int i=0;i<4;i++){
    double dt=t-15.893-.165*i;if(dt<=0||dt>=2.57)continue;
    double u=dt/2.57;
    double R=778*dt/(1+.22*dt);
    double w=(i==0?11.7:7.2-.8*i)*S(.0,.095,dt)*S(2.57,.89,dt);
    auto p=[&](double q){
     double x=x0+R*cos(q);
     double d=24+R*(.25+.19*plunge)*sin(q);
     return V{x,line(x)+d+(.025*R)*sin(3*q+.9*t)*sin(q)};
    };
    if(i==0)lens(bone,p,.056,3.11,.76*w,1.,101);for(int j=0;j<3;j++){
     double q=.01+j*pi/3;
     lens((i+j)%3?cyan:bone,p,q,q+.99,w*(i==0?.0:j==1?1.:.72),.73+1.12*(j==1),46);
    }
    lens(cyan,p,pi+.09,2*pi-.09,.58*w,1.,74);
    lens(blue,[&](double q){return p(q)+V{0,2.24*w};},.18,3.08,1.43*w,1.,81);
   }
   pop();
 }
 double vibration(double x,int j)const{return sin(.005*x-.57*t+.84*j)*cos(.0034*x+.63*t+j*.3);}
 void contact(V p,double r){
   seed(p,r);
   if(t<15.704||t>17.32)return;
   // The narrow rim wraps around the lower edge of the sun; the centre of
   // the near rim dips out of frame as the lens follows it underwater.
   double e=S(15.711,15.884,t)*S(16.36,16.14,t);
   double R=r+6.+31*S(15.84,16.32,t);
   auto lip=[&](double u){
     double x=p.x+u*(R+13.+89*S(15.83,16.38,t));
     double y=p.y+r+2.-62*sq(u);
     return V{x,mix(y,line(x)+12.,S(.22,.95,abs(u)))};
   };
   lens(blue,lip,-1.,1.,e*11.2,.92,117);
   lens(cyan,lip,-.94,.92,e*5.9,.84,91);
   lens(bone,lip,-.48,.31,e*2.9,1.14,51);
   if(e>.03){
     for(double sign:{-1.,1.}){
       auto wick=[&](double u){
         double a=1.47*u;
         V q=p+V{sign*(r+5)*sin(a),(r+5)*cos(a)};
         double x=q.x+sign*(u*u*u)*(front()-r+7.);
         return V{x,mix(q.y,line(x)+9,S(.45,1.,u))};
       };
       double peel=S(16.31,16.056,t);
       lens(cyan,wick,.0,.98,5.*e*peel,.76,69);
       lens(bone,wick,.31,.91,2.25*e*peel,1.22,55);
     }
   }
   for(int i=0;i<44;i++){
     double u=(t-15.778-.15*rnd(3+i))/(.43+.703*rnd(i+34));if(u<=0||u>=1)continue;
     double side=i%2?1.:-1.;
     double vx=side*(105+292*rnd(i+47));
     double vy=58+146*sq(rnd(i+83));
     V q={x0+side*43+vx*u,freeLine(x0)-18-4*vy*u*(1-u)+47*u};
     double visible=S(13,-17,q.y-line(q.x));
     pearl(q,{vx,-4*vy*(1.-2*u)+47},visible*taper(u,.61)*(2.6+5.3*rnd(i+123)),1.33+2.27*(1.-u),i%7==2?bone:i%3?cyan:blue);
   }
 }
};
