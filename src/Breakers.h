#pragma once
// Flat pigments, arranged along a moving waterline. No image assets.
namespace Breakers{
using namespace Sync;
const char choice=[](){ auto v=getenv("SURGE");return v&&(*v=='B'||*v=='C')?*v:'A';}();
void wakeOfSchool(const Shoals::Flow& f){
   double t=f.t;
   double wake=S(102.05,100.1,t);
   // The old wake remains in the same coordinates on either side of the splice.
   if(wake>.0001){
     dust(t,1.04*wake);
     save();tr(MID);sc(f.scale);turn(f.spin);tr(f.at*(-1.));
     f.ribbons(wake);f.river(wake);
     for(int j=0;j<15;j++){
       double h=96.60+j*1.2,a=t-h;if(a<0.||a>1.14)continue;
       double u=a/1.14,rad=26+391*(1-pow(1-u,2.31));
       V p=Shoals::route(h);double angle=.41*sin(j*1.67)-.43;
       for(int k=0;k<3;k++)rippleArc(p,rad*(1.-.127*k),rad*(.49-.03*k),angle,.62*j+2.21*k+1.4*u,1.8,14*(1-u)*S(0.,.039,u)*wake,k==1?bone:k?blue:cyan);
       spray(p,a,23,445+j,j*2.41,tau,249,8.53*wake,.935,21);
     }
     for(int j=0;j<14;j++){
       double x=f.d-80.-28*j;
       V v;V p=Shoals::guide().get(x,v);
       pearl(p+v.perp()*(11.*sin(t*4.11+j*1.83)),v,wake*(3.+4*sq(cos(t*3.67+j)))*(1.-j*.06),2.61,j%3?cyan:bone);
     }
     pop();
   }
}
// The ankles of the breaker are on the same moving surface as the dawn shot.
struct SurfaceLine{
 double t,angle,level,night;
 Prism::Sky sky;
 SurfaceLine(double t):t(t),sky(t){
   static const Mark<double> levels[]={{99.60,1350},{100.20,1030},{100.8,808},{101.74,714},{102.44,649},{103.24,526},{103.81,678},{104.69,810},{105.61,739},{106.3,686},{107.10,563},{108.04,510},{108.93,662},{109.66,712},{110.4,551},{111.29,666},{112.20,652},{113.40,605},{114.08,523},{114.65,428},{114.91,288},{115.1,345},{115.20,444}};
   constexpr Mark<double> rolls[]={{99.6,.03},{100.8,-.09},{102.22,.135},{103.25,-.02},{104.31,-.124},{105.6,-.135},{106.92,.126},{107.90,.13},{109.,-.139},{110.4,-.067},{111.67,.043},{112.78,-.07},{114.0,.02},{115.1,0}};
   night=S(114.96,112.72,t);angle=track(t,rolls);
   level=track(t,levels);
   if(choice=='B')level+=119*G(t,108.87,.56)-130*G(t,110.62,.6);
   if(choice=='C')level+=320*G(t,109.84,1.37);
   sky.h=mix(level,sky.h,S(114.97,115.18,t));level=sky.h;
 }
 double y(double x)const{
    double a=x-800,d=t-101.;
    double z=level+angle*a+(48+35*sin(1.77*d))*sin(.0062*a-2.61*d)
     +26*cos(.0092*a+2.45*d)+12*sin(.0145*a-2.79*d);
    double contact=G(t,114.648,.145);
    double u=x-750.;
    return mix(sky.horizon(x),z,night)+contact*(47.*G(u,0.,64.)-42.*G(abs(u),111.,63.));
 }
 void paint()const{
   if(t<99.72)return;
   
   auto sea=[&](double x){return y(x);};
   if(t>114.15){
     Shoals::Flow f(t); f.paint();
     if(t<114.93){
        double u=S(114.15,114.93,t);
        bank([&](double x){return sea(x)-75+728.*u;},false);fill(ink);
     }
   }else{bank(sea,false,380);fill(ink);}
   if(t>=113.82){bank(sea,true,380);fill(bone);}
   double d=t-115.2;
   save();bank(sea,false,380);clip();
   for(int i=0;i<7;i++){
     auto f=[&](double x){return sea(x)+14.+i*(32+5*i)+(4+8*i)*sin(x*.0063+d*2.36+i*1.56);};
     ribbon(i%2==0?blue:cyan,f,[&](double x){return (i==0?35:16.+6*i)*(.67+.314*cos(.009*x-2.57*d+3.24*i));},292);
     for(int j=0;j<4;j++){
        double m=ff(rnd(71*j+i)+d*(j%2?1:-1)*.114)*3000-700,r=155+425*rnd(i+22*j);
        auto streak=[&](double x){return V{x,f(x)+13*sin(x*.005-d*1.84+j*1.06)};};
        lens(j==0?bone:j==2?ink:i%2?blue:cyan,streak,m-r,m+r,(3.+9*rnd(i*3+j))*(j==0?.55:1.),.8,67);
     }
   }
   pop();
   ribbon(blue,sea,[&](double x){return 5.3+3.6*sin(.0064*x+2.3*d);},306);
   for(int m=0;m<16;m++){
     double a=ff(.073*d+rnd(m+93));
     double x=a*2500-450,len=52+241*rnd(m+812);
     auto f=[&](double v){V p={v,sea(v)+4+6*sin(.015*v-1.83*d)};return p;};
     lens(m%2?ink:cyan,f,x-len,x+len,2.8+6.8*rnd(m+14),.84,60);
   }
 }
};
// A parcel at the lip is thrown over the crest. The ankle is left behind.
// Each breaker has its own rising, steepening and collapsing phases.
struct Roller{
 const SurfaceLine& water;
 double t,x0,wide,h,lip,breakage,lean,dir,flow,amp,age,tag;
 Roller(const SurfaceLine& w,double at,double x,double span,double height,double power,double bend,double hand,double number)
 :water(w),t(w.t),x0(x),wide(span),h(height),lean(bend),dir(hand),tag(number){
    age=t-at;lip=S(-1.04,.39,age);breakage=S(.06,1.22,age);
    flow=1.87*age+.57*power+tag*1.409;
    amp=power;
 }
 // x is distance along the surface, y is fraction of lift. Curl only
 // reaches full amplitude near the free edge, as the water falls.
 V p(double x,double y)const{
    double top=S(.25,1.,y);
    // The small waves do not all crest. The last steep wave draws air
    // underneath, stalls for a beat, then pitches its entire lip forwards.
    double arch=(tag==5?.26:tag==2?.08:tag==8?-.04:.04)*G(age,.11,.55);
    double a=flow-.81*x+.93*y;
    double q=S(-.24,.40,x)*top;
    double xx=x+lean*y+(.21*lip-.115)*q+.035*y*sin(a*1.71+x*4.9)+.12*breakage*y;
    double yy=y+(.054*sin(x*4.14+2*a)+.032*cos(5.2*x-flow))*y*(1.45-.72*y)
               -(.48*lip-.129)*q-.36*breakage*S(-.42,.54,x)*y;
    yy+=arch*q-.08*breakage*x*y;
    if(tag==5)xx+=.153*top*S(-.34,.31,age);
    if(tag==2){xx+=.087*top-.121*q;yy-=.17*q;}
    if(tag==7)yy+=.142*q;
    if(tag==8)xx-=.25*top;
    double u=x0+dir*wide*xx;
    double ref=mix(water.y(u),water.y(x0),S(0.,.84,y)*.94*S(.0,.59,amp));
    return {u,ref-h*yy};
 }
 struct Pen{
    const Roller& r;V last;
    void start(double x,double y){last={x,y};M(r.p(x,y));}
    void bend(double a,double b,double c,double d,double x,double y){
       V A={a,b},B={c,d},e={x,y};
       int n=clamp(int((abs(last.x-x)+abs(last.y-y)+.25)*36),14,78);
       for(int i=1;i<=n;i++){V q=bez(last,A,B,e,i/double(n)); L(r.p(q.x,q.y));}
       last=e;
    }
 };
 void slit(V a,V b,V c,V d,C color,double w,double bias=1.,double from=0.,double to=1.)const{
   auto curve=[&](double v){V q=bez(a,b,c,d,v);return p(q.x,q.y);};
   lens(color,curve,from,to,w*min(1.,abs(h)/222.),bias,63);
 }
 void foam()const{
    // Several little tongues of the lip tear away at different times.
    for(int i=0;i<8;i++){
       double z=.035+i*.051;
       double k=.021*cos(4*flow+i*2.75);
       double y=.986-.70*z*z+k;
       double l=(.068+.096*rnd(71*i+22))*(.31+lip+.19*sin(2*flow+i))*(1-.46*breakage);
       V a=p(z-.085,y+.002);
       V b=p(z+l,y+l*(.25-z-.52*lip));
       V tail=p(z+.032,y-.041);
       V fin=(b-a).unit();double m=min(abs(h),wide);
       C color=(i%3==0?bone:cyan);
       M(a);B(p(z+.02,y+.037),b-fin*(l*m*.21)+fin.perp()*(.02*m*dir),b);
       B(b-fin*(l*m*.38),p(z+.037,y-.003),tail);
       B(p(z+.012,y-.06),p(z-.05,y+.01),a);fill(color);
       for(int j=0;j<3;j++){
          int k=347*i+72*j+int(tag*78);
          double u=ff(.98*age+rnd(k+7));
          double g=taper(u,.7)*S(-1.21,-.31,age);
          double r=m*(.004+.013*sq(rnd(k+2)))*g;
          V vel={dir*(.18+.43*rnd(k+9)),.20*lip-.21-.27*rnd(k+1)};
          V q=b+(vel*u+V{0,.48*u*u})*m;
          pearl(q,vel+V{0,.96*u},r,1.12+3.*sq(1.-u),j==1?bone:cyan);
       }
    }
 }
 void foamLine()const{
   // Shallow swell. Its lip stretches into individual fragments before
   // the large wave catches up. A separate, arch-less silhouette.
   auto edge=[&](double a, double step){
     
     double lift=.82*G(a,-.13,.65)+.19*G(a,.17,.29)+.12*G(a,-.62,.22);
     double dip=.26*G(a,.44,.46);
     double u=lift-.51*dip;
     double x=x0+dir*wide*(a+u*(lean+.174+step*.047));
     double y=water.y(x)-h*(u*(1.-step)+.055*sin(8*a+flow)*G(a,-.2,.7));
     return V{x,y};
   };
   auto shape=[&](double v,double u){return edge(3.*v-1.72,u);};
   band(blue,[&](double v){return shape(v,0);},[&](double v){return shape(v,1.26);},156);
   band(cyan,[&](double v){return shape(v,0);},[&](double v){return shape(v,.31+.16*sin(16*v-flow));},158);
   for(int i=0;i<10;i++){
      double pos=.35+.29*cos(i*2.35+1.1*age);
      double extent=.126+.14*rnd(37*i);
      double slope=.137*i+.22*sin(flow+2*i);
      lens(i==0?bone:i%3==1?ink:i%3==2?cyan:blue,[&](double v){
        return shape(v,slope+.1*sin(flow+v*14.+2*i));},max(0.,pos-extent),min(.93,pos+extent),h*(i==0?.021:.016+.051*rnd(3*i+7)),.84,80);
   }
   for(int j=0;j<20;j++){
     double u=ff(rnd(38*j+7)+1.06*age); V base=edge(.19+.17*rnd(5*j),0);
     V n={dir*(.76+rnd(j+1)),.3-.91*rnd(53*j)};
     V q=base+(n*u+V{0,.6*u*u})*h;
     pearl(q,n+V{0,1.2*u},taper(u)*h*(.006+.023*sq(rnd(j+6))),3.44,j%3?cyan:bone);
   }
 }
 void paint()const{
   if(h<1.6)return;
   if(tag==1||tag==3||tag==4||tag==6){foamLine();return;}
   Pen b{*this,{}};
   // Outer shoulder and the hollow below the lip.
   b.start(-2.29,-.012);b.bend(-1.13,.016,-.82,.699,-.36,.898);
   b.bend(-.06,1.074,.386,1.045,.596,.741);
   b.bend(.421,.879,.182,.775,.141,.556);
   b.bend(.06,.221,.326,.003,1.52,0.);
   b.bend(.433,-.112,-.409,-.212,-1.18,-.134);
   b.bend(-1.66,-.089,-1.87,-.031,-2.29,-.012);fill(blue);
   // A single cyan face with an uneven, rolling lower edge.
   b.start(-2.15,-.016);
   b.bend(-1.12,.045,-.96,.59,-.361,.916);
   b.bend(.01,1.124,.438,1.014,.593,.764);
   b.bend(.461,.85,.358,.891,.301,.787);
   b.bend(.269,.892,.116,.777,.064,.655);
   b.bend(-.031,.445,-.013,.238,.203,.145);
   b.bend(-.203,.231,-.284,.483,.016,.797);
   b.bend(-.25,.702,-.313,.371,-.728,.269);
   b.bend(-.341,.495,-.439,.673,-.269,.788);
   b.bend(-.648,.694,-.86,.16,-1.352,.099);
   b.bend(-1.689,.045,-1.755,-.017,-2.15,-.016);fill(cyan);
   b.start(-.82,.145);b.bend(-.319,.283,-.427,.128,-.075,.601);
   b.bend(-.352,.119,.069,.113,.48,.029);
   b.bend(-.303,.116,-.283,-.102,-.82,.145);fill(ink);
   // Fine calligraphic currents slide through the thick body.
   double m=min(wide,h);
   slit({-.553,.755},{-.141,1.065},{.174,1.07},{.434,.923},bone,.017*m,.57,.1+.065*sin(2*flow),.87+.121*sin(1.94*flow));
   slit({-1.426,.016},{-.715,.165},{-.709,.775},{-.142,.927},ink,m*.033,.74);
   slit({-.271,.428},{-.337,.098},{.135,-.017},{.72,.006},cyan,.045*m,1.43);
   slit({.272,.765},{.075,.61},{.023,.193},{.507,.092},bone,m*.023,.78);
   slit({-1.19,.31},{-.619,.483},{-.482,1.066},{.118,.992},bone,m*.009,.9,.28,.78);
   for(int j=0;j<7;j++){
     int k=j*33+41;
     double u=ff(rnd(k+7)+age*(.31+.039*j));
     double y=.05+.24*rnd(k);
     double w=m*(.002+.016*sq(rnd(k+1)))*taper(u);
     slit({-1.67,.01},{-1.01,y},{-.573,y+.015},{-.29,.542},j%2?cyan:ink,w,.72,u*.82,min(1.,.36+.74*u));
   }
   for(int j=0;j<13;j++){
     int k=715+j*73;
     double u=ff(.267*age+rnd(k+3));
     V ct=bez({-.721,.649},{-.28,.979},{.004,.996},{.396,.93},u);
     ct.y-=.042+.044*sin(j*3.4+age);
     double w=taper(u)*(.012+.083*pow(rnd(k+4),2.));
     double v=w*(.23+.37*rnd(k))*(.73+.2*sin(2*flow+j));
     if(w*m<1.)continue;
     loop(j%4==0?blue:ink,[&](double a){double dx=w*cos(a);return p(ct.x+dx,ct.y+v*sin(a)+dx*(.79-1.12*u));},32);
   }
   foam();
   // A secondary surge shoots up the face. It bends over and detaches
   // from the lip, opening the bright gap under the sun for the next cut.
   if(tag==5||tag==2){
     bool big=tag==5;
     double shoot=S(-.96,-.04,age)*S(.62,.08,age);
     double e=S(-.68,.40,age);
     double width=m*shoot;
     if(width<.5)return;
     for(int k=0;k<4;k++){
        V a=p(-.81+.05*k,.43-.044*k), b=p(-.11,.94-.02*k);
        V c=p(.28+.15*e,.84-.053*k);
        V d=p(.45+.22*e-.048*k,.76-.049*k);
        d=d+V{m*(.03+.136*e),m*((big?-.325:-.14)+.082*k+.31*e*e)}*shoot;
        c=c+V{-.05*m,-m*(big?.211:.093)*shoot};
        auto f=[&](double u){return bez(a,b,c,d,u);};
        double half=(k==0?.043:k==2?.017:.023)*width;
        C pigment=k==1?ink:k==2?bone:cyan;
        lens(pigment,f,.066+.07*k,1.,half,.93,96);
        for(int j=0;j<5;j++){
           int id=49*j+88*k;
           double u=ff(1.54*age+rnd(id+7));
           V v={.09+.39*rnd(id+2),-.061-.44*rnd(id+4)};
           V q=d+(v*u+V{0,.439*u*u})*width;
           pearl(q,v+V{0,.878*u},taper(u)*width*(.003+.013*rnd(id+37)),2.97-1.7*u,k==1?blue:pigment);
        }
     }
   }
 }
};
void swell(const SurfaceLine& sea){
   double t=sea.t;
   if(t<99.73 || t>111.75)return;
   // First wave breaks low and runs out flat. Its undertow piles up
   // on the following downbeat and stands almost vertically.
   auto crest=[&](double top,double peak,double span,double height,double speed,double dir,double n,double live,double tilt,double slope){
      double d=t-top;
      double rise=S(-live,.04,d);
      double collapse=S(1.43*slope,.18,d);
      double amp=rise*collapse;
      if(amp<.0001)return;
      double H=height*amp*(.981+.05*G(d,.01,.19));
      double w=span*(.82+.46*(1.-amp)+.19*S(.26,1.16,d));
      double x=peak+speed*d*dir;
      double lean=tilt+.15*sin(d*1.8)-.44*(1.-rise);
      Roller(sea,top,x,w,H,amp,lean,dir,n).paint();
   };
   crest(101.12,229,500,187,542.,1,1,1.42,.04,.83);
   crest(102.59,902,630,353,576.,1,2,1.97,-.043,.80);
   crest(103.41,1390,390,146,458.,-1,3,.86,.07,.73);
   crest(104.62,371,505,249,606.,1,4,1.57,-.063,.65);
   double turn=choice=='C'?.38:choice=='B'?.27:.56;
   crest(105.78,1026,806,561,285.,1,5,2.44,.03,1.+turn);
   if(choice=='A'){
      crest(107.44,458,1052,418,370.,1,6,1.69,.04,1.16);
      crest(107.92,1343,813,331,414.,-1,4,1.76,-.05,1.42);
   }else if(choice=='B'){
      crest(107.83,376,913,414,258.,1,7,1.67,-.05,1.37);
      crest(108.68,1311,965,537,313.,-1,8,1.69,.093,1.17);
   }else{
      crest(107.43,534,985,476,429.,1,7,1.68,-.14,1.27);
      crest(108.41,1326,982,469,390.,-1,6,1.59,-.18,1.59);
   }
}
V firstSun(double t){
   constexpr Mark<V> first[]={
     {99.56,{1184,414}},{100.12,{774,234}},{100.55,{448,414}},{100.87,{525,586}},
     {101.20,{645,559}},{101.71,{864,442}},{102.03,{1023,382}},{102.45,{1258,235}},
     {102.68,{1376,288}},{102.94,{1404,429}},{103.21,{1137,547}},
     {103.72,{636,491}},{104.05,{473,487}},{104.45,{598,544}},{104.73,{838,459}},
     {105.27,{1248,182}},{105.60,{1425,122}},{105.86,{1497,185}},{106.24,{1418,340}}};
   return track(t,first);
}
// One trail of drops loses speed to drag instead of being fixed to the sun.
template<class F>
void tails(double t,double width,F pos){
    if(width<.01)return;
    for(int j=0;j<32;j++){
      int k=j*53+254;double u=ff(t*(1.23+.67*rnd(k+8))+rnd(k));
      double d=u*(.32+.5*rnd(k+1));
      V a=pos(t-d),v=(pos(t-d+.01)-a)*100;
      double speed=min(1.,v.len()/610.);
      V side=v.unit().perp()*(u*(rnd(k+4)-.5)*139.);
      V p=a+v*(.12*d)+side+V{0,136.*d*d};
      double size=(1.6+4.8*sq(rnd(k+6)))*width*taper(u,.57)*(.24+.72*speed);
      pearl(p,v+V{0,233.*d},size,1.+speed*2.4*(1.-u),j%5?j%3?cyan:blue:bone);
    }
}
}
