 // Parametric surfaces made from the original carrier wave. Width is measured
 // along the screen normal. At tight bends it shrinks to the turning radius.
 double call(double a)const{return G(t,a,t<a?.081:.422);}
 template<class F>
 void plumes(F path,double along,double at,double power,int key)const{
    double age=t-at;
    if(age<=0||age>=1.34)return;
    for(int i=0;i<28;i++){
      int k=key*177+i*7;
      double v=(age-.065*rnd(k))/(.51+.76*rnd(k+1));if(v<0||v>1)continue;
      double a=sat(along+(.13*v+.019)*(rnd(k+2)-.5)+.036*v);
      V p=path(a);
      V tang=(path(a+.002)-path(a-.002)).unit();
      V n=tang.perp();V dir={-1.28*n.x*n.y,-.45-.55*abs(n.y)};
      dir=(dir+V{.71*(rnd(k+5)-.5),-.58}).unit();
      double r=(41+157*rnd(k+4))*power;
      V q=p+dir*(r*4*v*(1-v))+tang*(v*84*(rnd(k+3)-.5));
      pearl(q,dir*(1-2*v)+tang*.43,(1.5+6.8*sq(rnd(k+6)))*taper(v,.53)*power,1.37+2.14*sq(1-v),i%6==0?bone:i%2?cyan:blue);
    }
 }
 void knot()const{
   double e=extent(),d=t-62.43;
   const Mark<double> turn[]={{59.7,0},{61.21,-.08},{62.42,-.27},{63.91,-.12},{65.36,.22},{66.58,-.34},{67.27,-.22},{68.72,.035},{69.93,0}};
   const Mark<double> laps[]={{59.7,1.04},{61.21,1.24},{62.4,1.61},{63.6,1.93},{65.1,2.23},{66.55,2.03},{67.34,1.71},{68.72,1.28},{69.93,1.}};
   const Mark<double> adv[]={{59.7,1.5},{61.21,.14},{62.42,-.35},{63.91,-1.94},{65.36,-3.27},{66.58,-3.89},{67.27,-5.18},{68.72,-6.64},{69.93,-7.08}};
   double theta=track(t,turn),m=track(t,laps),a=track(t,adv);
   double wave=call(61.21)+call(62.43)+call(66.56)+.73*call(67.17);
   double R=448+57*cos(1.65*d)+47*wave+91*G(t,66.21,.54);
   double H=223-42*sin(1.87*d)+25*wave;
   double l=1870+271*sin(.86*d+.14)-207*wave-351*G(t,65.33,.73);
   double lift=434.-39*cos(d*1.98)-28*wave;
   auto f=[&](double u){
     double v=u-.5,q=v*m*tau+a;
     double x=-l*v+R*sin(q)+39*cos(2*q+t*1.87);
     double y=-H*cos(q)+83*sin(5.9*v+d*1.96)+111*v*sin(d*2.03)+17*sin(3*q+1.42*d);
     V point=V{796-87*sin(1.32*d),lift}+V{x,y}.rot(theta);
     return mix(P(sat(u),.5),point,e);
   };
   constexpr int K=510;
   V ps[K+1],nx[K+1];
   double widths[K+1],bias[K+1];
   for(int i=0;i<=K;i++){
     double u=i/double(K);ps[i]=f(u);
     V a=ps[i]-f(u-.0025),b=f(u+.0025)-ps[i];
     nx[i]=(a+b).unit().perp();
     double rho=.5*(a.len()+b.len())/(.001+(a.unit()-b.unit()).len());double cutoff=rho/sqrt(80.*80.+rho*rho);
     double v=(12.7*u-2.1*d+.5*sin(14.*u+1.61*d));
     widths[i]=e*taper(u,.55)*(14.+67*sq(sin(v*.69))+19*wave)*(.016+.984*cutoff);
     bias[i]=.46*sin(v+.17)+.29*cos(9*u-2.4*d);
   }
   // Paint successively across the ribbon so foreground folds occlude the back.
   for(int j=0;j<6;j++){
     int base=K*j/6,h=K*(j+1)/6;
     int pass=0;
     auto segment=[&](C c,auto upper,auto lower){
       int l=max(0,base-min(4,pass++));
       for(int i=l;i<=h;i++){V p=ps[i]+nx[i]*(widths[i]*upper(i));if(i==l)M(p);else L(p);}
       for(int i=h;i>=l;i--)L(ps[i]+nx[i]*(widths[i]*lower(i)));
       fill(c);
     };
     auto width=[&](C c,double x,double y){segment(c,[&](int){return x;},[&](int){return y;});};
     width(ink,-1.084,1.084);
     width(blue,-1,1);
     segment(cyan,[&](int i){return bias[i]-.19;},[&](int){return 1.;});
     segment(ink,[&](int i){return bias[i]-.22;},[&](int i){return bias[i]+.08+.163*sin(21.*i/K-1.71*d);});
     segment(ink,[&](int i){return -.62+.15*bias[i];},[&](int i){return -.62+.15*bias[i]+.22*sq(cos(22.*i/K-2.4*d));});
     segment(bone,[&](int i){return .89-.07*sq(cos(17.*i/K+1.74*d));},[&](int i){return .89+.038*sq(cos(17.*i/K+1.74*d));});
   }
   for(int j=0;j<9;j++){
     double c=ff(.112*j+.099*d),span=.033+.087*rnd(576+j),s=j%2?1:-1;
     auto edge=[&](double v){
       double x=K*sat(v);int i=min(K-1,int(x));
       double w=mix(widths[i],widths[i+1],x-i);
       return f(v)+mix(nx[i],nx[i+1],x-i)*(s*(w+e*(16+26*rnd(7*j)+12*sin(v*16+1.83*d+j))*.84*S(0.,16.,w)));
     };
     double lo=max(0.,c-span),hi=min(1.,c+span),w=e*S(0.,.09,min(c,1.-c))*(2.3+5.7*rnd(83+j));
     lens(j%4==0?bone:j%2?cyan:blue,edge,lo,hi,w,.84,81);
     for(int n=0;n<4;n++){
      double v=mix(lo,hi,.1+.203*n);
      pearl(edge(v)+V{0,17.*s},f(v+.003)-f(v-.003),w*(.34+.8*rnd(j*177+n)),1.9,n%3?blue:cyan);
     }
   }
   plumes(f,.501,61.21,e,0);plumes(f,.544,62.43,e,1);
   plumes(f,.281,66.56,1.1*e,2);plumes(f,.319,67.17,e,3);
 }
 #include "sections.h"
 void geometry()const{
   if(!mode||extent()<.0001)return;
   if(mode==1)knot();else sections();
 }
