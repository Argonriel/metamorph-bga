#pragma once
namespace Breakers {
using namespace Sync;
constexpr Mark<V> sunset[]={
 {112.1,{1042,334}},{112.83,{961,239}},{113.41,{720,144}},{114.05,{635,241}},
 {114.58,{733,389}},{114.87,{789,532}},{115.18,{790,453}},{115.67,{758,279}}};
V sunrise(double t){
  V q=track(t,sunset);
  if(t<=114.885)return q;
  return mix(q,Shoals::route(t),S(114.885,115.19,t));
}
// Cut along a bowed trajectory. The two banks have different phase velocities.
double score(double x){
    double u=(x-780.)/620.;
    return 385.-53.*u+89.*sin(3.22*u+.51)+37.*u*u;
}
double knife(double t){
   return 1397.-1323.*S(106.89,108.42,t);
}
V along(double t){
   if(t<105.68)return firstSun(t);
   if(t<106.89){
       const Mark<V> drop[]={{105.51,{1374,87}},{105.84,{1481,165}},{106.36,{1517,370}},{106.63,{1457,338}},{106.89,{1397,score(1397.)}},{107.09,{1344,292}}};
       return mix(firstSun(t),track(t,drop),S(105.68,106.18,t));
   }
   if(t<108.42){double x=knife(t);return {x,score(x)};}
   const Mark<V> skip[]={{108.28,{91,score(91)}},{108.42,{74,score(74)}},{108.74,{184,359}},
     {109.23,{508,426}},{109.652,{894,576}},{110.02,{1157,411}},{110.4,{1298,290}},
     {111.12,{1110,243}},{111.58,{854,367}},{112.05,{652,457}},{112.61,{762,302}},{112.96,{946,181}}};
   return mix(track(t,skip),sunrise(t),S(112.14,113.18,t));
}
V upwards(double t){
    if(t<105.83)return firstSun(t);
    const Mark<V> lift[]={{105.69,{1468,107}},{106.26,{1457,342}},{106.8,{1116,406}},{107.1,{822,324}},
     {107.48,{723,458}},{108.06,{831,717}},{108.39,{935,726}},{109.05,{860,558}},{109.34,{798,521}},
     {109.65,{755,312}},{109.8,{767,182}},{110.15,{829,89}},{110.45,{913,149}},{110.93,{1013,368}},
     {111.31,{1131,425}},{112.04,{1211,281}},{112.87,{936,156}},{113.33,{713,138}}};
    return mix(mix(firstSun(t),track(t,lift),S(105.83,106.38,t)),sunrise(t),S(112.14,113.33,t));
}
V circle(double t){
  if(t<105.74)return firstSun(t);
  const Mark<V> wheel[]={{105.74,{1460,95}},{106.36,{1424,317}},{107.10,{924,550}},
    {107.53,{621,478}},{108.,{604,261}},{108.38,{831,226}},{108.81,{1033,354}},
    {109.23,{967,509}},{109.645,{802,409}},{110.07,{708,352}},{110.40,{675,402}},
    {111.02,{853,542}},{111.63,{1083,391}},{112.05,{974,231}},{112.68,{741,268}},{113.36,{720,169}}};
  return mix(mix(firstSun(t),track(t,wheel),S(105.74,106.3,t)),sunrise(t),S(112.05,113.47,t));
}
V pointAt(double t){
   return choice=='B'?upwards(t):choice=='C'?circle(t):along(t);
}
// A crescent of escaping drops, with a two-sided lit edge.
void burst(double t,double at,V p,double tilt,double speed,int k,double space=1.){
   double a=t-at;
   if(a<0||a>1.58)return;
   for(int i=0;i<61;i++){
      int j=k*76+37*i;
      double u=(a-.124*rnd(j+3))/(.72+.71*rnd(j+5));
      if(u<=0||u>=1.)continue;
      double angle=tilt+(rnd(j+2)-.5)*space;
      double m=.32+.92*rnd(j+1);
      V v=unit(angle)*m;
      V loc=p+(v*(u*(1.4-.43*u))+V{0,.69*u*u})*speed;
      double r=(1.12+9.36*pow(rnd(j+7),3.))*taper(u,.48);
      C c=i%9==0?blue:i%4?cyan:bone;
      pearl(loc,v*(1.4-.86*u)+V{0,1.38*u},r,1.3+5*sq(1-u),c);
      if(r>5.2)ball(loc+V{1.1,-r*.18},r*.29,c==cyan?blue:ink);
   }
}
void skip(double t,double when,int k,double scale){
   double a=t-when;
   if(a<0||a>1.75)return;
   V p=pointAt(when);
   burst(t,when,p,-1.52,scale*385.,k,2.61);
   // The crest sheds smaller secondary droplets after impact.
   for(int j=0;j<9;j++){
     int k=j*98+302;
     double u=(a-.059*rnd(k))/(.361+.35*rnd(k+7));
     if(u<0.||u>1.)continue;
     double ht=taper(u,.73)*scale;
     double radius=scale*(57.+167.*rnd(k+2));
     double thrust=scale*(97.+114.*rnd(k+3));
     auto sweep=[&](double z){
        double g=z*(.13+.87*u);
        return p+V{(j%2?1.:-1.)*radius*(1.-.24*z)*g*1.37,
                   -.95*thrust*ht*z*(1.-.2*z)+79*u*u};
     };
     lens(j%2?cyan:blue,sweep,sq(u),1.,ht*(3.+10.*rnd(k+4)),.45,37);
     pearl(sweep(1.06),sweep(1.01)-sweep(.86),ht*(1.+6.*rnd(k+5)),1.43,j%3?cyan:blue);
   }
}
// The red point scores a line. The water parts only on its trailing side.
// A fine split at the tip becomes a wide mouth. Its lower lip becomes the sea.
void face(const SurfaceLine& w){
  double t=w.t;
  if(t<=106.10||t>=110.21)return;
  double q=S(106.10,106.87,t)*S(110.21,108.49,t);
  // A wall racing right to left catches the returning sun; the cut
  // remains in the pigment right up to the instant the two lips part.
  auto level=[&](double x,double z){
     double v=S(106.10+(1520-x)*.00076,106.83+(1520-x)*.00076,t)*q;
     double y=w.y(x);
     double pressure=score(x)-118.+37.*sin(.009*x+3.6*t)+14*cos(.019*x+5.6*t);
     double base=mix(y+5,pressure,v);
     double t1=.006*x+2.7*t;
     return mix(base,y+43.,z)+44*sin(t1+z*4.1)*sin(z*pi)*v;
  };
  auto surface=[&](double a,double b){return V{a,level(a,b)};};

  if(q<.004)return;
  // Narrow at the leading edge, as if filled from inside.
  auto banding=[&](C c,double a,double b){
     auto pos=[&](double u,double z){
       double x=u*1770-85;double f=S(106.10+(1520-x)*.00076,106.83+(1520-x)*.00076,t)*q;
       return mix(surface(x,.0),surface(x,z),f);
     };
     band(c,[&](double u){return pos(u,a);},[&](double u){return pos(u,b);},319);
  };
  banding(blue,.0,1.);banding(cyan,.0,.278);banding(ink,.405,.48);banding(cyan,.66,.71);
  for(int j=0;j<18;j++){
    double u=ff(rnd(j*73)+.226*t);
    double x=2630-3500*u,z=.033+.91*rnd(j+43);
    double gain=q*S(106.10+(1520-x)*.00076,106.83+(1520-x)*.00076,t);
    double width=(j%5?6+26*sq(rnd(4*j+3)):5.)*gain*taper(u);
    double m=153+322*rnd(j+17);
    lens(j%5==0?bone:j%2?ink:cyan,[&](double r){return surface(r,z+.12*sin(.005*r+3.1*t+j));},x-m,x+m,width,1.21,84);
  }
}
void cut(const SurfaceLine& w){
  face(w);
  double t=w.t;
  if(t<106.89||t>=113.82)return;
  double head=knife(t);
  double x0=head-835*S(108.37,110.48,t),x1=1397+718*S(106.92,109.4,t);
  double k=S(106.89,107.48,t);
  double open=S(107.54,110.59,t),clearance=S(109.62,113.50,t);
  double alive=S(113.72,111.63,t);
  auto rim=[&](double x,int sign){
     double q=(x-x0)/max(.1,x1-x0),a=1.56*t;
     double mean=score(735.+800.*tanh((x-735.)/800.));mean=mix(score(x),mean,S(108.54,110.,t));
     double avail=pow(max(.0,4*q*(1.-q)),.64);
     double heave=28*sin(.009*x-2.7*t)+20*cos(.0048*x+2.11*t);
     double clear=(sign<0?-1.:1.);
     double spread=k*avail*(12.+open*(265.+65.*sin(.0066*x+a)+heave+clear*48.*sin(.011*x-3.17*t)));
     double y=mean+clear*spread;
     if(sign<0)y-=clearance*(694+98*sin(.0042*x+3.81*t));
     else{
        y=mix(y,w.y(x),S(109.32,112.59,t));
        y=mix(y,580.+.13*(x-894),G(t,109.65,.47)*G(x,894.,333.));
        y=mix(y,457.-.04*(x-652),G(t,112.05,.44)*G(x,652.,229.));
     }
     return V{x,y};
  };
  auto top=[&](double u){return rim(mix(x0,x1,u),-1);};
  auto bottom=[&](double u){return rim(mix(x0,x1,u),1);};
  band(bone,top,bottom,390);
  if(alive<.0001)return;
  for(int s:{-1,1}){
    auto pos=[&](double u){return rim(mix(x0,x1,u),s);};
    auto skin=[&](double u,double layer){
      double a=taper(u,.69)*(15+54.*open+16*sin(23*u+1.8*t*s)+12*cos(13*u-2.5*t));
      return pos(u)+V{0,s*a*k*layer*alive};
    };
    band(blue,[&](double u){return skin(u,.86);},pos,309);
    band(cyan,[&](double u){return skin(u,.37+.17*cos(28*u+3.96*t*s));},pos,309);
    for(int j=0;j<7;j++){
       double mid=ff(.13+t*(.063+.027*rnd(j))*s+j*.269);
       double a=mid-.21,b=mid+.22;
       auto F=[&](double u){return skin(u,.83+.37*sin(7*u+j*5.1-2.*t));};
       lens(j%4?ink:cyan,F,max(0.,a),min(1.,b),open*alive*(5.+15*sq(cos(j*1.04+t)))*taper(mid),.97,69);
       lens(j%2?bone:blue,[&](double u){return skin(u,.194);},max(0.,a),min(1.,b),open*alive*4.*taper(mid),.7,68);
    }
    for(int j=0;j<31;j++){
      int n=j*73+18;
      double u=ff(.11*t*s+rnd(n)),w=taper(u)*open*alive;
      double v=ff(.57*t+rnd(n+3));
      V p=pos(u)+V{(v-.5)*37.,s*(-11.-134.*v*rnd(n+1))*open};
      pearl(p,V{double(s),-.45*cos(t*1.57+j)},w*taper(v)*(2.+11.*sq(rnd(n+2))),2.02,j%3?blue:cyan);
    }
  }
  burst(t,107.16,along(107.16),-2.61,433.,13,1.66);
  burst(t,108.01,along(108.01),-2.08,301.,7,2.45);
  skip(t,109.65,8,1.23);
  skip(t,112.05,6,.69);
}
// B. A submerged stroke opens from the puncture up. The two walls
// of water rise with it, then fall back at different rates.
void lift(const SurfaceLine& w){
 double t=w.t;
 if(t<107.09||t>=113.82)return;
 burst(t,107.77,upwards(107.77),-1.416,458.,5,2.88);
 if(t<108.365)return;
 double a=S(108.365,109.86,t),b=S(109.61,111.93,t);
 V p=upwards(min(t,109.94));
 double rr=S(109.62,110.69,t);
 double height=p.y-515*S(109.93,110.99,t)-537*b;
 double base=mix(735.,w.level+66.,S(109.12,110.45,t));
 double span=19*a+100*sq(a)+1480*b;
 double back=S(112.54,111.28,t),chip=S(108.41,109.24,t);
 auto wall=[&](double u,int s,double offset=0.){
     double phase=(s==1?1.52:.04)+2.4*t;
     double curve=.6*u+.6*sin(2.73*u)+(.116+.158*b)*sin(u*7.4-3.61*t+phase)*taper(u,.94);
     double wide=span*(curve+.054*sin(13*u+phase)*taper(u,.7));
     wide+=(161*G(u,.16,.095)+107*G(u,.68,.17))*G(t,110.29,.38)*taper(u,.44);
     wide*=1+.24*s*G(t,110.05,.49);
     double root=1.-S(.56,1.,u);
     wide*=mix(root,1.,S(109.17,110.14,t));
     double x=mix(p.x,934.,u*(1.-rr))+s*wide;
     x+=u*(46*sin(6*u-3.32*t)+49*cos(3*u+t))*a;
     x+=s*offset*taper(u,.76)*chip;
     double y=mix(height,base,u)+u*55*sin(5*u+phase)*rr;
     y-=153*G(t,110.39,.41)*G(u,.25,.15)*taper(u,.66)*(.8+.55*s);
     return V{x,y};
 };
 auto crest=[&](int s,double u){return wall(u,s,0);};
 auto side=[&](int s,double u){V v=crest(s,u);v.y=mix(v.y,w.y(v.x),S(.87,1.,u)*S(109.21,110.09,t));return v;};
 V l=side(-1,1.),r=side(1,1.);
 M(crest(-1,0));for(int i=0;i<=180;i++)L(side(-1,i/180.));
 for(int i=0;i<=222;i++){double x=mix(l.x,r.x,i/222.);L({x,mix(mix(l.y,r.y,i/222.),w.y(x),S(109.21,110.09,t))});}
 for(int i=180;i>=0;i--)L(side(1,i/180.));
 fill(bone);
 for(int s:{-1,1}){
    double width=(22.+157.*G(t,110.42,.65))*back;
    auto edge=[&](double u,double z){V pt=side(s,u);double f=taper(u,.66)*width*chip;return pt+V{s*z*f,0};};
    band(blue,[&](double u){return edge(u,1.39);},[&](double u){return edge(u,.0);},166);
    band(cyan,[&](double u){return edge(u,.62+.34*cos(18*u-3.3*t+s));},[&](double u){return edge(u,0.);},167);
    for(int j=0;j<12;j++){
       double q=ff(t*.27+rnd(j*3+2));
       auto trace=[&](double u){return edge(u,.25+j*.12+.27*sin(u*7.9+1.7*j+3*t));};
       double W=width*(.025+.097*rnd(39*j))*taper(q)*chip;
       lens(j%3?ink:bone,trace,max(.0,q-.23),min(1.,q+.17),W,.74,68);
    }
    for(int j=0;j<34;j++){
       int k=j*791+29;
       double q=ff(rnd(k)+.28*t),v=ff(.65*t+rnd(k+3));
       V v0=side(s,q); V delta=V{-s*(14.+170.*rnd(k+2)),-133.*(1.-v)}*(v*rr);
       pearl(v0+delta,V{-.54*s,1.6*v-.89},(2+13*sq(rnd(k+9)))*taper(v,.69)*rr*taper(q),1.8,(k%2)?blue:cyan);
    }
 }
 for(int s:{-1,1}){
   V v=upwards(109.66);
   burst(t,109.65,v,-1.57+s*1.26,758.,s+7,1.11);
   burst(t,109.80,v+V{s*113.,-50.},-1.57+s*1.34,593.,s+3,1.47);
 }
 for(int i=0;i<2;i++){
   double at=110.21+.263*i;
   if(t>=at&&t<at+1.55){
      // Hand off the two sides of the rising spray to the falling tide.
      int side=i?-1:1;
      V q=V{804.+side*(282.+103*i),271.-i*102.};
      burst(t,at,q,-1.53+side*.98,433.,13+i,1.97);
   }
 }
}
struct Eye{
 double t,phase,growth,r,rx,ry;
 V center;
 Eye(double t):t(t){
   phase=(t-107.22)*1.76;
   center=mix(V{849,387},circle(109.645),S(106.36,109.63,t));
   center=center+V{(133.*sin(2.2*(t-109.645))),-87.*sin(1.61*(t-109.645))}*S(109.645,109.21,t);
   if(t>109.645)center=mix(circle(t),V{798,390},S(109.68,111.29,t));
   growth=S(109.645,110.95,t);
   r=653.*S(106.39,108.83,t)-430.*S(108.68,109.645,t)+288.*S(109.68,110.47,t);
   rx=r*(1.+.33*cos(phase-.17));
   ry=r*(.82+.123*sin(phase));
 }
 V ring(double theta,double s)const{
    double a=theta+.11*sin(2.*theta+phase);
    double k=1+.15*sin(theta*3.+phase*.82)+.09*cos(theta*4.-phase)+.067*sin(2*theta+1.66*phase);
    return center+V{rx*cos(a)*k,ry*sin(a)*k}.rot(-.46+.3*cos(.88*phase))*s;
 }
 // An overhanging crest curls almost shut, leaving a small film.
 void curl()const{
    double entry=S(106.77,109.28,t);
    double live=entry*S(111.55,110.43,t);
    if(live<.0001)return;
    double turn=phase*.86;
    // Crest folds over the camera. Two unequal bulges meet; a dark
    // window survives until the sun pushes through its thinnest spot.
    auto field=[&](double theta,double layer){
       double k=1.+.159*cos(theta*3.-turn)+.086*sin(theta*4.+turn)+.093*sin(2*theta+1.8*turn);
       double h=1.+.43*sq(sin(theta*1.5+turn*.78))+.241*cos(5*theta-turn);
       double z=1.-.77*S(108.33,109.71,t)+.8*S(109.78,110.78,t);
       double deep=1450*sq(1.-entry);
       double rx=deep+z*637.+h*layer*live*291.;
       double ry=deep+z*435.+h*layer*live*259.;
       double a=theta+.16*sin(2*theta+.93*turn);
       return center+V{rx*cos(a),ry*sin(a)}.rot(.32*sin(1.34*turn)-.22)*k;
    };
    auto shell=[&](double a,double b,C c){
       band(c,[&](double u){return field(u*tau,a);},[&](double u){return field(u*tau,b);},487);
    };
    shell(0,1.8,blue);shell(.0,.35,cyan);shell(.48,.76,ink);
    for(int i=0;i<19;i++){
       double a=i*2.39996+turn*(.47+.18*rnd(i*64));
       double y=.06+1.68*rnd(581*i+17),l=.55+1.84*rnd(i+64);
       auto part=[&](double u,double v){
          double w=u*l+a;
          double b=y*(1.-.87*u)+.042*sin(8*u+phase);
          return field(w,b+v*taper(u,.61)*(.041+.197*rnd(7*i+3)));
       };
       C c=i%7==3?bone:i%3==2?ink:cyan;
       band(c,[&](double u){return part(u,i%7==3?-.36:-1.);},[&](double u){return part(u,i%7==3?.34:1.);},144);
       if(i%2==0)lens(i%4?bone:blue,[&](double u){return part(u,.87);},.01,.96,6*live,.6,112);
    }
    for(int i=0;i<46;i++){
       double a=turn*.73+2.399*i,b=.088+.27*rnd(i+81);
       double u=.01+.13*pow(rnd(i+413),1.83);
       loop(i%4==1?blue:ink,[&](double v){
          return field(a+u*cos(v)*live,b+.085*sin(v)*sin(u*13.));},38);
    }
 }
 void open(const SurfaceLine& water)const{
   if(t<109.645||t>=113.82)return;
   double h=S(109.645,110.44,t);
   double zoom=15.*S(109.645,109.76,t)+277*h+475*S(110.25,111.41,t)+1093*S(111.32,113.47,t);
   double width=(9.+39.*h)*S(109.645,109.93,t);
   auto rim=[&](double a,double dr){
      double q=phase+1.;
      double theta=a+.13*sin(3*a+.67*q);
      double k=1+.104*sin(4*a+q)+.18*sin(2*a+q*.56)+.048*cos(7*a-q);
      double radius=(zoom+dr*width)*k;
      V n=V{1.15*cos(theta),.87*sin(theta)}.rot(-.51+.26*sin(q));
      return center+n*radius;
   };
   save();
   bank([&](double x){return water.y(x);},true,383);clip();
   for(int i=2;i>=0;i--)loop(i==2?blue:i==1?cyan:bone,[&](double a){return rim(a,1.16*i);},459);
   for(int j=0;j<17;j++){
      double q=-phase*(.29+.14*sin(j))+tau*rnd(31*j);
      double len=.18+.73*rnd(23*j);
      auto edge=[&](double a){return rim(a,.62+.72*cos(4.61*a+3*j+phase));};
      lens(j%3?cyan:bone,edge,q,q+len,width*(.162+.22*sq(sin(j))),.73,73);
   }
   for(int i=0;i<85;i++){
      double u=ff(rnd(i*378)+.59*t);
      double a=i*2.399-.26*phase;
      V p=rim(a,-1.8*u);
      V v=rim(a+.019,-1.8*u)-p;
      pearl(p,v,(1.+13*pow(rnd(19*i+7),3.))*h*taper(u),1.57+u*2.8,i%2?cyan:blue);
   }
   pop();
   burst(t,109.65,circle(109.645),-.12,672.,33,tau);
 }
};
// The same pierced silhouettes seen in the wake cross from night to day.
// Refraction reverses the highlight as each one passes through the surface.
void runners(const SurfaceLine &w){
   double t=w.t;
   if(t<109.74||t>114.59)return;
   for(int i=0;i<10;i++){
      double a=t-109.74-.148*i-.23*rnd(31*i);
      double life=1.94+1.13*rnd(47*i+21);
      double u=a/life;
      if(u<0||u>=1)continue;
      double rise=114+166*rnd(71*i+33);
      double x=-308.+2133.*u+112.*sin(i+u*1.76);
      double y=697-4.12*rise*u*(1.-u)+73*sin(u*5.5+1.62*i);
      double start=(i==1||i==6)?2.45:1.2;
      double len=start*(38+117*sq(rnd(8*i+2)))*taper(u,.52);
      double angle=atan2(4.12*rise*(2.*u-1.)+264*cos(u*5.5+1.62*i),2133.)+.12*sin(2.*t+i);
      auto f=[&](double z,double q){
          double mid=sin(5.96*z-6.94*t+i);
          double neck=.076*taper(z,.6)*(1.-.61*z)*(1.+.33*sin(6.*z-.9));
          double split=.035*S(.57,1.,z);
          double flex=.068*mid*z+.033*sin(3.56*t+.59*i+2.14*z);
          return V{x,y}+V{(.46-z)*len,len*(flex+neck*q+split*q)}.rot(angle);
      };
      for(int sign:{-1,1}){
        save();bank([&](double x){return w.y(x);},sign==-1,256);clip();
        C c=sign==-1?(i%4==0?blue:ink):(i%3==0?bone:cyan);
        band(c,[&](double z){return f(z,1.);},[&](double z){return f(z,-1.);},49);
        M(f(.73,0.));B(f(.87,.21),f(1.,1.),f(1.13,1.96));B(f(.97,.57),f(.93,.36),f(.89,-.41));
        B(f(.96,-.55),f(1.,-1.),f(1.017,-1.62));L(f(.73,-.76));fill(c);
        lens(sign==-1?cyan:blue,[&](double z){return f(z,-.76);},.12,.89,len*.015,.75,34);
        if(len>40)for(int b=0;b<3;b++){
          double z=.175+.132*b;
          ellipse(f(z,.11),len*(.033+.011*b),len*(.017+.004*b),angle,sign==-1?bone:ink);
        }
        pop();
      }
   }
}
void paint(double t){
   clear(ink); SurfaceLine w(t);
   Shoals::Flow f(t);
   wakeOfSchool(f);dust(t,.76*S(99.98,101.34,t)*S(111.74,108.11,t));
   w.paint();swell(w);
   if(choice=='A')cut(w);
   else if(choice=='B')lift(w);
   else{Eye z(t);z.curl();z.open(w);}
   runners(w);
   skip(t,103.20,3,.9);
   burst(t,104.52,pointAt(104.52),-1.18,288.,19,1.29);
   burst(t,102.57,{1127,287},-.39,336.,11,1.45);
   burst(t,105.63,{1303,167},-.48,423.,4,1.26);
   V point=mix(f.screen(f.lead),pointAt(t),S(99.90,100.64,t));
   tails(t,S(100.30,101.2,t)*S(113.6,111.53,t),pointAt);
   double r=mix(15.2+3.*f.beat.kick+1.66*f.beat.fast,20.+1.95*f.beat.kick+1.2*f.beat.snap,S(100.,102.,t));
   if(t>114.09){auto early=f.core();double q=S(114.09,115.21,t);
     double u=S(114.89,115.195,t);r=mix(r,mix(early.radius,20.,q),u);point=mix(point,mix(early.p,w.sky.sun,q),u);}
   // Returning to the surface, the sun pushes a dimple through the line.
   // Follow it into the original rebound instead of swapping horizons.
   if(t>114.59){
     const double a=t-114.59;
     double life=S(0.,.075,a)*S(.603,.235,a);
     for(int j=0;j<36;j++){
       int k=j*41+7;
       double u=(a-.077*rnd(k))/.58;
       if(u<.001||u>=1)continue;
       double rise=(24.+111*rnd(k+1));
       V v={(j%2?1.:-1.)*(88+290*rnd(k+2)),(8*u-4)*rise};
       V q={761+v.x*u,390.-4*rise*u*(1.-u)+125*u*u};
       pearl(q,v,(1.1+6.4*sq(rnd(k+74)))*life*taper(u,.6),2.01,j%3?blue:cyan);
     }
   }
   seed(point,r);
   if(t>114.62&&t<115.20){
      double a=S(114.62,114.73,t)*S(115.19,114.98,t);
      auto tip=[&](double u){double x=point.x+u;return V{x,w.y(x)+11.7+10*sin(.034*u+t)};};
      lens(blue,tip,-101.,128.,a*12.5,.86,65);
      lens(cyan,tip,-65.,151.,a*6.5,.71,72);
   }
}
}
