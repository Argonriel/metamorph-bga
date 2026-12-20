// The stream of slivers slips below the lens. A pair opens out into two
// opposing swells. Each wave travels along a wing, wrist before tip.
namespace Skim {
using namespace Sync;
struct Glide{
 double t,amount,lift,radius,roll,flap,bank,kick,snap,flash,gale,banking;
 V centre;
 Glide(double at,V anchor,const Accent&m):t(at){
   kick=m.kick;snap=m.snap;
   amount=S(101.66,102.69,t)*S(112.86,111.99,t);
   lift=S(101.75,103.91,t)*S(113.11,110.63,t);
   constexpr Mark<V> path[]={
     {101.69,{711,687}},{102.1,{1036,614}},{102.45,{1134,515}},{102.9,{993,422}},{103.23,{832,476}},
     {103.82,{614,404}},{104.22,{629,456}},{104.74,{857,591}},{105.29,{912,502}},{105.68,{747,388}},
     {106.24,{582,538}},{106.7,{721,457}},{107.15,{988,374}},{107.66,{1142,407}},{108.07,{969,558}},
     {108.57,{588,441}},{109.12,{627,399}},{109.7,{901,543}},{110.47,{774,607}},
     {110.96,{643,471}},{111.35,{648,311}},{111.84,{926,304}},{112.1,{1073,394}},{112.68,{967,604}},{112.98,{686,547}}};
   constexpr Mark<double> span[]={
     {101.65,47},{102.07,142},{102.51,251},{103.03,469},{103.27,604},{103.87,487},
     {104.33,552},{104.83,617},{105.19,508},{105.65,767},{106.22,439},{106.79,436},
     {107.17,511},{107.73,323},{108.12,446},{108.84,651},{109.69,914},{110.56,545},
     {111.15,416},{111.37,391},{112.12,275},{112.86,318}};
   constexpr Mark<double> tilt[]={{101.63,.19},{102.38,-.29},{102.93,-.06},{103.25,.087},{103.86,.39},
     {104.43,.09},{104.75,-.04},{105.33,-.29},{105.76,-.142},{106.18,.32},{106.87,.49},
     {107.63,-.22},{108.04,-.53},{108.59,-.29},{109.03,.26},{109.8,.143},{110.5,-.13},
     {111.33,.31},{111.92,-.23},{112.34,-.31},{112.96,-.16}};
   flash=ff((t-96.6+.001)/1.2)*1.2/.495;
   gale=S(105.26,105.79,t)*S(111.17,110.25,t);
   banking=G(t,106.64,.49)-G(t,108.07,.45)+.45*G(t,109.67,.63);
   centre=mix(anchor,track(t,path),amount);
   radius=track(t,span)*S(101.67,102.44,t)*S(112.85,111.87,t)*(1.+.069*kick+.032*snap);
   roll=track(t,tilt)+.038*sin(t*3.3);
   bank=.35*sin((t-103.54)*2.22)+.66*banking;
   flap=2*pi*(t-103.19)/1.20+.34*sin((t-103.18)*2.62)+.28*kick;
 }
 static bool silk(){
   static const bool value=getenv("BIRD")&&string(getenv("BIRD"))=="2";
   return value;
 }
 // Two foreshortened arcs turn over the centre. The joint leads the swept
 // tip. The fork is the last thing to follow a change of heading.
 void swift(V p,double span,double theta,double yaw,double phase,int key,bool near)const{
    if(span<1.)return;
    double ang=theta+.092*sin(phase*.5)-.267+.24*yaw;
    V x=unit(ang)*span,y=x.perp();
    double lean=near?.47*banking:.13*sin(.82*phase+key);
    double lift=cos(phase-.13);
    C main=near?cyan:key%5==3?bone:key%3==1?blue:cyan;
    C under=near?blue:main;
    auto point=[&](double u,double v){return p+x*u+y*v;};
    double offset=.123*lean+.045*sin(phase*.45);
    for(int side:{1,-1}){
      double d=side;
      double a=phase+.12*d+.31*lean;
      double b=.386-.085*d*lean+.098*sin(a-2.39);
      double c=.227+.067*sin(a-.19)+.044*d*lean;
      V end=point(d*c+offset,b+.05),front=point(d*.002,-.025);
      C fold=side==1?under:main;
      M(front);
      B(point(d*.122,.127),point(d*.029+offset*.27,.261),end);
      B(point(d*.052+offset*.49,b*.73),point(d*.016,.147),point(-d*.004,.121));
      L(front);fill(fold);
    }
    for(int side:{1,-1}){
      double d=side, trim=max(0.,d*yaw);
      double a=phase+d*(.208-.081*yaw)+trim*.15;
      double bend=cos(a-.25);
      double length=(.908+.116*bend)*(1.-.42*trim);
      double reach=.91+.071*sin(a-.11)-.21*trim;
      double dx=trim*.07+.042*sin(a-1.58);
      auto F=[&](double u,double v){
         return point(d*length*(u+dx*v),reach*v);
      };
      double h=-.164-.147*(.5+.5*bend);
      double q=.137-.391*cos(a-.63)+.04*d*lean+.17*trim;
      double e=-.054-.021*lift;
      V head=point(0.,e);
      V wrist=F(.428,h);
      V tip=F(1.,q);
      V root=point(0.,.134);
      V knot=F(.135,.083+.028*sin(a));
      auto outer=[&](){
         M(head);
         B(F(.118,e+.044),F(.183,h+.027),wrist);
         B(F(.634,h-.034),F(.801,q-.142-.105*sin(a-.29)),tip);
         B(F(.637,mix(h,q,.26)+.153),F(.478,h+.021),knot);
         B(F(.103,.131),point(d*.037,.128),root);
         L(head);
      };
      if(!near){outer();fill(main);continue;}
      C surface=tint(cyan,blue,.83*trim);
      // The underside is a second folded sheet under the leading edge.
      M(root);
      B(F(.226,-.089),F(.287,h),wrist);
      B(F(.619,h+.038),F(.771,mix(h,q,.631)),tip);
      B(F(.737,mix(h,q,.601)+.1),F(.46,h+.124),F(.267,.04+.045*sin(a)));
      B(F(.153,.118),F(.129,.153),root);
      fill(blue);
      outer();fill(surface);
      save();outer();clip();
      M(tip);
      B(F(.644,mix(h,q,.22)+.037),F(.358,h+.027+.087*bend),F(.004,.075));
      L(F(-.17,1.21));L(F(1.27,1.21));L(tip);fill(ink);
      M(head);
      B(F(.06,e+.045),F(.209,h+.034),F(.287,h+.029));
      B(F(.14,h+.186),F(.08,.059),root);
      L(head);fill(side==1?blue:surface);
      pop();
      M(F(.112,h+.149));
      B(F(.345,h-.145),F(.624,h+.024),F(.749,mix(h,q,.586)));
      B(F(.564,h+.046),F(.411,h-.09),F(.112,h+.149));fill(bone);
      if(flash<1.){
         auto f=[&](double u){
            if(u<=.43)return bez(head,F(.118,e+.044),F(.183,h+.027),wrist,u/.43);
            return bez(wrist,F(.634,h-.034),F(.801,q-.142-.105*sin(a-.29)),tip,(u-.43)/.57);
         };
         double u=.061+.922*(1.-sq(1.-flash));
         double w=taper(flash,.8);
         lens(bone,f,max(0.,u-.177*w),min(1.,u+.13*w),span*w*.012,.64,34);
         for(int j=0;j<3;j++){
           double r=flash-.141*j;
           if(r<0.)continue;
           auto v=f(.06+.91*(1.-sq(1.-r)));
           auto b=v-y*(.064*r+.132*r*r+.022*j*r);
           pearl(b,x*d-y*.36,span*.011*w*taper(r),2.4,j==1?cyan:bone);
         }
      }
    }
 }
 // Two waves fold towards one another, drawing the silhouette through the gap.
 void surge(V p,double span,double theta,double yaw,double phase,int key,bool near)const{
   if(span<1.)return;
   V x=unit(theta*.76-.062+.19*yaw)*span,y=x.perp();
   double crest=cos(phase-.33);
   double wave=sin(phase*.49+.24);
   double shear=yaw*.211-.13*wave;
   auto fold=[&](double a,double b){return p+x*(a+.29*b)+y*(b+a*shear);};
   for(int s:{1,-1}){
     double q=phase+.35*s-.32*yaw;
     double surge=.464+.258*cos(q-.22)-s*.142*wave;
     double reach=(1.001+.144*sin(q-.33)-.188*s*yaw);
     double wrist=.374+.086*sin(q+.63);
     double tip=.411*sin(q-1.36)-s*.16*wave;
     double fall=.162+.086*crest+.132*max(0.,-s*yaw);
     double weight=.208+.046*sin(q-.51);
     auto F=[&](double a,double b){return fold(a*reach*s,b);};
     V root=F(-.155,fall);
     V elbow=F(wrist,-surge*.51);
     V peak=F(1.02,tip);
     V under=F(-.435,fall+.043);
     V a=F(-.054,.019+.027*wave),b=F(.116,-surge*.419);
     V c=F(wrist+.269,-surge*.602),d=F(.773,tip+.038);
     V grip=F(.16,.108+.044*sin(q));
     V f=F(.735,.671*tip+.153);
     V g=F(wrist+.106,-.43*surge+weight);
     C color=near?(s>0?blue:cyan):key%4==1?blue:key%4==2?bone:cyan;
     if(!near){
       M(root); B(a,b,elbow); B(c,d,peak);
       B(f,g,grip);B(F(.061,.187),F(-.048,fall+.069),root);fill(color);
       continue;
     }
     // The upper surface remains continuous as the white wave crosses it.
     V h=F(.158,.021-.074*sin(q-.66));
     M(root); B(a,b,elbow); B(c,d,peak);
     B(F(.641,tip-.002),F(wrist+.129,-.49*surge),h);
     B(F(.068,.104),F(-.061,fall+.019),root);
     fill(color);
     M(root);
     B(F(.171,-.601*surge),F(.421,-.568*surge),F(.953,tip+.017));
     B(F(.419,-.541*surge+weight*.44),F(.168,-.531*surge),root);
     fill(s>0?cyan:bone);
     M(F(.993,tip+.013));
     B(F(.671,.429*tip-.083),F(wrist+.157,-.369*surge+.092),F(.193,.121));
     B(F(.073,.208),F(-.36,fall+.019),under);
     B(F(-.223,fall+.136),F(.014,.224),F(.234,.128));
     B(F(wrist+.159,-.354*surge+.098),F(.666,.439*tip-.058),F(.993,tip+.013));
     fill(s>0?bone:blue);
     if(flash<1.){
        double u=.069+.92*(1.-sq(1.-flash));
        auto P=[&](double v){
           if(v<wrist)return bez(root,a,b,elbow,v/wrist);
           return bez(elbow,c,d,peak,(v-wrist)/(1.-wrist));
        };
        double f=taper(flash,.76);
        lens(s>0?bone:cyan,P,max(.026,u-.34*f),min(1.,u+.13*f),span*f*.017,.56,38);
        pearl(P(u)-y*.068*flash,x*s-y*.33,span*.011*f,2.1,bone);
     }
   }
 }
 void wing(V p,double span,double theta,double yaw,double phase,int key,bool near)const{
    if(silk())surge(p,span,theta,yaw,phase,key,near);
    else swift(p,span,theta,yaw,phase,key,near);
 }
 void flock(bool front)const{
    if(t<=102.11||t>=112.78)return;
    for(int j=0;j<12;j++){
       if((j>=10)!=front)continue;
       int k=35*j+9;
       double begin=102.12+.113*j+.48*rnd(k+2);
       double exit=111.12+1.56*rnd(k+7);
       double size=S(begin,begin+1.31,t)*S(exit,exit-1.26,t);
       if(size<=.004)continue;
       double d=t-begin;
       double u=d+1.2*rnd(k+2),angle=roll*.68+.13*sin(d*1.7+j*.6);
       double slope=.12+.16*sin((t-103.)*1.06);
       double x=(j<5?-1.:1.)*(203.+(j%5)*153.+39.*(rnd(k+2)-.5))-223.*sin((t-103.)*1.45-j*.18);
       double y=(j<5?-1.:1.)*(184.+179.*rnd(k+1))+69.*cos(d*1.68-j*.39)-.111*x;
       V b=MID+(centre-MID)*(.57+.14*rnd(k))+V{x,y}.rot(roll*.47+slope);
       b=mix(V{1105.,713.},b,S(begin,begin+1.47,t));
       double span=(39.+54.*rnd(k+7))*(.792+.23*cos(1.8*u))*(.18+.82*S(124.,370.,(b-centre).len()));
       if(front){
          double a=(t-(j==10?105.57:108.97))/1.95;
          if(a<=0.||a>=1.)continue;
          b=V{(j==10?1900.:-300.)+(j==10?-1.:1.)*2200.*a,936.-87.*sin(a*2.2)+54.*cos(a*5.3)};
          span=(113.+74.*rnd(k))*taper(a);
          angle=(j==10?-.64:.9)+.18*sin(a*5.3);
       }
       wing(b,size*span,angle,.461*sin(1.43*d+j*.45),flap-.45*j+.16*u,j+1,false);
    }
 }
 void paint()const{
   if(radius<1.)return;
   double up=S(102.28,103.21,t)*S(112.28,111.42,t);
   for(int i=0;i<6;i++){
      int k=i*13;
      double u=ff(rnd(k)-t*(.3+.177*rnd(k+78)));
      double h=970.*rnd(k+11)-35.;
      double len=168.+297.*rnd(k+3);
      auto path=[&](double a){
         double x=u*3106.-810.+a*len;
         double y=h+93*sin(t*1.88+x*.0033+i)+.31*roll*(x-800.);
         return V{x,y};
      };
      double w=(1.01+1.25*gale)*(i%3==0?.58:1.18)*taper(u)*up;
      lens(i%3==0?cyan:blue,path,-1.,1.,w,.87,41);
      pearl(path(-1.11),path(-1.11)-path(-1.),.97*w,3.21,i==11?bone:i%4?blue:cyan);
   }
   // Droplets still rise for a moment after the water has fallen away.
   for(int i=0;i<23;i++){
      int k=i*148+21;
      double age=t-102.316-.196*rnd(k+1);
      double a=age/(.577+.49*rnd(k+2));
      if(a<=0||a>=1)continue;
      double dx=(i%2?1.:-1.)*(71.+315.*rnd(k+3));
      double height=277.+221.*rnd(k+4);
      V loc={1103.+dx*(.35+a)-190.*a,576.-height*a+691.*a*a};
      V vel={dx-190.,1382.*a-height};
      pearl(loc,vel,(2.+6.*rnd(k+5))*taper(a,.53),1.31+2.*a,i%5==1?bone:i%2?cyan:blue);
   }
   flock(false);
   wing(centre,radius,roll,bank,flap,0,true);
   flock(true);
 }
};
}
