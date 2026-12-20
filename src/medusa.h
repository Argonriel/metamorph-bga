// 153.60–170.40. The view passes from the side of a comb of water to
// directly over it and back. Coordinates stay in the 2D drawing plane.
// All of the time controls below are seconds relative to the entry drum.
namespace Medusa {
constexpr double start=153.60;
const double kicks[] = {0, 2.4,2.85,4.05,4.2,4.275,
                        4.8,7.2,7.65,8.85,9.,9.075,
                        9.6,12.,12.45,13.65,13.8,13.875,14.4};
const double claps[] = {1.2,3.6,6.,8.4,10.8,13.2};
double pulse(double u,double lead=.056,double decay=.30){
  double value=0;
  for(double k:kicks)if(abs(u-k)<1.6)value=max(value,G(u,k,u<k?lead:decay));
  return value;
}
double backbeat(double u){
  double value=0;
  for(double k:claps)value=max(value,G(u,k,u<k?.08:.32));
  return value;
}
V pin(double u){
  // The camera gently countertracks every other push. The last push
  // lifts the bell away, while the carmine nucleus hovers in place.
  static constexpr Mark<V> path[]={
    {0,{800,450}},{.52,{722,412}},{1.42,{661,353}},{2.31,{595,346}},
    {2.90,{671,302}},{3.65,{827,268}},{4.37,{989,354}},
    {4.91,{1044,414}},{5.84,{885,484}},{6.88,{767,444}},
    {7.68,{553,398}},{8.52,{617,314}},{9.37,{828,371}},
    {10.1,{990,433}},{11.13,{1078,360}},{11.9,{914,385}},
    {12.64,{656,350}},{13.6,{595,465}},{14.32,{767,489}},
    {14.82,{838,399}},{15.63,{845,435}},{16.51,{800,450}},{16.8,{800,450}}
  };
  return track(u,path);
}
double attitude(double u){
 static constexpr Mark<double> slope[]={
  {0,-.64},{.82,-.46},{1.95,-.23},{2.54,.192},{3.59,.71},{4.27,.99},
  {4.89,.435},{5.51,-.31},{6.88,-1.17},{7.84,-1.92},
  {8.98,-.84},{9.8,.81},{10.82,.16},{12.34,-.68},{13.4,-.48},
  {14.48,.36},{15.31,.69},{16.76,.18}
 };
 return track(u,slope);
}
double dive(double u){return S(3.48,5.4,u)*S(10.14,7.36,u);}
V core(double t){
 double u=t-start;
 double a=attitude(u);
 return pin(u)+V{14.*sin(u*2.25),-26.*pulse(u-.144)+9.*cos(3.9*u)}.rot(a)
        *(S(.04,.56,u)*S(15.9,14.14,u)*(1.-.58*dive(u)));
}
double aperture(double u){
 static constexpr Mark<double> size[]={
  {0,0},{.17,93},{.41,131},{1.2,255},{1.9,349},{2.4,302},
  {3.14,379},{3.88,289},{4.8,214},{5.57,287},{6.42,379},
  {7.18,325},{8.22,198},{9.03,162},{9.63,101},{10.36,135},
  {11.12,176},{12.04,212},{12.8,331},{13.58,407},{14.35,514},
  {15.24,423},{16.76,291}
 };
 return track(u,size);
}
struct Dyes {
 C water,light,deep,gloss;
};
constexpr Dyes lit={ink,cyan,blue,bone};
constexpr Dyes dim={ink,blue,0x062455,cyan};
constexpr Dyes shade={ink,0x0a3489,0x051e47,0x1058ad};
struct Bell {
 V ctr;
 double t,angle,top,R,life;
 int id;
 Dyes c;
 // Actual bell projection and the silk are drawn in the same local units.
 double ph=0,heavy=0,snap=0,thrust=0,width=0,height=0,turning=0,lift=0,unroll=0;
 static void pearl(V p,V v,double r,double elong,C col){
  if(r<.00064)return;
  V u=v.unit(),n=u.perp()*r;V tip=p+u*r,tail=p-u*(elong*r);
  M(tail);B(tail+u*r*(.3*elong)+n*.88,p-u*r*.63+n,p+n);
  B(p+n+u*r*.65,tip+n*.52,tip);B(tip-n*.52,p-n+u*r*.65,p-n);
  B(p-u*r*.68-n,tail+u*r*(.3*elong)-n*.88,tail);fill(col);
 }
 void init(){
   ph=3.1*t+2.2*id;
   heavy=pulse(t-.117*id,.066,.232);
   snap=backbeat(t-.051*id);
   thrust=pulse(t-.094-id*.12,.165,.276);
   width=(1.00-.208*thrust+.09*snap+.067*cos(ph-.53))*(1.-.042*top);
   height=(.529+.119*thrust+.041*cos(ph+.57)-.081*snap)*(1.-top)+top*(.947-.14*thrust+.06*sin(ph));
   turning=.16*sin(t*1.47+id*.69)+top*(t-5.5)*.57;
   lift=.341*(1.-top)*(1.+.18*sin(ph+.38));
   unroll=id==0?(.83*S(.22,1.83,t)+.17*S(.07,.42,t)):1.;
 }
 // Disc coordinates. Negative space between the radial combs opens up
 // when the rim turns towards the viewer. Edge lobes lag the centre.
 V at(double q,double r)const{
   double q1=q+(.31+.26*top)*sin(1.24*t+id*.84+r*2.)*r*(1.-r)
              +.26*top*(1-r)*cos(t*1.7-id);
   double s=sin(q1),a=-cos(q1);
   double u=r*(1.+r*r*(.017*sin(3*q+ph*.76)+.032*cos(5*q-1.47*t)
         +(.024+.023*a)*r*cos(11*q+.81*sin(2*q+ph)-ph*.41)));
   double x=s*u*(1.+.082*a*(1.-top));
   double y=a*u*height+lift*x*x+(.044*sin(12*q-ph)+.026*cos(17*q+ph*.47))*sq(u)*u*S(.32,.89,a)*(1.-top);
   y+=.073*(1.-top)*x*cos(2.11*t+id+.94*r)+.021*sin(1.16*ph-4*x)*r*r;
   return {width*x+.03*sin(1.11*ph)*y,y};
 }
 void disc(C col,double radius)const{
   loop(col,[&](double a){return at(a,radius);},id==0?400:id>16?236:142);
 }
 void inklet(C col,double q,double span,double rr,double height,double tilt=0,double bias=1.)const{
   auto p=[&](double u,double side){return at(q+span*(u-.5),rr+tilt*(u-.5)+side*height*taper(pow(u,bias),.8));};
   band(col,[&](double u){return p(u,1);},[&](double u){return p(u,-1);},max(14,int(span*(id==0?62:id>16?34:22))));
 }
 void crown()const{
   double sun=sin(ph*.44);
   disc(c.deep,1.);
   // Folded upper rim with a bright inlaid edge.
   inklet(c.light,-.16+.38*sun,4.87,.824,.21,.187,.74);
   inklet(c.light,pi-.27-.47*sun,2.76,.88,.129,-.045,.54);
   inklet(c.deep,.38+.24*sin(t),3.76,.841,.101,-.12,.68);
   inklet(c.water,-.2+.37*cos(ph*.67),3.72,.715,.133,-.237,1.27);
   disc(c.water,.705);
   inklet(c.deep,-1.44+.24*sun,1.86,.7,.091,-.33,.78);
   inklet(c.gloss,-.59+.22*sin(2*t),1.48,.918,.033+.009*heavy,.103,.68);
   inklet(c.gloss,1.64-.55*sun,1.19,.976,.017,-.072,1.41);
   inklet(c.deep,pi-.072,3.08,.955,.033,-.104);
   inklet(c.light,2.99-.28*sun,2.66,.728,.094,.124);
   if(id!=0){
     inklet(c.deep,2.45+.51*sun,3.11,.6,.115,.17,.97);
     inklet(c.light,-.39+.62*sun,3.74,.58,.023,.127,.71);
   }
   // Inside the cup, lashes peel off the rim and fold into a spiral as
   // the camera overtakes it. The inner arc never closes around the seed.
   double spiral=t*.311+top*(t-4.8)*.51;
   int count=id?7:13;
   for(int k=0;k<count;k++){
      double q=-pi+(k+.37)*tau/count+turning+.064*sin(1.34*k);
      double bend=(.36+.11*top)*sin(t*1.48-k*.57+id)+1.06*top-.23*sin(2*q);
      double far=.911+.076*sin(ph+.69*k);
      double near=.413-.224*top+.212*rnd(k+255)+.061*sin(.61*ph+k);
      double w=(.012+.021*rnd(k+431)+.049*top)*life;
      auto comb=[&](double u,double sign){
         double r=mix(near,far,u);
         double a=q+bend*sq(1-u)+.112*sin(pi*u)*cos(t*2+k+id);
         return at(a+sign*w*taper(u,.78)*(1.36-.68*u),r);
      };
      C col=k%3==1?c.deep:k%3==0?c.light:c.water;
      band(col,[&](double u){return comb(u,1);},[&](double u){return comb(u,-1);},id==0?44:18);
      if(id==0){
        auto edge=[&](double u){return comb(.24+.67*u,1.29+.46*sin(u*2.9));};
        if(k%2==0)swipe(k%4?c.light:c.gloss,edge,.0052,.81,22);
        double spot=.52+.36*sin(2.52*t-2.34*k);
        pearl(comb(spot,1.5),comb(spot+.03,1.5)-comb(spot-.03,1.5),.005+.007*rnd(113+k),1.62,k%4?c.light:c.gloss);
        if(k%2==1)inklet(c.water,q-.081,.079,.924,.035,.037);
        for(int n=0;n<3;n++){
          double a=q+.07+.043*n+.04*sin(k*4.38);
          double r=.779-.01*n+.072*cos(ph*.79+k);
          inklet(n==0?c.water:c.deep,a,.038-.007*n,r,(.032-.007*n)*(.8+.12*sin(ph+k)),.05,.79);
        }
      }
   }
   // Opal threads along the lower hem and the near face of the cap.
   inklet(c.deep,.45+sun*.32,2.69,.526,.092-.042*top,.105,.68);
   inklet(c.light,.16+sun*.41,2.34,.574,.027,.152,.79);
   inklet(c.light,-.66+.16*sun,1.26,.701,.066,-.02,.65);
   inklet(c.deep,pi+.26*sun,2.37,.815,.032,.058,.73);
   inklet(c.deep,pi-.32+.61*sun,2.46,.533,.088-.051*top,.177,.46);
   if(!id){
     inklet(c.gloss,pi-.48+.71*sun,1.56,.763,.018,.101,1.16);
     inklet(c.water,pi+.18-.63*sun,1.95,.62,.026,.015,.81);
     inklet(c.light,-1.44+sun*.13,1.04,.538,.04,.132,.71);
     inklet(c.water,-1.41+sun*.31,1.51,.953,.024,.084,.75);
     for(int j=0;j<8;j++){
       double q=spiral+j*tau/8.;
       double span=1.28+.21*cos(1.77*t+j);
       double r=.228+.053*sin(1.92*t+j);
       if(top>.0001)inklet(j%2?c.light:c.deep,q,span,r,(.047+.021*cos(ph+j))*top,.207,.49);
     }
   }
   // Broken crest and a few freed drops.
   for(int k=0;k<(id?3:7);k++){
      double a=k*2.4+.861*t,span=.41+.67*rnd(k*73);
      if(k%3!=2)inklet(k%3?c.deep:c.light,a,span,1.058+.037*sin(ph+k),.006+.006*rnd(k*67),-.064+.01*sun,.72);
      double q=a+.38*span,r=1.071+.092*sin(ph*.921+k);
      pearl(at(q,r),at(q+.01,r)-at(q-.01,r),.012+.011*rnd(k*69),1.61,k%4?c.light:c.gloss);
   }
 }
 // Oral arms are broad at the root and split repeatedly into alternating
 // lobes; the fine filaments curl a little later than the arms.
 void strand(int k)const{
   int h=67*k+173*id;
   bool broad=k==1||k==4||k==7;
   double v=rnd(h+2),w=rnd(h+3),z=rnd(h+4);
   double seq=k*2.31-1.66;
   double len=(broad?1.94+v*1.26:2.57+v*2.74)*unroll;
   double wave=ph*.97+1.46*sin(seq)+7*z;
   double anchor=pi+1.16*sin(seq+.14*cos(.8*t));
   double polar=seq+.38*t+.21*sin(t+seq);
   V origin=at(anchor,.73);
   double tailSwing=.36*sin(t*1.62+id+.93);
   if(!id)tailSwing+=.58*(attitude(t-.87)-angle);
   double breadth=broad?.108+.056*v:.008+.022*w;
   C col=broad?(k==1?c.deep:c.light):(k%4==2?c.gloss:k%2?c.light:c.deep);
   constexpr int N=149;
   int n=id==0||id>16?N:52;
   V points[N+1],normals[N+1];
   V side=origin;
   for(int j=0;j<=n;j++){
     double u=j/double(n),s=u*len;
     double a=wave-4.07*s;
     double z1=sin(.73*wave-2.79*s);
     double spread=.36*sin(seq+.87*s)+.102*cos(t*1.72);
     double curl=(.39+.21*w)*sin(a)+(.38+.36*z)*z1+.15*sin(1.35*wave-7.2*s);
     double sway=spread+curl+tailSwing*u-.33*sin(.62*t+id+seq)*sin(3.*s);
     if(j)side=side+V{sin(sway),cos(sway)}*(len/n);
     double q=polar+(.78+.28*v)*s+.137*sin(a-1.53)+.26*sin(.81*wave+2*u);
     double r=.763+s*(.372+.124*z)+.147*sin(a+2.9*w)*S(0.,1.,s);
     V orbit=unit(q)*r;
     points[j]=mix(side,orbit,top);
   }
   for(int j=0;j<=n;j++)normals[j]=(points[min(j+1,n)]-points[max(j-1,0)]).unit().perp();
   auto get=[&](double u,double offset){
     double v=sat(u)*n;int i=min(n-1,int(v));double f=v-i;
     return mix(points[i],points[i+1],f)+mix(normals[i],normals[i+1],f)*offset;
   };
   auto weight=[&](double u){
     double frill=.78+.24*sin(u*29.-wave)+.187*sin(u*63.-wave*1.42);
     double nose=S(-.17,.26,u);
     return breadth*pow(1.-sat(u),.58)*nose*(broad?frill:1.);
   };
   auto line=[&](C inkColor,double a,double b,double bias,double w){
      auto edge=[&](double u,int side){
       double v=mix(a,b,u);
       return get(v,weight(v)*(bias+w*side*taper(u,.59)));
      };
      band(inkColor,[&](double u){return edge(u,1);},[&](double u){return edge(u,-1);},max(12,int((b-a)*n)));
   };
   line(c.water,.0,1.,.0,1.21);
   line(col,.0,1.,.0,1.);
   if(broad){
     line(col==c.deep?c.light:c.deep,.023,.81,-.56,.43);
     line(c.water,.19,.75,.21,.27);
     if(!id&&k==4)line(c.deep,.46,.95,.51,.245);
     if(!id){
       line(k==4?c.gloss:c.light,.27,.92,.77,.126);
       for(int n=0;n<4;n++){
         double u=.134+.116*n+.022*sin(2.41*t+k);
         line(c.water,u,u+.06+.031*sin(ph+n),-.28,.171);
       }
       for(int j=0;j<7;j++){
          double u=.175+.088*j+.031*cos(ph*.56-j);
          double size=.012+.013*sq(sin(j+wave*.61));
          V tangent=get(u+.015,0)-get(u-.015,0);
          pearl(get(u,weight(u)*(-1.42-.47*sin(ph+j))),tangent,size,1.56,j%3?c.deep:c.light);
       }
     }
   }
   if(!id&&k%3==2){
    for(int j=0;j<8;j++){
      double u=ff(.28*t+.47*k+j*.063);
      double r=.027*sq(sin(9*u-k))+ .014;
      pearl(get(u,.068),get(u-.015,0)-get(u+.015,0),r*taper(u,.51),1.26,j%3?c.deep:c.light);
    }
   }
 }
 // Compressions eject small arcs. Use a material edge on the rim, then
 // carry it out on the local normal instead of zooming stamped circles.
 void shocks()const{
   for(int z=0;z<int(size(kicks));z++){
     double age=t-kicks[z];
     if(age<0||age>.83)continue;
     bool big=z%6==0;
     double u=age/(big?.83:.519);
     if(u>=1.)continue;
     double power=S(0.,.116,u)*S(1.,.26,u);
     double drift=1.-sq(1-u);
     double root=(z%2?-.53:.56)+.29*sin(z*.97);
     for(int j=0;j<(big?3:1);j++){
       double arc=root+(j==0?0:j==1?1.34:-2.49)+u*(j==2?.88:-.43);
       double reach=(j==0?1.29:.71)*(.78+.54*u);
       auto shape=[&](double s){
         double q=arc+reach*s;
         double outward=(j==0?.41:.252)*(.55+.45*cos(2.1*s))*drift;
         V p=at(q,1.01);
         return p+V{sin(q),-cos(q)}*(outward+.047*s);
       };
       C col=j==1?c.deep:j==2?c.light:z%2?c.light:c.gloss;
       double w=(j==0?.013:.018)*power*(big?1.13:.84);
       swipe(col,[&](double u){return shape(2*u-1);},w,.73,85);
       for(int i=0;i<(j==0?8:3);i++){
         int seed=z*219+j*313+i*23;
         double s=(rnd(seed)-.5)*(1.07+1.18*drift);
         V p=shape(s),v=(shape(s+.004)-shape(s-.004)).unit();
         double drop=(.011+.018*rnd(seed+1))*power;
         pearl(p+p.unit()*(.21*drift*rnd(seed+2)),p.unit()+v*(sin(4.*u+seed)*.71),drop,1.21+.78*power,i%4?col:c.deep);
       }
     }
   }
 }
 void paint(){
   if(R<.31||life<.001)return;
   init();
   save();tr(ctr);turn(angle);sc(R);
   if(unroll>.008){
    for(int k=0;k<(id?5:9);k++)strand(k);
   }
   if(!id)shocks();
   crown();
   pop();
 }
};

V escape(double t){
 double u=max(0.,t-14.4);
 return V{427*u+161*u*u,-569*u-653*u*u};
}
V centre(double u){
 V off=V{.149*sin(1.68*u),-.08-.166*cos(u*1.86)}.rot(attitude(u))*aperture(u)*(1.-.89*dive(u))*S(.03,.78,u);
 return core(start+u)+escape(u)+off;
}
void gleam(V p,double r,double a,double tilt,int key,double u){
 if(p.x<-r*1.4||p.x>1600+r*1.4||p.y<-r*1.4||p.y>900+r*1.4||r<.29)return;
 C col=key%4?cyan:blue;
 double glint=S(2.9,6.,r);
 if(glint<.015){pearl(p,unit(tilt),r*.82,1.46,key%11?col:bone);return;}
 double w=r*(1.+.153*sin(4.44*u+key)),h=r*(1.-.117*sin(4.44*u+key));
 ellipse(p,w,h,tilt,ink);
 if(glint<.995)pearl(p,unit(tilt),r*.82*(1.-glint),1.46,key%11?col:bone);
 arclet(p,w,h,tilt,a+1.4,3.91,r*glint*.174,col==cyan?blue:cyan,.82);
 arclet(p,w,h,tilt,a-1.1,2.72,r*glint*.139,col,.74);
 if(r>7.)arclet(p,.82*w,.835*h,tilt,3.88,.935,r*.074*S(7.,12.,r),bone,.73);
}
void plume(double u,int pass,bool fore,double show){
 double f=4.8*pass+.21,clock=u-f;
 if(clock<0.||clock>2.59)return;
 V source=core(start+f);
 for(int n=0;n<47;n++){
   int k=1703+911*pass+17*n;
   // The two near-central threads in the third plume pass behind the
   // leading body so the viewer can still follow the red nucleus.
   bool near=(n+pass*2)%7<2;
   if((near&&!(pass==2&&(n==11||n==31)))!=fore)continue;
   double a=rnd(k+1),b=rnd(k+2),c=rnd(k+3);
   double onset=(n%6)*.15+.06*a+.27*rnd(k+8);
   double time=(clock-onset)/(.69+.80*b);
   if(time<=0||time>=1)continue;
   double dir=n%2?-1.:1.;
   double side=dir*(.72+.41*c);
   double rise=1.12*time-.12*sq(time);
   double w=sin(u*4.41-6.43*time+k*.31);
   double r=(near?(14.+54*sq(a)):(2.72+22*sq(a)))*show*S(0,.12,time)*S(1.,.68,time);
   V q;
   if(pass==0){
     q=source+V{side*(147+171*onset+209*sin(pi*time)+142*c)+42*w,
          318+126*(b-.5)-rise*(777+369*c)};
   }else if(pass==1){
     double phi=.46+n*2.39+1.82*rise+.062*w;
     q=core(start+u)+unit(phi)*(191+164*onset+(426+255*c)*rise+32*w);
   }else if(pass==2){
     q=source+V{side*(116+356*c)+294*sin(3.67*rise+dir)+137*time+39*w,
          201+297*b-rise*(732+474*c)};
   }else{
     q=source+V{side*(37+79*b+356*sin(pi*sat(.77*rise)))+167*rise+63*w,
          362+118*c-rise*(894+433*b)};
   }
   gleam(q,r,k+time*2.26,.41*w-.76,k,u);
 }
}
// Smaller calligraphic bells climb on separate currents. The nearer pair
// traverse the edges of the lens as the camera pulls back.
void tide(double u,bool front){
 struct Carrier {double at,x,drift,y,rate,r,a,spin;};
 static constexpr Carrier layers[]={
 {2.1,1445,-119,1012,217,100,-.56,.146},
 {3.08,125,93,955,166,74,.33,.112},
 {4.19,1268,-48,1004,213,68,.25,-.174},
 {2.92,1511,-64,1031,202,96,-.35,.13},
 {5.57,163,58,1038,245,114,.34,.092},
 {6.85,1044,106,1062,248,126,.33,.121},
 {7.36,1183,83,1081,331,81,.28,.138},
 {7.17,160,-1,1046,191,107,.05,.114},
 {8.26,270,114,1061,281,74,.38,.096},
 {9.11,555,68,1040,248,109,.31,.083},
 {9.45,1205,106,1061,281,80,.36,.079},
 {9.96,803,89,1048,288,53,.27,.076},
 {10.38,1391,-11,1215,321,151,-.08,.077},
 {10.67,195,-21,987,265,71,-.06,.157},
 {11.35,874,132,1068,311,109,.36,.129},
 {12.41,1449,-31,1031,317,75,-.14,.129},
 // Foreground
 {3.25,-370.,68.,1270.,731.,404.,.136,.074},
 {8.24,1992.,-125.,1360.,726.,421.,-.25,.17},
 {9.85,-368.,49.,1171.,622.,332.,.12,.14}
 };
 int total=int(size(layers));
 for(int i=front?total-3:0;i<(front?total:total-3);i++){
  auto b=layers[i];
  double z=u-b.at;
  if(z< -1.94)continue;
  double tau0=u*.84+12.76*i;
  double r=b.r*(1.+.15*sin(1.32*u+i)+.12*G(u,10.15,1.51))*S(16.16,14.24,u);
  if(r<1.)continue;
  double a=b.a+b.spin*sin(tau0+1.38)+.12*cos(u*2.21+i);
  V p={b.x+b.drift*z+78.*sin(tau0*1.73),b.y-b.rate*z+31.*cos(tau0*2.48)};
  double overhead=.064+.72*dive(u)*(.52+.45*rnd(i+67));
  if(p.y-(1.44+2.21*overhead)*r>946||p.y+6.6*r<0)continue;
  auto dyes=(front?(i%2?dim:lit):(i%3==0?dim:i%3==1?shade:lit));
  Bell{p,u*.92+1.79*i,a,overhead,r,1.,i+1,dyes}.paint();
 }
}
// One fragment of the wake catches the centre. Its two edges tighten on
// the very last pluck and disappear before the unaccompanied voice.
void echo(double u){
 if(u<=15.17||u>=16.80)return;
 double age=u-15.17;
 double draw=S(.0,.63,age),close=S(16.53,16.80,u);
 double energy=draw*(1.-close);
 double r=(1.-close)*(182.-56.*S(.49,1.14,age)+16.*G(u,16.42,.143));
 V p=core(start+u);
 double yaw=1.54-2.64*age-.31*G(u,16.54,.12);
 auto arc=[&](double q){
   double a=q+yaw;
   double wriggle=1.+.043*sin(q*3.+u*6.7)+.019*cos(q*5.-4.*u);
   return p+V{r*cos(a)*wriggle,r*sin(a)*wriggle*(.96+.089*cos(6.5*u))};
 };
 double span=1.09+1.94*draw;
 double w=(16.9+5.3*G(u,16.48,.12))*energy;
 for(int j=0;j<2;j++){
   double from=j*pi+.23*(1.-draw),to=from+span;
   lens(j?blue:cyan,arc,from,to,w,j?.57:1.21,106);
   if(j==0)lens(bone,[&](double q){return p+(arc(q)-p)*.82;},from+.21,to-.57,w*.284,.66,72);
   if(j==1)lens(cyan,[&](double q){return p+(arc(q)-p)*1.14;},from+.04,to-.766,w*.146,1.19,72);
   for(int n=0;n<6;n++){
     double v=ff(rnd(n+17*j)+age*.527);
     double q=from+span*v;
     V point=p+(arc(q)-p)*(1.25+.32*sin(14.*v+n));
     pearl(point,arc(q-.04)-arc(q+.04),w*(.177+.28*rnd(359+n))*taper(v),1.37,n%3?cyan:blue);
   }
 }
}
// As the surface closes above the seed its wake is seen edge-on.
void enter(double u){
 if(u<=0.||u>=1.42)return;
 V source=pin(0.);
 for(int j=0;j<4;j++){
   double z=(u-.062*j)/(.81+.153*j);
   if(z<=0||z>=1.)continue;
   double r=(991.-116*j)*(1.-pow(1.-z,2.42));
   double phi=-.17-.19*z+.16*sin(2.44*z+.34*j);
   double w=(21.7-4.46*j)*S(.0,.092,z)*pow(1.-z,1.28);
   auto arc=[&](double a){
      double depth=1.-.058*j+.031*cos(4*a+2.39*z);
      return source+V{r*cos(a)*depth,r*sin(a)*(.304+.096*z)}.rot(phi);
   };
   double from=j*pi*.62-.81+.31*z;
   for(int k=0;k<3;k++){
     double lo=from+k*2.11,hi=lo+2.01+.147*sin(u*1.08+k);
     lens((j+k)%3?blue:cyan,arc,lo,hi,w,.72+.16*k,64);
     if((j+k)%3==0)lens(bone,[&](double v){return source+(arc(v)-source)*1.056;},lo+.36,hi-.33,w*.23,.83,52);
     if(j==0)for(int n=0;n<5;n++){
       double a=lo+.18*n+.53*z;
       pearl(source+(arc(a)-source)*(1.+.21*rnd(36*n+k)),arc(a+.015)-arc(a-.015),w*(.186+.264*rnd(n*113+k)),1.82,n%2?cyan:blue);
     }
   }
 }
}
void draw(double t){
 clear(ink);
 double u=t-start;
 if(u<=.00001||u>=16.8)return;
 double show=S(0.,.37,u)*S(16.779,15.92,u);
 dust(t,show*.83);
 tide(u,false);
 enter(u);
 for(int j=0;j<4;j++)plume(u,j,false,show);
 double radius=aperture(u);
 if(u<16.49)Bell{centre(u),u,attitude(u),dive(u),radius,S(.0,.77,u),0,lit}.paint();
 tide(u,true);
 for(int j=0;j<4;j++)plume(u,j,true,show);
 echo(u);
}
} // namespace Medusa
