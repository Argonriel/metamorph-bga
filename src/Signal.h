#pragma once
extern "C" void cairo_set_fill_rule(Context*,int);
namespace Signal {
using namespace Sync;
void voice(double t){
 clear(ink);
 V c=MID;
 double inhale=S(172.14,172.77,t);
 int j=0;
 for(double at:{170.442,170.654,171.552,171.767,172.009,172.195,172.321}){
   double u=(t-at)/(j<2?.98:.79);
   int k=j++;
   if(u<=0||u>1)continue;
   double a=S(0.,.11,u)*S(1.,.23,u)*(1-inhale);
   double h=16+(k>4?461:k>1?247:174)*(1.-sq(1-u));
   double b=(k%2?1.06:1.71)-1.17*inhale;
   for(int i=0;i<3;i++){
     double arg=i*2.094+.88*k-.93*u;
     rippleArc(c,h*b,h*(.59+.4*u),.37*sin(k*2.1),arg,1.73,(k%2==1?1.4:3.36)*a,i==0&&k<2?bone:i==1?blue:cyan);
   }
 }
 if(t>172.09){
   for(int i=0;i<37;i++){
     int j=i*31;
     double u=S(172.09+.39*rnd(j),172.695+.088*rnd(j+7),t);
     if(u<=0||u>=1)continue;
     double a=i*2.39996+u*(i%3?1.55:-1.19);
     double r=(119+rnd(i*526+21)*606)*(1.-pow(u,1.52));
     V q=c+unit(a)*r;
     double w=(5.3+29*sq(rnd(j+6)))*taper(u,.69);
     arclet(q,w,w,a,.015,tau*.541,w*.14,i%3?cyan:bone);
     arclet(q,w,w,a,3.1,3.08,w*.19,blue);
     pearl(q+unit(a)*(2*w),unit(-.47+a)*(-1),w*.18,1.7,cyan);
   }
 }
 double r=17.+hit(t,170.485,.22)*3.55+hit(t,171.576,.23)*5.19+hit(t,172.221,.17)*4.+11*S(172.31,172.59,t)-19*S(172.62,172.787,t);
 seed(c,r);
}
struct Rotor {
 double t,d,in,turning,strobe,flare,focus,exit,arrive,ghost,flash;
 V pivot;
 Accent m;
 Rotor(double T):t(T),d(t-172.8),m(t,172.8){
    in=S(172.79,173.12,t);exit=S(190.35,191.473,t);
    flare=hit(t,172.822,.401,.038)+hit(t,177.60,.48,.13)+hit(t,182.407,.33,.107)+hit(t,187.2,.322,.081);
    strobe=0;flash=0;
    for(double mark:{191.48,191.58,191.7,191.85}){
       strobe+=S(mark-.013,mark+.037,t);flash+=hit(t,mark,.062,.011);
    }
    ghost=G(t,189.52,.62);
    static constexpr Mark<V> focusPath[]={
      {172.8,MID},{173.54,{701,401}},{174.32,{521,511}},{175.15,{893,376}},
      {175.83,{1114,399}},{176.82,{799,514}},{177.6,{670,339}},{178.65,{462,450}},
      {179.38,{760,461}},{180.12,{1112,574}},{181.01,{942,326}},{182.42,{624,448}},
      {183.84,{481,591}},{184.83,{922,347}},{185.93,{1148,402}},{187.19,{807,462}},
      {188.33,{729,309}},{189.38,{943,460}},{190.33,{768,593}},{191.36,MID},{192.,MID}};
    pivot=track(t,focusPath)+unit(t*2.818)*((m.kick*26.+11*m.snap)*in*(1-exit));
    turning=.53*d+.418*m.travel+.24*sin(2.32*d)+1.62*S(175.9,177.6,t)-1.38*S(189.71,190.91,t);
    focus=S(176.57,177.68,t)*S(187.68,186.56,t);
    arrive=S(181.4,184.3,t);
 }
 void rays()const{
   // A partial set of pressurised fractures follows each backbeat.
   double a=m.sAge/1.04;if(a>1||a<0)return;
   double k=m.snares*187;
   for(int i=0;i<33;i++){
     int key=i*43+int(k);
     double az=rnd(key+1)*tau+a*(.11+.5*rnd(key+6));
     double r=(188+305*rnd(key+7))+(332+363*rnd(key+2))*(1.-sq(1.-a));
     double len=34+249*sq(rnd(key+4)),w=taper(a,.72)*(1.8+6.3*rnd(key+8));
     auto F=[&](double u){return pivot+unit(az+.062*u)*(r-len*u);};
     C c=i%8==0?bone:i%2?blue:cyan;
     lens(c,F,0.,1.,w,1.53,16);pearl(F(-.19),unit(az+.14),w*1.21,1.63,c);
   }
 }
 // A wing of a radiolarian. Its veins, cutouts and spine are all deformed
 // in material coordinates of the blade itself.
 void wing(int j,int count,double az,double R,double phase,bool back)const{
   double q=j*tau/count;
   double n=rnd(103*j+42);
   double breath=.13*cos(q*3-2.86*d)+.11*sin(q*2+d*2.06);
   double r0=(.183+.066*m.snap+.036*cos(q*3-d*1.36))*R;
   double len=R*(.72+.187*n+breath+.078*m.fast*sin(q*3+.83));
   double widen=(.84+.126*sin(phase+q*2.)+.11*m.kick)*pi/count;
   double bow=.53+.256*cos(d*1.54+.61)+.09*sin(3*q+phase);
   double flick=.19*sin(phase+5*q)+.15*m.snap;
   if(back)bow=-.69*bow;
   double hand=(back?-1.:1.);
   double shatter=arrive*(1.-exit*.81);
   double scatter=(.62+1.08*sq(sin(q*3.+d*1.72)))*shatter;
   double hinge=hand*scatter*(.63+.48*m.snap+.43*sin(q*2.+d*1.57));
   V offset=unit(az+q)*R*(.08+.36*scatter)*shatter;
   V foot=unit(az+q)*r0;
   widen*=1.-.51*shatter;
   bow+=hand*shatter*.38;
   auto F=[&](double u,double v){
     double b=pow(max(.000001,1.-u),.51);
     double w=widen*(1.44-.347*u)*b;
     double skew=.08*sin(phase+q*3.2+u*3.)*taper(u);
     double theta=az+q+u*(bow+flick*(1.-u))+.09*sin(4.01*u-2.9*d+q)*u+skew;
     V node=unit(theta+w*v)*(r0+u*(len-r0));return pivot+offset+foot+(node-foot).rot(hinge);
   };
   auto outline=[&](){
     M(F(.01,-.71));
     for(int i=1;i<=53;i++){
        double u=i/53.;L(F(u,-.73-.134*sin(pi*u)));
     }
     L(F(1.215+.082*sin(q+1.64*d)+.14*m.snap,0.));
     for(int i=53;i>=0;i--){
       double u=i/53.;L(F(u,.78-.17*sin(tau*u+q+d)));
     }
     B(F(.067,.61),F(.134,-.42),F(.01,-.71));closep();
   };
   auto window=[&](double a,double b,double mid,double w,double shift){
     M(F(a,mid-shift));
     auto point=[&](double u,double y){
       double v=.5-.5*cos(u*pi);
       return F(mix(a,b,v),mid+shift*(2*v-1)+y*w*taper(v,.67));
     };
     for(int i=1;i<=19;i++)L(point(i/19.,-1.));
     for(int i=18;i>=0;i--)L(point(i/19.,1.));
     closep();
   };
   C body=back?blue:(j%5==2?bone:cyan);
   if(!back&&arrive>.5)body=j%4==2?cyan:bone;
   save();
   cairo_set_fill_rule(g,1);
   outline();
   double z=.364+.049*sin(q+phase+1.8);
   window(.104,z,-.049,.544,.025);
   window(z+.045,.87,-.33,.265,-.046);
   window(z+.108,.789,.302,.236,.1);
   for(int i=0;i<3;i++){
     double u=.577+i*.086;
     window(u-.026,u+.021,.041,.078,.009);
   }
   if(!back)window(.812,.944,.212,.151,-.04);
   clip();
   clear(body);
   auto line=[&](C c,double y,double r,double start,double end){
      lens(c,[&](double u){return F(u,y+.07*sin(3*u+q+d*2.23));},start,end,R*r,.84,61);
   };
   if(back){
     line(ink,.74,.025,.17,1.);
     line(cyan,-.61,.017,.12,.897);
   }else{
     line(blue,-.74,.024,.018,.987);
     line(ink,-.76,.009,.05,.756);
     line(body==bone?cyan:bone,.58,.022,.061,.98);
     line(ink,.614,.0084,.16,.912);
     line(blue,.006,.0083,.43,.997);
   }
   pop();
   if(!back){
     lens(j%2?cyan:bone,[&](double u){return F(u,-1.07);},.324,.96,R*.0056,1.17,52);
     for(int i=0;i<4;i++){
       double x=1.+ff(.17*i+.71*d+q)*.49;
       V a=F(x,.0);
       pearl(a,a-pivot,R*(.017-.0024*i)*S(1.,1.09,x)*S(1.49,1.26,x),1.47+j*.062,i%2?blue:cyan);
     }
   }
 }
 void wheel()const{
   if(focus>.9999||t>=191.49)return;
   static const Mark<double> radius[]={{172.8,220},{173.13,365},{173.78,307},{174.35,455},{174.96,290},{175.33,512},{176.07,372},{176.69,455},{177.76,2270},{186.42,2319},{187.18,476},{188.3,364},{189.53,545},{190.24,342},{191.05,568},{191.51,2}};
   double R=track(t,radius)*in*(.96+.112*m.kick+.046*m.snap+.048*m.bass);
   if(R<1.21)return;
   int count=arrive<.5?9:11;
   double theta=turning+strobe*.19;
   for(int j=0;j<count;j++)wing(j,count,-.47*theta,R*.96,d*1.86,true);
   for(int j=0;j<count;j++)wing(j,count,theta,R,d*1.66,false);
   for(int j=0;j<3;j++){
     double r=R*(1.06+.13*j+.12*sin(double(j)*2.69+d*2.27));
     double angle=theta+j*tau/3.;
     rippleArc(pivot,r,r*.934,.51,angle,1.86,R*(j==1?.004:.008),j==1?bone:j?cyan:blue);
   }
   ball(pivot,R*.177,ink);
   for(int j=0;j<12;j++){
     double u=turning+j*tau/12;
     rippleArc(pivot,R*.177,R*.177,0,u,.491,R*.015,j%3==1?bone:cyan);
     V x=pivot+unit(u)*R*(.111+.035*sin(3*u+3.4*d));
     pearl(x,unit(u+.84),.0093*R,2.14,j%2?blue:cyan);
   }
 }
#include "veins.h"
 void draw()const{
   clear(ink);
   dust(t,(.9+.63*m.fast)*in*(1.-exit));
   if(gate()>.001){save();exterior(-1);web();pop();}
   save();if(gate()>.00001)exterior(true);
   wheel();pop();if(gate()>0.&&gate()<1.)exterior(false);
   if(t<191.44)rays();
   if(t>=191.265){
      int i=0;
      for(double at:{191.48,191.58,191.70,191.85}){
        double u=(t-at)/(.24+.037*i);
        if(u>0&&u<1.){
          double R=53.+(300+96*i)*(1.-sq(1-u));
          for(int j=0;j<6;j++){
           V x=unit(j*tau/6+.57*i+u*.6);
           C c=i==3?bone:j%2?cyan:blue;
           tick(pivot+x*R,x,98.*taper(u),c,.19);
           rippleArc(pivot,R*.61,R*.61,0,j*tau/6+.57*i+u*.59,.87,taper(u)*22,c);
          }
        }
        i++;
      }
   }
   seed(pivot,9+in*(8.+4*m.snap+3*m.kick+2*m.fast)+flash*7);
 }
};
void draw(double t){if(t<172.8)voice(t);else Rotor(t).draw();}
}
