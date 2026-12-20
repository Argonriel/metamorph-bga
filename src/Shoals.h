// The slivers that stayed behind the fish become a winding, widening current.
// Its history is sampled by distance, so the two ends bend at different times.
#include "Skim.h"
namespace Shoals {
using namespace Sync;
static const Mark<V> curve[]={
 {94.8,{2510,612}},{95.9,{1740,205}},{96.30,{1290,304}},{96.78,{862,579}},{97.19,{541,620}},
 {97.55,{246,459}},{97.96,{386,226}},{98.43,{793,284}},{98.97,{1164,620}},
 {99.41,{1399,581}},{99.89,{1262,313}},{100.32,{891,204}},
 {100.79,{409,331}},{101.24,{342,514}},{101.81,{755,676}},{102.29,{1177,582}},
 {102.64,{1224,364}},{103.11,{857,221}},{103.53,{490,353}},{103.93,{586,563}},
 {104.28,{915,604}},{104.58,{1047,432}},{104.93,{872,329}},{105.19,{694,454}},{105.40,{812,513}},
 {105.61,{965,459}},{106.08,{1280,252}},{106.53,{1421,427}},{106.96,{1068,609}},
 {107.43,{641,550}},{108.02,{265,424}},{108.44,{492,286}},{109.04,{939,335}},{109.52,{1236,561}},
 {109.92,{1057,697}},{110.40,{614,586}},{110.91,{399,402}},{111.41,{615,225}},
 {111.94,{1051,287}},{112.28,{1169,464}},{112.86,{899,606}},{113.29,{625,505}},
 {113.75,{665,331}},{114.20,{877,487}},{114.62,{892,650}},{115.20,{785,439}},
 {115.81,{760,216}},{116.90,{666,162}},{118.,{723,302}}};
V route(double t){return track(t,curve);}
struct Guide {
 // Arc length table at 240 Hz, read-only once built.
 static constexpr int count=5500;
 double lengths[count]; V soft[count],nrm[count];
 V point[count],dir[count];
 Guide(){
   lengths[0]=0;
   for(int i=0;i<count;i++){
     double at=94.8+i/240.;
     point[i]=route(at);dir[i]=(route(at+.009)-route(at-.009)).unit();
     if(i)lengths[i]=lengths[i-1]+(point[i]-point[i-1]).len();
   }
   // Smoothed velocity along the spine prevents offsets from turning inside out.
   for(int i=0;i<count;i++){
     V a={},b={}; double sum=0;
     for(int j=-168;j<=168;j+=3){
        int k=clamp(i+j,0,count-1);
        double wt=G(lengths[i]-lengths[k],0.,163.);
        a=a+point[k]*wt; b=b+dir[k]*wt; sum+=wt;
     }
     soft[i]=a/sum;nrm[i]=(b/sum).perp();
   }
 }
 V broad(double s,double q)const{
   int i=clamp(int(upper_bound(lengths,lengths+count,s)-lengths-1),0,count-2);
   double u=sat((s-lengths[i])/(lengths[i+1]-lengths[i]));
   V p=mix(soft[i],soft[i+1],u),v=mix(nrm[i],nrm[i+1],u);
   V delta=mix(point[i],point[i+1],u)-p;
   double bend=dot(delta,v);
   double inside=S(-2.,38.,bend*(q<0?1:-1));
   return p+delta*(.83-.28*inside)+(v+(v.perp()*.033))*(q*(1.-.61*inside));
 }
 double dist(double t)const{
   double k=clamp((t-94.8)*240.,0.,count-1.001);
   int i=int(k);return mix(lengths[i],lengths[i+1],k-i);
 }
 V get(double s,V&v)const{
   if(s<0.){v=dir[0];return point[0]+v*s;}
   if(s>=lengths[count-1]){v=dir[count-1];return point[count-1]+v*(s-lengths[count-1]);}
   int i=upper_bound(lengths,lengths+count,s)-lengths-1;
   double u=(s-lengths[i])/(lengths[i+1]-lengths[i]);
   v=mix(dir[i],dir[i+1],u);return mix(point[i],point[i+1],u);
 }
};
const Guide &guide(){static const Guide g;return g;}
struct Flow {
 double t,d,throb,scale,spin,coil,fire,part,open,leap,turning,ex;
 V lead,at;
 Accent beat;
 Flow(double T):t(T),beat(t,96.){
   double tick=0;
   for(double k:{96.,96.3,97.5,98.4,100.05,100.8,101.7,102.45,103.2,104.7,105.6,107.1,108.,109.65,110.4,111.3,112.05,112.8}){
     double z=t-k;tick+=.081*(S(-.044,.169,z)-S(.178,.524,z));
   }
   throb=beat.kick+.5*beat.snap;
   ex=S(113.81,115.17,t);
   double time=t+tick;
   lead=route(time);
   d=guide().dist(time);
   coil=S(99.82,102.7,t)*S(106.11,104.94,t);
   fire=G(t,105.64,.56)+G(t,110.14,.67);
   leap=S(111.92,114.41,t);
   part=S(105.52,106.32,t)*S(113.75,112.54,t);
   open=S(95.9,97.96,t)*S(115.18,114.4,t);
   static const Mark<double> size[]={{95.9,1},{96.28,.93},{97.17,1.13},{98.62,1.39},{100.01,.86},{101.8,.96},{103.56,1.06},{105.18,1.72},{105.68,1.18},{107.23,.83},{108.67,1.15},{109.74,1.38},{110.21,.92},{111.68,.95},{112.83,1.46},{114.32,1.022},{115.14,1}};
   static const Mark<double> rot[]={{95.9,0},{96.87,-.111},{98.1,.34},{99.73,-.33},{101.12,-.39},{102.45,.046},{104.04,.41},{105.17,.134},{105.82,-.47},{107.23,-.24},{108.72,.14},{109.93,.36},{111.67,-.21},{113.29,.42},{114.26,.16},{115.17,0}};
   scale=track(t,size)*(1.+.059*beat.kick*open);
   spin=track(t,rot);
   at=mix(MID,lead,open*(.34*G(t,98.06,1.43)+.12*G(t,99.06,1.4)+.33*G(t,105.32,.74)+.43*G(t,109.2,1.1)+.38*G(t,112.56,.96)));
   turning=S(100.52,102.59,t)*S(105.99,104.22,t);
 }
 V guidePoint(double behind,double offset,double phase,V *axis=nullptr)const{
   V v;
   V p=guide().get(d-behind,v);
   V n=v.perp();
   double spread=1.+.49*part-.39*coil+.64*G(t,109.24,.6);
   double shift=offset*spread*(.75+.24*sin(.0045*behind+.92*t)+.15*throb);
   double u=.009*behind+phase;
   p=mix(p+n*shift,guide().broad(d-behind,shift),.60)+n*(15*sin(u+2.71*t)+9*cos(.014*behind+2.68*t+phase));
   if(axis)*axis=v;
   return p;
 }
 V screen(V p)const{return MID+(p-at).rot(spin)*scale;}
 void ribbons(double stream=1.)const{
   for(int j:{0,1,3,4,6,7,8}){
     double c=(j%2?1.:-1.);
     double side=c*(98+20*j+26*sin(1.71*t+j));
     double a=16.+419*(1+sin(t*1.62+j*2.33))+.19*j*48;
     double len=318+660*rnd(7*j+71)+558*coil;
     auto F=[&](double u){
       double b=a+len*u;
       return guide().broad(d-b,side*(.55+.57*sin(u*pi)+.11*sin(u*6.1+t)));
     };
     double w=stream*S(96.16,97.48,t)*S(115.17,113.56,t)*S(0.,891.,d-a-678.)*S(0.,722.,d-a-len*.72);
     if(w<.001)continue;
     double wide=(j==7||j==4?17.:j==1?11.:2.72)*(.9+.52*sin(2.72*t+j))*(.94+.38*throb+.29*beat.fast);
     lens(j==8?bone:j%3==1?cyan:blue,F,0.,1.,w*wide,1.32,112);
     if(wide>8)lens(ink,F,.1,.85,w*wide*.53,.76,95);
   }
 }
 void sliver(int i,double behind,double lane,double len,double w,C col,double vis,double phase)const{
   double sw=phase+7.31*t+.59*sin(2.71*t+phase);
   V v;
   V tip=guidePoint(behind,lane,phase,&v);
   V aim=screen(tip);
   if(aim.x<-len*2-50||aim.x>1650+2*len||aim.y<-len*2-50||aim.y>950+2*len)return;
   V n=v.perp();
   double a=sw+.335*sin(phase);
   V next=guidePoint(behind+len*.65,lane,phase);
   V tang=(v*.63+(tip-next).unit()*.37).unit().rot(.13*sin(sw));
   V across=tang.perp();
   double flex=.048*sin(a-1.6*phase)+.121*dot(across,(next-tip).unit());
   double b0=sin(a),b1=cos(a);
   auto F=[&](double u,double y){
     double k=4.91*u;
     double q=u*(flex+(.018+.069*u)*(.86+.23*beat.snap)*(b0*cos(k)-b1*sin(k)));
     return tip-tang*(u*len)+across*(q*len+y*w);
   };
   if(len<37){
     pearl(tip,tang,w,.81+len/w*.86,col);return;
   }
   double tail=1.23+.54*cos(sw-4.18);
   M(tip);
   B(F(.028,.93),F(.241,1.43),F(.528,.91));
   B(F(.667,.62),F(.862,tail*.66),F(1,tail));
   B(F(.894,.34),F(.604,.59),F(.55,0));
   B(F(.55,-.55),F(.75,-.64),F(.9,-tail*.92));
   B(F(.613,-.74),F(.608,-.58),F(.45,-.88));
   B(F(.241,-1.46),F(.02,-.73),tip);fill(col);
   if(len>49)ellipse(F(.241,.12),len*.057,w*.41,atan2(tang.y,tang.x),ink);
   if(len>78)ellipse(F(.39,.02),len*.065,w*.47,atan2(tang.y,tang.x),ink);
   if(len>124){
     lens(i%3==1?bone:blue,[&](double u){return F(u,.89);},.132,.577,w*.105,.83,23);
     pearl(F(1.19,tail),tang,w*.23,1.78,col);
   }
 }
 void river(double vitality=1.)const{
    for(int i=0;i<150;i++){
     int k=49*i+791;
     double lag=35.+i*14.23+120*(rnd(k)-.5)+31*sin(1.42*t+4.03*i)+32*cos(t*2.36+i);
     double side=2*rnd(k+1)-1;
     double rip=sq(sin(i*9.4));
     double lane=(1.12+.25*sin(t*1.31+phase(i)))*(side*(85+164*rip)+55*sin(lag*.006+2.59*t+i*.1));
     double phi=i*1.91;
     double visibility=vitality*S(95.99,96.83,t)*S(116.11,115.21,t)*S(0.,310.,d-lag-700.);
     if(visibility<=.001)continue;
     double length=(16.+116.*pow(rnd(k+2),2.66)+27*(1.-abs(side)))*(1.+.054*cos(t*3.72+i)+.182*beat.kick)*(.91-.26*coil);
     if(i%23==0){length*=1.58;lane*=1.08;}
     length*=visibility*(1.+.25*G(t,97.68,1.22));
     double wid=length*(.043+.046*rnd(k+4))*(1.+.146*sin(6*t+i));
     if(wid<.21)continue;
     C col=i%17==0||i%43==0?bone:rnd(k+3)>.44?cyan:blue;
     sliver(i,lag,lane,length,wid,col,visibility,phi);
    }
 }
 static double phase(int i){return 2.399*i;}
 // At the second phrase a current from the other direction cuts the wake.
 void opposite(double weight=1.)const{
   if(part<=0.)return;
   for(int i=0;i<5;i++){
    int k=i*67;
    double dir=i%2?1.:-1.;
    double start=105.19+i*1.467;
    double age=t-start;
    if(age<0||age>3.47)continue;
    double pos=(age-.95)*1720-643;
    double drift=102+683*rnd(k+9)+29*beat.snap;
    auto F=[&](double u){
     double x=pos-u*(1804.+356*rnd(k+2));
     double y=drift+213*sin(x*.00232+1.64*age+i)+.14*x*sin(1.57*i);
     return V{800+dir*x,y};
    };
    double depth=(1.+.42*sin(2*t+i))*(.9+.21*throb)*part*weight;
    double width=depth*(32+65*rnd(k+4));
    lens(ink,F,0.,1.,width*1.16,1.39,138);
    lens(i%2?blue:cyan,F,.0,1.,width,1.39,138);
    lens(i%2?cyan:blue,F,.043,.86,width*.59,1.34,112);
    lens(ink,F,.081,.79,width*.4,.79,112);
    lens(bone,F,.243,.71,width*.058,.96,88);
    for(int j=0;j<13;j++){
     double u=.07+.063*j;
     V dir=(F(u-.01)-F(u+.01)).unit();
     V p=F(u)+dir.perp()*(width*(j%2?-1:1)*(1.17+.74*rnd(k+81+j)));
     pearl(p,dir,depth*(2.+9.63*rnd(k+j+71)),3.76,j%2?cyan:bone);
    }
   }
 }
 #include "Murmur.h"
 void paint()const{
   if(freeflight()){airfield();return;}
   clear(ink);
   dust(t,1.04*S(95.9,96.78,t));
   if(t<97.18){
     save();tr(MID+V{4360,-1950}*sq(S(96.04,97.18,t)));turn(-.36*S(95.94,97.18,t));sc(1.+.71*S(95.935,97.18,t));tr(MID*(-1.));
     if(t<95.998)approved(t-JOIN);else school(t-JOIN);
     pop();
   }
   Skim::Glide sky(t,screen(lead),beat);
   double h=sky.lift;
   save();tr(MID+V{0.,906.*h});::scale(1.-.23*h,1.-.76*h);sc(scale);turn(spin);tr(at*(-1.));
   ribbons();
   river();
   if(t>110.43)opposite();
   // Propagating pressure rings on the snare, anchored in world space.
   for(int j=0;j<15;j++){
     double h=96.60+j*1.2,a=t-h;if(a<0.||a>1.14)continue;
     double u=a/1.14,rad=26+391*(1-pow(1-u,2.31));
     V p=route(h);double angle=.41*sin(j*1.67)-.43;
     for(int k=0;k<3;k++)rippleArc(p,rad*(1.-.127*k),rad*(.49-.03*k),angle,.62*j+2.21*k+1.4*u,1.8,14*(1-u)*S(0.,.039,u),k==1?bone:k?blue:cyan);
     spray(p,a,23,445+j,j*2.41,tau,249,8.53,.935,21);
   }
   if(t<114.8)for(int j=0;j<14;j++){
    double x=d-80.-28*j;
    V v;V p=guide().get(x,v);
    double w=S(95.95,96.56,t)*S(114.81,114.2,t);
    pearl(p+v.perp()*(11.*sin(t*4.11+j*1.83)),v,w*(3.+4*sq(cos(t*3.67+j)))*(1.-j*.06),2.61,j%3?cyan:bone);
   }
   pop();
   sky.paint();
 }
 Shot core()const{
   if(freeflight())return dawn();
   Skim::Glide sky(t,screen(lead),beat);
   return {sky.centre,15.2+3.*beat.kick+1.66*beat.fast+4.*ex+sky.amount*5.4};
 }
};
void draw(double t){Flow f(t);f.paint();f.core().paint();}
}
